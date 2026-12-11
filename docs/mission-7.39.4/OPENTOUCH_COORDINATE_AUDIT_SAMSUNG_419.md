# OPENTOUCH_COORDINATE_AUDIT_SAMSUNG_419 — Auditoría de `FWINFO` y Límites de Coordenadas `Y` (`2408` vs `2520`)

## 1. Secuencia Exacta en Samsung `4.19.157` (`nt36xxx.c`)

Verificado línea por línea en `/mnt/khaje-linux/home/kernel-4.19.157/drivers/input/touchscreen/novatek/nt36523_spi/nt36xxx.c`:

1. **Lectura del Device Tree (`nvt_parse_dt`, líneas 1563–1566):**
   - Lee `novatek,resolution = <1080 2408>` → `platdata->abs_x_max = 1080`, `platdata->abs_y_max = 2408`.
2. **Registro Linux Input (`nvt_ts_probe`, líneas 3123–3125 y 3158):**
   - Registra `ABS_MT_POSITION_X` en `[0..1080]` y `ABS_MT_POSITION_Y` en `[0..2408]` **antes** de descargar el firmware.
   - Confirmado en vivo en Stock `4.19.157-perf` mediante `getevent -p /dev/input/event4`:
     `002f: 0..9`, `0035 (ABS_MT_POSITION_X): 0..1080`, `0036 (ABS_MT_POSITION_Y): 0..2408`.
3. **Descarga SRAM y lectura `FWINFO` (`nvt_ts_fw_update_on_probe` línea 3192 → `nvt_get_fw_info` líneas 957–1005):**
   - Lee `EVENT_MAP_FWINFO (0x22D78)` (17 bytes).
   - Valida **únicamente** `(buf[1] + buf[2]) == 0xFF` (línea 983); **no** compara `buf[1]` (`0xA0`) contra `fw[0x1F000]` (`0x12`).
   - Sobrescribe `ts->platdata->abs_x_max = 1080` y `ts->platdata->abs_y_max = 2520` desde `FWINFO` (líneas 973–974), **sin** llamar de nuevo a `input_set_abs_params()`.
   - Confirmado en vivo en `reset_klog.log:14572` y en Linux 6.6 `E8-DUT-FT2`: `fw_ver=0xA0 (~0x5F), x_num=16, y_num=36, abs_x_max=1080, abs_y_max=2520, fw_type=0x01`.
4. **Reporte de coordenadas (`nvt_ts_touch_report`, líneas 2492–2507):**
   - Decodifica `read_x` y `read_y` (12 bits).
   - Rechaza únicamente si `(read_x > platdata->abs_x_max) || (read_y > platdata->abs_y_max)` (en runtime: `> 1080` o `> 2520`).
   - Reporta `read_x` y `read_y` **íntegros sin escalado ni recorte/clamp arbitrario** mediante `input_report_abs(ABS_MT_POSITION_X/Y)`.

## 2. Implementación Exacta en el Parche `0057` (`E8-DUT-FT3`)

- **Sin escalado ni clamp arbitrario:** `novatek-nt36672c-spi.c` reproduce fielmente el comportamiento de Samsung:
  1. `nvt_probe()` inicializa `ts->fw_abs_x_max = 1080`, `ts->fw_abs_y_max = 2408` y registra Linux Input en `0..1080 × 0..2408` (idéntico a Stock `sec_touchscreen`).
  2. `nvt_verify_fw_info()` exige `buf[0] != 0 && (buf[0] + buf[1]) == 0xff` + `x_num/y_num/abs_x/abs_y` válidos (preservando HW-CRC en bootloader y `nvt_dump_bld_hw_crc()` en fallo).
  3. Al arrancar el firmware en SRAM, actualiza `ts->fw_abs_x_max = fw_info.abs_x` (`1080`) y `ts->fw_abs_y_max = fw_info.abs_y` (`2520`).
  4. `nvt_decode_frame_limits()` filtra con `x <= ts->fw_abs_x_max && y <= ts->fw_abs_y_max` y entrega `x`/`y` **verbatim** a `touchscreen_report_pos()` (`input_report_abs()`).
- **Diferencia menor documentada respecto a Stock `4.19.157`:** `touchscreen_parse_properties()` en Linux 6.6 interpreta `touchscreen-size-x = <1080>`, `touchscreen-size-y = <2408>` como tamaño de píxeles, fijando `absinfo.maximum` en `0..1079` y `0..2407` (frente a `0..1080` y `0..2408` en Samsung 4.19). El reenvío de valores `read_x`/`read_y` por `input_report_abs()` no realiza recorte en ninguno de los dos kernels; en `touch_test` el renderizado de píxeles recorta de forma segura al framebuffer `1080×2408` mientras el HUD muestra las coordenadas reales recibidas.
