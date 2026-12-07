# Auditoría Forense OpenDisplay — Post-`E8-D-DRM-DIAG4` (Misión 7.37)

- **Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm `SM6225` / Khaje, serial `R58T43LK9LJ`)
- **Candidato auditado:** `E8-D-DRM-DIAG4` (`6.6.163-00046-gbaf6a62e39b3`, `BOOT` `b93ea49c...`, `DTBO E3-G` `2758b258...`)
- **Referencia física en vivo:** Stock Android `4.19.157-perf` restaurado y verificado bit-a-bit (`BOOT` `fdf58351...`, `DTBO` `9d490f7e...`, `6/6` GPT intactas, `pstore` vacío, `MPON`)
- **Referencia primaria:** Linux 6.6 DRM/KMS (`https://docs.kernel.org/6.6/gpu/drm-kms.html`)

---

## 0. Resumen Ejecutivo — Causas Confirmadas vs. Hipótesis

La pantalla completamente negra en `E8-D-DRM-DIAG4` (sin imagen visible ni retroiluminación perceptible, incluso con `actual_brightness=255`) se debe a **dos defectos independientes y confirmados** (uno en la temporización horizontal DSC del controlador DPU `INTF_1` y otro en la cadena de retroiluminación DCS `0x51` del panel `NT36672C`), ambos respaldados por evidencia matemática y forense directa de `4.19.157-perf` y `6.6.163`:

| # | Hallazgo | Clasificación | Evidencia directa | Corrección independiente |
|---|---|---|---|---|
| **C1** | `drm_mode_to_intf_timing_params()` en `dpu_encoder_phys_vid.c` no comprime `timing->width`/`xres` (`1080 → 360`) para `INTF_DSI` con DSC, dejando `hsync_period = 1560` frente a `840` en `dsi_host.c` | **CAUSA CONFIRMADA** (`48.481 Hz` + `DSI_ERR_STATE_FIFO` `status=4`) | `187 487 989 / (1560 × 2480) = 48.461 Hz` ≈ `48.481 Hz` medido (+0.04 %) | **Parche `0047`** (`18540cb39`) |
| **C2** | `panel-novatek-nt36672c-pm6585jb3.c` nunca envía `DCS 0x51 <level>` tras `W 0x53 0x2C`; `s2dps01a01` solo escribe 13 registros I²C estáticos y espeja `props.brightness` sin modular el PWM | **CAUSA CONFIRMADA** (ausencia total de retroiluminación física) | `running.dts` (`bl_ctrl_dcs`, `39 ... 02 51 7f`) + `4.19.157` `dmesg` (`ss_blic_ctrl` + `ss_brightness_dcs`) | **Parche `0048`** (`9496b9d58`) |
| **H1** | Posible efecto secundario de `DSI_ERR_STATE_FIFO` sobre la imagen renderizada una vez encendida la retroiluminación | **HIPÓTESIS (a validar tras `0047` + `0048`)** | Con `0047` se espera `status=4` = `0` y `vblank` = `90.000 Hz` exactos | Verificación física controlada en `DIAG5` |
| **H2** | Verificación de que no falte ningún bit de `INTF_CONFIG2` en DPU 6.10.0 (`INTF_CFG2_DCE_DATA_COMPRESS` es de DPU 7.0+) | **HIPÓTESIS DESCARTADA PARA DPU 6.10.0** | Upstream `DPU_INTF_DATA_COMPRESS` aplica desde DPU `7.0+`; `SM6225` es DPU `6.10.0` | No activar `BIT(12)` en DPU 6.10.0 |

---

## 1. Investigación del Error Recurrente `DSI_ERR_FIFO` (`status=4`)

En `logs-diag4` se registró de forma continua `dsi_err_worker: status=4` (`DSI_ERR_STATE_FIFO`).
Al auditar la ruta completa DPU → INTF → DSI0 en Linux 6.6.163:

- `drivers/gpu/drm/msm/dsi/dsi_host.c:583-591` (`dsi_adjust_pclk_for_compression`) y `dsi_host.c:1004-1007` (`dsi_timing_setup`) **sí aplican** la compresión DSC 3:1 (`8 bpp / 24 bpp`):
  - `bytes_per_line = msm_dsc_get_bytes_per_line(dsc) = 2 × 540 = 1080 bytes`
  - `hdisplay_dsi = DIV_ROUND_UP(1080, 3) = 360 ciclos pclk`
  - `h_total_dsi = 1560 - 1080 + 360 = 840 ciclos pclk`
  - `pclk0 = 348 192 000 × 840 / 1560 = 187 488 000 Hz` (medido en vivo: `187 487 989 Hz`).
- **Sin embargo**, `drivers/gpu/drm/msm/disp/dpu1/dpu_encoder_phys_vid.c:74-122` (`drm_mode_to_intf_timing_params`) asigna `timing->compression_en = true` pero **solo ajusta la anchura para `INTF_DP && wide_bus_en`**, dejando `timing->width = 1080` y `timing->xres = 1080` sin comprimir para `INTF_DSI`.
- En consecuencia, `dpu_hw_intf_setup_timing_engine()` programó en `INTF_1`:
  - `hsync_period = 8 + 20 + 1080 + 452 = 1560` (en lugar de `840`)
  - `INTF_VSYNC_PERIOD_F0 = 2480 × 1560 = 3 868 800` ciclos (en lugar de `2 083 200`)
  - `programmable_fetch_config()` también usó `horiz_total = 1560` (`fetch_start = 3 859 441` en lugar de `2 078 161`).
- Al operar **DPU `INTF_1` a 1560 ciclos/línea** mientras **DSI0 esperaba 840 ciclos/línea** bajo el mismo reloj `pclk0 = 187.488 MHz`, el FIFO de video de DSI0 se desincronizó en cada línea, disparando `DSI_ERR_STATE_FIFO` (`status=4`) de manera permanente.

---

## 2. Contraste `48.481 Hz` vs. `90 Hz` y Auditoría del Método `vblank`

### 2.1 Origen matemático exacto de `48.481 Hz`
Con `pclk0 = 187 487 989 Hz` (medido en `clk_summary`), `vtotal = 2480` y el `hsync_period = 1560` erróneo en `INTF_1`:

$$f_{\text{vblank, teórico}} = \frac{187\,487\,989}{1560 \times 2480} = \mathbf{48.461\text{ Hz}}$$

Frente al valor medido en hardware por `drm_diag.c`: **`48.481 Hz`** (diferencia de `+0.020 Hz` = `+0.04 %`).
Con el parche `0047` (`hsync_period = 840`):

$$f_{\text{vblank, corregido}} = \frac{187\,488\,000}{840 \times 2480} = \mathbf{90.000\text{ Hz}}$$

### 2.2 Auditoría de `drm_diag.c` (medición `vblank`)
En `first-boot/mission-7.37/src/drm_diag.c:430-456`:
- Usa `K_CLOCK_MONOTONIC` alrededor de 180 `DRM_IOCTL_WAIT_VBLANK` consecutivos (`DRM_VBLANK_RELATIVE`, `sequence=1`).
- `seq=12..191` confirma **180 interrupciones VSYNC hardware consecutivas sin saltos** (`191 - 12 + 1 = 180`).
- **Matiz metodológico menor:** `t0` se toma antes del primer `WAIT_VBLANK` (que espera entre `0` y `1` período parcial hasta `seq=12`), introduciendo una incertidumbre máxima de `±1/180` (`±0.56 %`), que explica íntegramente el `+0.04 %` (`48.481` vs. `48.461 Hz`). **No es un artefacto de medición:** el hardware realmente generaba VSYNC a `48.46 Hz`.

---

## 3. Comparativa `4.19.157` vs. `6.6.163` (Clocks, PLL, Temporizaciones DSI, Lanes y DSC)

| Parámetro | Stock `4.19.157` (`running.dts` / live) | `6.6.163` `DIAG4` (actual) | `6.6.163` + Parche `0047` | Estado |
|---|---|---|---|---|
| Resolución / modo | `1080×2408` Video HSE, 4 lanes, RGB888 | `1080×2408` Video HSE, 4 lanes, RGB888 | Igual | **COINCIDE** |
| Porches H (`hfp/hsw/hbp`) | `452 / 8 / 20` (`htotal=1560`) | `452 / 8 / 20` (`htotal=1560`) | Igual | **COINCIDE** |
| Porches V (`vfp/vsw/vbp`) | `54 / 8 / 10` (`vtotal=2480`) | `54 / 8 / 10` (`vtotal=2480`) | Igual | **COINCIDE** |
| Frecuencia objetivo | `90 Hz` (`1080x2408x90x187488vidNS`) | `90 Hz` | `90 Hz` | **COINCIDE** |
| `disp_cc_mdss_pclk0_clk` | `187.488 MHz` | `187.487989 MHz` | `187.488 MHz` | **COINCIDE** |
| `disp_cc_mdss_byte0_clk` | `140.616 MHz` (`bitclk = 1.124928 Gbps` ≈ `0x430e2340`) | `140.615991 MHz` | `140.616 MHz` | **COINCIDE** |
| `DSI0` `hdisplay / htotal` | `360 / 840` (DSC 3:1) | `360 / 840` (`dsi_host.c:1005`) | `360 / 840` | **COINCIDE** |
| `DPU INTF_1` `width / hsync_period` | `360 / 840` | **`1080 / 1560` (DEFECTO)** | **`360 / 840`** | **CORREGIDO EN `0047`** |
| DSC (`version / bpc / bpp`) | `1.1 / 8 / 8` (`block_pred=1`) | `1.1 / 8 / 8` (`block_pred=1`) | Igual | **COINCIDE** |
| DSC (`slice_w × slice_h`, `count`, `pkt`) | `540 × 8`, `2` slices, `1` slice/pkt | `540 × 8`, `2` slices, `1` slice/pkt | Igual | **COINCIDE** |

---

## 4. Auditoría de la Configuración DSC (1 Bloque `DSC_0` y 2 Slices de `540 px`)

Auditados `dpu_encoder.c` (`dpu_encoder_prep_dsc`, `dpu_encoder_dsc_initial_line_calc`), `dpu_hw_dsc.c` (`dpu_hw_dsc_config`) y `dsi_host.c` (`dsi_update_dsc_timing`):

- **Topología reservada (`Patch 0046`):** `1 LM (LM_0)` + `1 PP (PINGPONG_0)` + `1 DSC (DSC_0 @ 0x80000)` + `1 INTF (INTF_1 @ 0x6a800)`.
- **`DSC_COMMON_MODE`:** `DSC_MODE_VIDEO` (`0x4`); `DSC_MODE_SPLIT_PANEL = 0` y `DSC_MODE_MULTIPLEX = 0` (correcto para 1 bloque DSC sin merge).
- **Cálculo `initial_lines`:** `enc_ip_w = 1080 / 1 = 1080`, `soft_slice_per_enc = 1080 / 540 = 2`, `ssm_delay = 84`, `total_pixels = 84×3 + 512 + 47 + 84×3 = 1063`, `initial_lines = DIV_ROUND_UP(1063, 540) = 2`.
- **Registros `DSC_0`:** `DSC_PICTURE = (1080<<16)|2408`, `DSC_SLICE = (540<<16)|8`, `DSC_CHUNK_SIZE = 540<<16`, `slice_last_group_size = (540+2)%3 = 2`, `DSC_CTL(DSC_0) = PINGPONG_0`.
- **Registros `DSI0`:** `REG_DSI_VIDEO_COMPRESSION_MODE_CTRL` programa `DATATYPE = 0x0B` (`MIPI_DSI_COMPRESSED_PIXEL_STREAM`), `PKT_PER_LINE = 1` (`2 >> 1`), `EOL_BYTE_NUM = 0` (`1080 % 3 == 0`), `WC = 540`, `EN = 1`.
- **Conclusión:** La configuración de 1 bloque DSC con 2 slices de 540 px es **íntegramente coherente**; el único desajuste del pipeline de video estaba en `dpu_encoder_phys_vid.c` (`hsync_period = 1560`).

---

## 5–8. Auditoría Independiente de la Retroiluminación Física, Inspección KernelSU en `4.19.157` y Comandos DCS `0x51` / `0x53`

### 5.1 Evidencia no destructiva obtenida con KernelSU bajo Stock `4.19.157-perf`
- **Reguladores activos en `4.19.157`:** `mdss_core_gdsc`, `lcd_vddi`, `lcd_vsp`, `lcd_vsn`, `lcd_rst` (todos `enabled`, `users=1`).
- **Ausencia de GPIO/regulador/PWM dedicado de backlight:**
  - `dmesg`: `(NULL device *): deviceless supply lcd_bl_en not found, using dummy regulator`
  - `dmesg`: `[SDE_0] ss_panel_parse_dt : backlight_gpio_config disabled`
  - El único `pwmchip0` (`pm6125@1:qcom,pwms@b300`) no está enlazado a la pantalla.
- **Dispositivo I²C `S2DPS01A01`:** `/sys/bus/i2c/devices/35-0066` enlazado al driver `s2dps01a01` en `4a88000.i2c` (`display_buck@11`, `reg = <0x66>`).
- **Secuencia real de brillo en `4.19.157` (`dmesg` capturado en vivo):**
  ```text
  [   32.597621] [SDE_0] ss_blic_ctrl : +++ state: on, on: 1, data size: 13
  [   32.597629] [SDE_0] ss_blic_ctrl : skip
  [   32.611824] [SDE_0] ss_brightness_dcs : tx_time(14.177ms) level:152 candela:94CD ...
  ...
  [   32.761818] [SDE_0] ss_brightness_dcs : tx_time(13.234ms) level:255 candela:187CD ...
  ```

### 5.2 Contraste exacto de comandos DCS `0x53` y `0x51`
En `running.dts` (`ss_dsi_panel_NT36672C_PM6585JB3_FHD`):
- `qcom,mdss-dsi-bl-pmic-control-type = "bl_ctrl_dcs";`
- `samsung,mdss_dsi_on_tx_cmds_revA` termina con:
  `W 0xFF 0x10` → `W 0xFB 0x01` → **`W 0x53 0x2C`** (`WRCTRLD`: habilita control DCS + PWM `CABC_PWM`) → `W 0x55 0x01` → `W 0x68 0x00 0x01` → `W 0x11` → `Delay 105ms` → `W 0x29`.
- **No contiene `W 0x51`**, porque el controlador original envía el brillo por separado mediante:
  - `samsung,brightness_tx_cmds_revA = [39 01 00 00 00 00 02 51 7f];` (`MIPI_DSI_DCS_LONG_WRITE`, 2 bytes `{ 0x51, level }`)
  - `samsung,ss_brightness_tx_cmds_revA = "W 0x51 0x7F";`

### 5.3 Por qué `actual_brightness = 255` en `DIAG4` NO demostraba retroiluminación física
1. En `6.6.163`, `s2dps01a01.c` no implementa `.get_brightness`, por lo que el core de `backlight` en Linux simplemente devuelve `bd->props.brightness` (`255`) al leer `actual_brightness`, **sin leer corriente LED ni estado físico**.
2. `s2dps01a01_update_status()` trata `brightness` únicamente como booleano (`> 0` escribe los 13 registros estáticos I²C); nunca transmite intensidad al DDIC.
3. Tras el pulso de reset en GPIO 24, el registro `0x51` del `NT36672C` queda en su valor de reset `0x00` (0 % de ciclo de trabajo en `CABC_PWM`). Al no enviar nunca `DCS 0x51`, el pin `CABC_PWM` hacia el `S2DPS01A01` permaneció en 0 %, manteniendo los LEDs completamente apagados a pesar de que el I²C respondiera `rc=0` y sysfs reportara `actual_brightness=255`.

---

## 9. Correcciones Independientes Preparadas en `worktrees/linux-6.6-e8`

1. **Parche `0047` (`18540cb39`) — `drm/msm/dpu: compress horizontal active timing for DSI DSC video mode`**
   - Archivos: `dpu_encoder.h`, `dpu_encoder.c`, `dpu_encoder_phys_vid.c`.
   - Comprime `timing->width` y `timing->xres` mediante `DIV_ROUND_UP(msm_dsc_get_bytes_per_line(dsc), wide_bus_en ? 6 : 3)` estrictamente cuando `INTF_DSI && timing->compression_en`.
   - Alinea `INTF_1` (`hsync_period = 840`) con `DSI0` (`h_total = 840`), llevando `vblank` a `90.000 Hz` exactos y eliminando `DSI_ERR_STATE_FIFO` (`status=4`).
2. **Parche `0048` (`198e87189`) — `drm/panel: nt36672c-pm6585jb3: implement DCS 0x51 backlight control coordinated with S2DPS01A01`**
   - Archivos: `panel-novatek-nt36672c-pm6585jb3.c`, `s2dps01a01.c`.
   - Registra el dispositivo `nt36672c-backlight` (`max_brightness=255`, valor inicial `0x7F` conforme a `samsung,ss_brightness_tx_cmds_revA`) vinculado a `ctx->panel.backlight`.
   - Coordina el gate I²C `S2DPS01A01` vía `devm_of_find_backlight()` (activando `S2DPS01A01` antes de `DCS 0x51 > 0` y apagándolo tras `DCS 0x51 0x00`) y envía `MIPI_DSI_DCS_LONG_WRITE` `{ 0x51, level }` en LPM.
   - Si falla `DCS 0x51`, registra `dev_err()` y ejecuta *rollback* apagando `S2DPS01A01` cuando se encendió en esa misma transición.
   - Grafo de bloqueos estrictamente acíclico (`nt36672c_bd->update_lock` → `s2dps01a01_bd->update_lock` → `s2dps01a01->lock`), sin llamadas inversas ni riesgo de bloqueo recursivo.
   - Cachea `bl->enabled` en `s2dps01a01_configure()` para replicar `ss_blic_ctrl : skip` sin escrituras I²C redundantes.

---

## 10. Compilación CI, Validaciones Offline y Empaquetado de `E8-D-DRM-DIAG5`

- **CI GitHub Actions:** run **`47737038690`** (commit `d006a6a`, rama `ci/a235m-e8-mission-7.29`, `48` parches, `EXPECTED_TREE = f3367d0f2f4796bd7898259f090ebdf5c0b13951`):
  - `build`: **`success`** en `7m58s` (`ccache` `87.06 %` direct hits, `W=1`, **0 warnings/errors** en los 5 archivos parcheados).
  - `devicetree`: **`success`** en `4m34s` (`8/8` `dt_binding_check = 0`, `6/6` `dtbs_check = rc:0`).
  - `kernel_release`: **`6.6.163-00048-g04f056b1f119`** (`dpu_encoder_get_dsc_config`, `nt36672c_bl_update_status`, `s2dps01a01_configure` verificados en `System.map`).
- **Initramfs actualizado (`initramfs-e6-drm-diag2.cpio.gz`):**
  - Migrado a `/sys/class/backlight/nt36672c-backlight/` (reportando también `s2dps01a01` en `drm_info`).
  - Medición `DRM_VBLANK` sincronizada al primer evento (`t0`/`first_seq` tras el primer `WAIT_VBLANK`, calculando `rate` sobre `seq_delta = last_seq - first_seq`).
  - Suite host: **`49 PASS, 0 FAIL`** (`-Wall -Wextra -Werror`).
- **Validaciones offline de `boot-e8-d-drm-diag5-linux-6.6.img`:**
  - `unpack_bootimg` roundtrip: `kernel`, `ramdisk` y `dtb` **`EXACT MATCH`**, header v2 (`SRPUL29A015`, `pagesize 4096`).
  - `fdtoverlay` con `e3-g-overlay.dtbo`: **`PASS`** (mismo DTB `3fea0c11...` ya validado con `libufdt` a12/a15).
  - Candidatos previos preservados intactos bit-a-bit: `E8-U5-RO` (`28c450c2...`), `DIAG1` (`4ab4a631...`), `DIAG2` (`fd8e6daf...`), `DIAG3` (`5d0da7aa...`), `DIAG4` (`b93ea49c...`).

| Artefacto | SHA-256 |
|---|---|
| `boot-e8-d-drm-diag5-linux-6.6.img` | `2ef05e5fa36c9a5535acb54f9d9fb48aa98f8053770c1c2e7c5e53082ef2c6b6` |
| `Image.gz` (`6.6.163-00048-g04f056b1f119`) | `cc8990472335b348e3570118543472d2ef572019bdb7962f1354bb4960f8e504` |
| `initramfs-e6-drm-diag2.cpio.gz` | `6ec1986c4b5bc0b0b87724c8e5ea4397ddbd7cb3ab5d035e49e4a016210af1c2` |
| `sm6225-samsung-a235m-e8-d-drm-diag3-symbols.dtb` | `3fea0c11f3c36be6ec4fddf037683321e9c8e205242a82d7721334c5f04ee261` |
| `dtbo-control-e3-g.img` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |
