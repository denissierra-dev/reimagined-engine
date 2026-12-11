# MISIÓN 7.39.3 — Validación Física Controlada `E8-DUT-FT2` (`6.6.163-00056-gbeac3603fd40`)

- **Fecha:** 2026-12-11
- **Candidato probado (flasheo único autorizado):**
  - `--BOOT`: `boot-e8-dut-ft2-private-linux-6.6.img` (`15 462 400 B`), SHA-256 `c074046118c5dd835f6d9452d7b81c53f57a0fdf6e94e17ca8a82543207ff48b`
  - `--DTBO`: `dtbo-control-e3-g.img` (`4 096 B`), SHA-256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Veredicto:** **AVANCE FÍSICO DECISIVO (`FT1–FT5` + ejecución real en SRAM confirmada bit-a-bit idéntica a Stock `4.19.157`; `FT6` rechazó `FWINFO` por 1 sola comprobación excesiva `0xa0 != 0x12` que Samsung no realiza; recuperación Stock `4.19.157-perf` = `100 % PASS`).** OpenTouch-A23 permanece **NO declarado funcional** hasta capturar eventos táctiles reales en `E8-DUT-FT3`.

---

## 1. Hito Físico Demostrado en `E8-DUT-FT2` (`uptime = 230.83 s`, brillo ~30 %)

1. **Preflight y seguridad térmica:** se detectó inicialmente batería al `6 %` (`3.595 V`), se pausó preventivamente hasta cargar al **`68 %` (`4.095 V`, `31.9 °C`)**, se revalidaron `BOOT`, `DTBO` y `6/6` GPT `MATCH`, y tras arrancar en `18 s` se redujo el brillo a **`bl_set 76` (~30 %)** manteniendo **`display-thermal = 35.1 °C`** (rango TSENS `35.1–37.8 °C`).
2. **Demostración inequívoca de ejecución real del firmware Novatek en SRAM bajo Linux 6.6:**
   - Trim ID leído en silicio: `0c0000726603 @ 0x1f64e -> NT36672C/NT36675 (event_buf=0x22d00 hw_crc=2)`.
   - Descarga SRAM de `18` particiones + HW-CRC interno del bootloader ROM + `RESET_STATE_INIT (0xA0)` en `0x22D60`: **`PASS` en el primer intento (`retry=0`)**.
   - Lectura de `EVENT_MAP_FWINFO (0x22D78)` desde el firmware ejecutándose en SRAM:
     - **Linux `6.6.163-00056` (`E8-DUT-FT2`):** `ver=0xa0 ~ver=0x5f` (`0xa0 + 0x5f == 0xff`), `x=1080 y=2520`, registros bootloader `0x3F1xx` `gated=1` (`0xff`).
     - **Stock Samsung `4.19.157` (`reset_klog.log:14572` en este mismo SM-A235M):** `nvt_get_fw_info : fw_ver=160 (0xa0), x_num=16, y_num=36, abs_x_max=1080, abs_y_max=2520, max_button_num=0, fw_type=0x01`, `PID=5F49`, `fw_ver_ic = NO004949A0`.
   - **Coincidencia `100.000 %` bit-a-bit entre Linux 6.6 y Stock Samsung `4.19.157`.**
3. **Causa única del rechazo en `FT6` (`-84` / `TOUCH_IRQ_TOTAL=0`):**
   - El parche `0056` comparó `buf[0]` (`0xa0`, versión runtime del firmware en `0x22D78`) contra `image.version` (`0x12`, byte del contenedor en `0x1F000`).
   - En Samsung `kernel-4.19.157/drivers/input/touchscreen/novatek/nt36523_spi/nt36xxx.c:983`, `nvt_get_fw_info()` **únicamente** exige `(buf[1] + buf[2]) == 0xFF` (`0xa0 + 0x5f == 0xff`) y jamás compara `buf[1]` contra `fw[0x1F000]`.
   - Adicionalmente, `getevent -p /dev/input/event4` en Stock `4.19.157` confirmó que el dispositivo `sec_touchscreen` reporta `ABS_MT_SLOT 0..9`, `ABS_MT_POSITION_X 0..1080`, `ABS_MT_POSITION_Y 0..2408` (idéntico a nuestro DTS y driver).
4. **Cero regresiones en coexistencia:**
   - OpenDisplay `1080×2408 @ 89.883 Hz` (`180/180` vblanks, `0` `DSI_ERR`), brillo `76/255` (~30 %) aplicado limpiamente (`rc=3`).
   - OpenUFS RO: `ufs_ro_verify` **`6/6` (`18/18` SHA-256 `MATCH`)**, `0` UIC / `0` `host_reset`.
   - SMMU (`17..22`): **`0` fallos**, `deferred`: **`0`**, `gpi-dma`: `329` (GPII0) + `18` (GPII1), `spi_device_id` warning eliminado.

---

## 2. Recuperación Stock `4.19.157-perf` (`100 % PASS`)

- `uname -a`: `Linux localhost 4.19.157-perf #1 SMP PREEMPT Thu Nov 26 22:33:49 UTC 2026 aarch64`
- `sys.boot_completed`: **`1`**, batería **`68 %`**, `31.5 °C`, `reset_reason = MPON`, **`/sys/fs/pstore = 0` archivos**.
- `BOOT` (`fdf58351...`): **EXACT MATCH**; `DTBO` (`9d490f7e...`): **EXACT MATCH**; **`6/6` regiones GPT (`sda–sdf`, `24 576 B`): EXACT MATCH**.

---

## 3. Propuesta de Ajuste Quirúrgico (`Parche 0057` / `E8-DUT-FT3`, Pendiente de Autorización)

1. En `novatek-nt36672c-spi.c` (`nvt_verify_fw_info()`): pasar `expected_ver = 0` a `nvt_parse_fw_info()` (alineado 100 % con Samsung `nt36xxx.c:983`), manteniendo **íntegra** la verificación HW-CRC del bootloader + la validación obligatoria de `FWINFO` (`(buf[0] + buf[1]) == 0xff`, `buf[0] != 0`, `x_num > 0`, `y_num > 0`, `abs_x/abs_y` válidos) + `nvt_dump_bld_hw_crc()` en la ruta de fallo.
2. Actualizar `nt36672c-core-test.c` para probar explícitamente el caso real `0xa0/0x5f 1080×2520` (idéntico a Stock `4.19.157`) manteniendo las regresiones de complemento corrupto, CRC incorrecto, timeout y 3 ciclos de panel.
3. En `nvt_decode_frame()`: aceptar `y <= 2520` (clamped a `2408` si el firmware llegara a emitir `2409..2520` en el borde inferior) para evitar descartes silenciosos en el borde inferior de la pantalla.
