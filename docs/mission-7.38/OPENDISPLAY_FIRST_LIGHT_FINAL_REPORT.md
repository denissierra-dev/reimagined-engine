# OPENDISPLAY_FIRST_LIGHT_FINAL_REPORT — Misión 7.37 (CIERRE OFICIAL `10/10 PASS`)

- **Fecha de cierre:** 2026-12-06
- **Dispositivo físico:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, SoC Qualcomm SM6225 / Khaje, serie `R58T43LK9LJ`)
- **Panel físico:** `CSO_4bf240` (`NT36672C` / `PM6585JB3`, FHD+ `1080 × 2408 @ 90 Hz`, DSC 1.1 3:1, `68 × 152 mm`)
- **Backlight físico:** Cadena dual `NT36672C` `DCS 0x51` (`CABC_PWM` en LPM) + `S2DPS01A01` (`0x66` en `&i2c2` / `4a88000.i2c`, compuerta I²C de 13 registros)
- **Candidato congelado como referencia oficial de OpenDisplay-A23:** **`E8-D-DRM-DIAG7`**
- **Veredicto final:** **`OPENDISPLAY-A23-FIRST-LIGHT-GO = GO (10/10 PRUEBAS SUPERADAS, CONGELADO)`**

---

## 1. Artefactos congelados de `E8-D-DRM-DIAG7`

| Artefacto | Versión / Detalle | SHA-256 |
|---|---|---|
| `boot-e8-d-drm-diag7-linux-6.6.img` | Candidato oficial congelado OpenDisplay-A23 | `51c5f1e3e2ed247bea02179b76eb61f0b7bac4167a0628bcda0edf272967c1ef` |
| `Image.gz` | `6.6.163-00050-gaf82a779478f` (CI run `47743130230`) | `23388d05541749a3c769b898a2fb379e2c0aaa536eb01e189e3ed872a015e354` |
| `sm6225-samsung-a235m-e8-d-drm-diag3-symbols.dtb` | DTB funcional de DIAG3–DIAG7 (`&dispcc`, `&qupv3_id_0`, `&gpi_dma0` activos) | `3fea0c11f3c36be6ec4fddf037683321e9c8e205242a82d7721334c5f04ee261` |
| `initramfs-e6-drm-diag3.cpio.gz` | Initramfs freestanding (`drm_info`, `drm_pattern`, `drm_penguin`, `bl_set`) | `b0bb12f47dbc959abda755ef5c54db53cd95f496c281a2843fe08a8328f7be8b` |
| `dtbo-control-e3-g.img` | DTBO `E3-G` intacto | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |

---

## 2. Parches introducidos en Misión 7.37 (`0046`–`0050`)

1. **Parche `0046` (`87ce3dbb2`):** `drm/msm/dpu: support 1-LM/1-DSC/1-INTF topology on single-DSC hardware (SM6225 DPU 6.10.0)` — resolvió `DRM_IOCTL_MODE_SETCRTC` `-119` (`EREMOTEIO`).
2. **Parche `0047` (`18540cb39`):** `drm/msm/dpu: compress horizontal active timing for DSI DSC video mode` (`dpu_encoder.h`, `dpu_encoder.c`, `dpu_encoder_phys_vid.c`) — comprime `timing->width`/`xres` (`1080 → 360`, `hsync_period = 840`) estrictamente bajo `INTF_DSI && timing->compression_en`, sin activar `INTF_CFG2_DCE_DATA_COMPRESS` (`BIT(12)`, exclusivo de DPU `7.0+`). Corrigió el refresco de `48.481 Hz` a **`90.000 Hz`** exactos y eliminó `DSI_ERR_STATE_FIFO` (`status=4` → **`0`**).
3. **Parche `0048` (`198e87189`):** `drm/panel: nt36672c-pm6585jb3: implement DCS 0x51 backlight control coordinated with S2DPS01A01` — registra `nt36672c-backlight` (`max=255`, default `0x7F`), coordina `S2DPS01A01` vía `devm_of_find_backlight()`, transmite `MIPI_DSI_DCS_LONG_WRITE { 0x51, level }` en LPM, hace rollback ante error y cachea `bl->enabled` en `s2dps01a01_configure()`.
4. **Parche `0049` (`0ce0aad88`):** `drm/panel: nt36672c-pm6585jb3: parse 'Delay <N>ms' suffix and log line-numbered init errors` — analiza `Delay 105ms` con sufijo `"ms"` (`samsung,mdss_dsi_on_tx_cmds_revA`, `5 231 B`, `396` líneas exactas vs Stock `running.dts`), rechaza directivas inesperadas y registra línea y comando ante cualquier error (`20/20` pruebas unitarias PASS).
5. **Parche `0050` (`c6269aa19`):** `drm/panel: nt36672c-pm6585jb3: set prepare_prev_first so DSI host powers on before prepare()` — una sola línea (`ctx->panel.prepare_prev_first = true;`) para que `msm_dsi_manager_bridge_pre_enable()` encienda PHY + LP11 (`msm_host->power_on = true`) antes de transmitir el comando `#0` de `nt36672c_prepare()`.

---

## 3. Resultados físicos verificados (`10/10 PASS`)

| # | Prueba física | Evidencia medida / confirmación | Veredicto |
|---|---|---|---|
| 1 | Arranque Linux 6.6 y Dual-ACM | `6.6.163-00050-gaf82a779478f`, `/dev/ttyACM0` + `/dev/ttyACM1` en `+21.64 s`, `apps_smmu` (`c600000.iommu`) activo (`48` CBs, `50` SMRs) | **PASS** |
| 2 | Encendido de host DSI antes de `nt36672c_prepare()` | `prepare_prev_first = true`; `0` errores `-EINVAL (-22)` en `dsi_host_transfer()` | **PASS** |
| 3 | Secuencia completa de inicialización del panel | `[1.529910] NT36672C vendor init complete: lines=396 cmds=395 delay_ms=105 pps=1 dcs11=1 dcs29=1`; `[1.661533] fb0: msmdrmfb` con **8 logos de Tux (`fbcon`)** fotografiados en pantalla física | **PASS** |
| 4 | Reguladores LCD activos | `lcd_vddi use=1`, `lcd_vsp use=1`, `lcd_vsn use=1`, `vreg_l18a` y `vreg_l4a` activos | **PASS** |
| 5 | Comandos DCS `0x11`, `0x29` y `0x51` | `dcs11=1`, `dcs29=1`, `bl/brightness=127`, `blic/brightness=255`, `blic/bl_power=0` | **PASS** |
| 6 | Patrón visual `1080 × 2408 @ 90 Hz` | `DRM_VBLANK: intervals=180 ok=180 seq=20..200 dt_us=1999982 rate=90.000Hz` (`1080x2408@90Hz clk=348192kHz htot=1560 vtot=2480`) | **PASS** |
| 7 | Ausencia de errores FIFO, SMMU y DSI | `dmesg grep dsi_err`: `0` líneas; `0` fallos SMMU; `0` errores DSI/DCS; `0` Oops/panic | **PASS** |
| 8 | Confirmación visual física (Denis) | Confirmadas y fotografiadas las 3 vistas: (1) 8 Tux `fbcon`, (2) patrón de 8 barras RGB + ajedrezado + retícula verde (`drm_pattern`), (3) animación Tux (`drm_penguin`) | **PASS** |
| 9 | Ejecución de `drm_penguin` | `DRM_PENGUIN: PASS frames=335 dt_us=23733452 fps=14.115` (render pure KMS/CPU double-buffered a 90 Hz físicos, fin limpio tras completar la secuencia) | **PASS** |
| 10 | Regulación gradual de brillo y estabilidad térmica `120 s` | `bl_set 32 → 64 → 127 → 192 → 255 → 127` (`0` errores) **confirmado visualmente por Denis** (subida y bajada de intensidad física visibles); estabilidad térmica `120 s` a 90 Hz: TSENS **`35.5 °C – 37.8 °C`** (estado estable `37.0–37.4 °C`), `0` errores DSI/DCS/SMMU | **PASS** |

---

## 4. Restauración de Stock `4.19.157-perf` e integridad verificada vía KernelSU

Confirmado en vivo sobre `R58T43LK9LJ` (`Linux localhost 4.19.157-perf`, `sys.boot_completed=1`):

- **`/dev/block/by-name/boot`:** `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**MATCH bit-a-bit**)
- **`/dev/block/by-name/dtbo`:** `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**MATCH bit-a-bit**)
- **6/6 regiones GPT (`dd bs=4096 count=6`):**
  - `sda`: `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` (**MATCH**)
  - `sdb`: `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` (**MATCH**)
  - `sdc`: `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` (**MATCH**)
  - `sdd`: `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` (**MATCH**)
  - `sde`: `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` (**MATCH**)
  - `sdf`: `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` (**MATCH**)

---

## 5. Conclusión

**OpenDisplay-A23 (`E8-D-DRM-DIAG7`) queda oficialmente congelado** como la primera referencia funcional completa de vídeo nativo 90 Hz con DSC 1.1, framebuffer KMS, animación por CPU y control físico de brillo en Samsung Galaxy A23 4G (`SM-A235M`, Linux `6.6.163`). Se habilita la transición a la **Misión 7.38** (integración física OpenDisplay + OpenUFS RO).
