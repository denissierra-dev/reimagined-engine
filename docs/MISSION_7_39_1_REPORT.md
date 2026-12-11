# MISIÓN 7.39.1 — OpenTouch-A23 First Touch (`E8-DUT-FT1`)

- **Fecha:** 2026-12-10 / 2026-12-11
- **Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `R58T43LK9LJ`, Qualcomm SM6225 / Khaje)
- **Candidato probado (flasheo único autorizado):**
  - `--BOOT`: `boot-e8-dut-ft1-private-linux-6.6.img` (estrictamente local en `/mnt/khaje-linux`, **NO publicado en Git/GitHub**), `15 458 304 B`, SHA-256 `2404db61566fa7122682ac694168cd353a0bd9de48ae4d38298d2ea273bb6562`
  - `--DTBO`: `dtbo-control-e3-g.img`, `4 096 B`, SHA-256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - Kernel: `Linux 6.6.163-00055-g68b2673f4f0e` (`Image.gz` `355dc21c...`) + `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` (`0edfe9ce...`) + `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`3f62727c...`, con firmware privado `/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` `139 264 B` SHA-256 `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`)
- **Veredicto global de la misión:** **ÉXITO PARCIAL CON CAUSA RAÍZ 100 % AISLADA EN FT6 (`OPENTOUCH-FIRST-TOUCH = NO-GO` pendiente de corrección de 10 líneas en `novatek-nt36672c-spi.c`; `FT1–FT5`, `FT7`, coexistencia Display/UFS RO, `panel_cycle 1` y recuperación Stock `4.19.157-perf` = `PASS`)**.

---

## 1. Preflight Obligatorio (100 % PASS antes de flashear)

1. **`25/25` sumas SHA-256 de Misión 7.39:** `PASS` (`m39_sha256_check.log`).
2. **ADB USB + KernelSU en Stock `4.19.157-perf`:** `PASS` (`sys.boot_completed=1`, batería `49 %`, `33.7 °C`, `reset_reason=MPON`, `BOOT` `fdf58351...` `MATCH`, `DTBO` `9d490f7e...` `MATCH`, **`6/6` regiones GPT `sda–sdf` 24 576 B `MATCH`**).
3. **Diagnóstico no destructivo en Stock `4.19.157-perf`:**
   - **GENI SE0 (`4a80000.spi`) confirmado empíricamente en modo GPI DMA:** `gpi_dma4a00000_gpii1` (GIC 368) registró **`40 644` IRQs**, mientras `spi_geni` (GIC 359) registró **`0` IRQs**.
   - **IRQ táctil confirmada:** `msmgpio 34 Edge NVT-ts` registró **`38 999` IRQs**.
4. **Correcciones de preflight antes del único flasheo:**
   - **Typo de 1 carácter en hash esperado de firmware:** el binario auténtico de Samsung (`kernel-4.19.157/firmware/tsp_novatek/nt36672_a23_csot.bin`, `OpenTouch-A23/references/README.md` y `MISSION_7_39_SHA256SUMS.txt`) tiene SHA-256 `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` (`...67a0b3bc...`); un documento anterior transcribió `...67a0a3bc...`. Corregido en `stage_private_fw_initramfs_7391.sh` y verificado bit-a-bit tras desempaquetar el ramdisk.
   - **Auditoría del initramfs (`E6-DRM-TOUCH-DIAG4.1`):** se detectaron antes del flasheo dos mejoras necesarias en userspace (sin tocar kernel/DTB/DTBO): (a) compartir el descriptor DRM master `drm_acquire_card0()` entre `drm_diag.c` y `touch_diag.c` para evitar `-EACCES` en `touch_test` tras `drm_pattern`, y (b) añadir `panel_cycle [1..5]` para ejecutar ciclos reales `SETCRTC OFF→ON` (`nt36672c_unprepare()` / `nt36672c_prepare()`) en FT11. Compilado con `-Werror` y `62/62` tests host `PASS`.
5. **Validación offline completa del candidato privado (`boot-e8-dut-ft1-private-linux-6.6.img`):** `unpack_bootimg` `3/3` `MATCH`, `fdtoverlay` `PASS`, `libufdt` A12 `PASS` (`0.001108 s`), `libufdt` A15 `PASS` (`0.001252 s`), Samsung-legacy `repro_harness_dbg` & `repro_harness_ubsan_mem` `PASS` (`used=81 306 B`, **`slack = +3 870 B`**).

---

## 2. Matriz de Resultados Físicos FT1–FT12

| Etapa | Prueba | Estado Físico Real | Evidencia Directa |
|---|---|---|---|
| **FT1** | Arranque Linux 6.6 y Dual-ACM | **PASS** | Primer intento (`24 s` hasta `1d6b:0104`), `6.6.163-00055-g68b2673f4f0e`, `uptime = 309.83 s`, `34 977 B` ACM0 + `194 989 B` ACM1, `0` fallos SMMU, `0` deferred, TSENS `33.2–35.5 °C` |
| **FT2** | OpenDisplay `1080×2408 @ 90 Hz` | **PASS** | `drm_info`: `1080x2408@90Hz`, `drm_pattern`: `180/180` vblanks (`dt_us=2000920`, **`89.958 Hz`**), `0` `DSI_ERR_STATE_FIFO` |
| **FT3** | GENI SPI0 y confirmación FIFO/GPI DMA | **PASS** | `4a80000.spi` probed (`13.9 ms`), **GPI DMA confirmado empíricamente**: `gpi-dma` IRQ `84` (`633` IRQs) y `85` (`33` IRQs), `4a80000.spi` IRQ `88` (`0` IRQs) |
| **FT4** | Identificación del trim ID Novatek | **PASS** | `NT36xxx trim ID 0c0000726603 @ 0x1f64e -> NT36672C/NT36675 (event_buf=0x22d00 hw_crc=2)` leído en silicio real en arranque y tras `panel_cycle 1` |
| **FT5** | Descarga del firmware exclusivamente a SRAM | **PASS** | `nt36672_a23_csot.bin` parseado (`write_size=0x20000 ver=0x12 ic=02 proj=35 panel=00 parts=18`); 18 particiones transferidas a SRAM y **`nvt_check_reset_state()` retornó `0` (`0xA0..0xAF` en `0x22D60`) 6/6 veces** |
| **FT6** | CRC hardware y boot-ready | **FAIL (causa raíz aislada)** | Falso `-EILSEQ (-84)` en `nvt_verify_hw_crc()`: `flag=0xff ILM 0xffffffff!=0xfc7060db DLM 0xffffffff!=0x5c2dd8c4` por leer registros solo-bootloader `0x3F1xx` **después** de que el MCU ya arrancó el firmware en SRAM |
| **FT7** | Registro dispositivo Linux Input | **PASS** | `/dev/input/event0` (`Novatek NT36672C Touchscreen`, `MT_SLOT 0..9`, `X 0..1079`, `Y 0..2407`, `DIRECT=1`, `irq=89 msmgpio 34 Edge`) |
| **FT8** | Interrupciones GPIO34 y primeros eventos | **BLOQUEADA POR FT6** | Al fallar FT6 con `-84`, `nvt_start_io()` mantuvo IRQ 89 enmascarada (`TOUCH_IRQ_TOTAL=0`) |
| **FT9** | Coordenadas, desplazamientos y multitáctil (`touch_test`) | **NO EJECUTADA** | Detenido conforme a restricción de seguridad tras aislar FT6; sin validación visual |
| **FT10** | Coexistencia Display + brillo + eventos táctiles | **NO EJECUTADA** | Bloqueada por FT6 (brillo inicial `127/255` y Display 90 Hz sin regresiones) |
| **FT11** | Ciclos apagado/encendido del panel | **PARCIAL PASS (1 ciclo)** | `panel_cycle 1` (`OFF→ON`) ejecutó `nt36672c_unprepare()` → `nt36672c_prepare()` → `NT36672C_PANEL_POWERED` (`rc=0`), re-leyó `0c0000726603` y re-ejecutó descarga SRAM sin fallos SMMU/DSI |
| **FT12** | Estabilidad conjunta (`120 s + 600 s`) y recuperación Stock | **RECUPERACIÓN PASS / ESTABILIDAD 720 s POSPUESTA** | Durante `309.83 s`: `ufs_ro_verify` **`6/6` (`18/18` SHA-256 `MATCH`)**, `0` errores SMMU/DSI/UIC. Recuperación Stock `4.19.157-perf`: **`100 % PASS`** (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `sys.boot_completed=1`, `pstore=0`, `reset_reason=MPON`) |

---

## 3. Causa Raíz de FT6 y Corrección Propuesta para el Siguiente Candidato (`E8-DUT-FT2`)

Ver análisis completo en `OPENTOUCH_FT6_ROOT_CAUSE_REPORT.md`:

- **Hecho demostrado:** tanto en arranque (`t=2.025–2.652 s`, `~208 ms/intento`) como tras `panel_cycle 1` (`t=207.770–213.773 s`), `nvt_configure_download()` → `nvt_boot_ready()` → `nvt_check_reset_state()` devolvió **`0`** las 6 veces consecutivas, demostrando que el bootloader hardware del NT36672C verificó el CRC de ILM/DLM, salió de ROM bootloader y arrancó el firmware en SRAM (escribiendo `0xA0..0xAF` en `0x22D60`).
- **Defecto en el driver (`novatek-nt36672c-spi.c:403`):** al llamar incondicionalmente a `nvt_verify_hw_crc()` *después* de `nvt_check_reset_state() == 0`, intentó leer los registros `0x3F133`/`0x3F120`/`0x3F124` que el silicio deshabilita al salir del bootloader (`0xFF`). En Samsung `nt36xxx_fw_update.c:954-971`, `nvt_read_bld_hw_crc()` **solo** se ejecuta en la rama `fail:` cuando `nvt_check_fw_reset_state()` falla.
- **Corrección mínima requerida (pendiente de nueva autorización y compilación CI):**
  1. En `nvt_download_firmware()`, cuando `nvt_configure_download()` (`nvt_check_reset_state`) devuelva `0`, validar `nvt_log_fw_info()` (`EVENT_MAP_FWINFO 0x78`, comprobando `(buf[0] + buf[1]) == 0xff` y registrando `ver`, `tx`, `rx`, `abs_x`, `abs_y`) y salir con `0` para habilitar IRQ 89 (`GPIO34`).
  2. Reservar `nvt_dump_bld_hw_crc()` (`0x3F133`/`0x3F120`/`0x3F124`) exclusivamente para el diagnóstico de fallo cuando `nvt_check_reset_state()` agote reintentos, replicando fielmente Samsung `nt36xxx_fw_update.c:957-971`.
