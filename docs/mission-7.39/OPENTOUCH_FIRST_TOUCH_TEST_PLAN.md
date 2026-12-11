# OPENTOUCH_FIRST_TOUCH_TEST_PLAN — Plan Físico Controlado T6 (`FT1`–`FT12`)

- **Misión:** 7.39 — Validación Física First Touch (`E8-DUT-FT1`)
- **Fecha:** 2026-12-10
- **Prerrequisito obligatorio:** Autorización expresa del propietario para (a) staging privado del firmware `nt36672_a23_csot.bin` (`3f5b36e3...`) en initramfs local y (b) flasheo exclusivo de `--BOOT` (`boot-e8-dut-ft1-private-linux-6.6.img`) y `--DTBO` (`dtbo-control-e3-g.img`). **Ningún flasheo ni reinicio autorizado en esta misión de preparación.**

---

## 1. Comandos allowlisted preparados en `E6-DRM-TOUCH-DIAG4` (`/init`)

Todos los comandos anteriores de `E8-DU-STABLE` (`drm_info`, `drm_pattern`, `drm_penguin`, `bl_set`, `ufs_ro_info`, `ufs_ro_verify`) permanecen intactos. Se añaden 3 comandos de diagnóstico First Touch (verificados con `62/62` pruebas unitarias host + binario AArch64 estático `32 KiB`):

1. **`touch_info`**: inspecciona `/sys/bus/spi/devices/spi0.0/driver`, `/proc/bus/input/devices`, capacidades evdev (`EVIOCGNAME`, `EVIOCGID`, `EVIOCGPROP` `INPUT_PROP_DIRECT`, `EVIOCGABS` para `MT_SLOT 0..9`, `MT_X 0..1080`, `MT_Y 0..2408`, `MAJOR`, `PRESSURE`) y `/proc/interrupts` filtrado para `4a80000.spi`, `gpi`, `spi0.0`.
2. **`touch_events [1..60]`**: captura en tiempo real eventos MT Type B sobre `/dev/input/eventN` (`O_RDONLY | O_NONBLOCK`), imprimiendo tramas `SYN#`, contactos simultáneos, coordenadas `(x, y)` por slot `S0..S9` y delta de IRQs.
3. **`touch_test [3..120]`**: prueba visual interactiva pura sobre DRM/KMS + CPU (`1080×2408`, sin Adreno ni Android):
   - Fondo degradado Khaje Core + retícula de coordenadas (`120 px`).
   - Tux saludando con aleta animada en tiempo real (`penguin_draw_scene` + `penguin_draw_wave_wing`).
   - HUD superior con contador de contactos activos (`N/10`), contador de IRQs, eventos, tramas `SYN` y coordenadas X/Y en tiempo real de los 10 slots `S0..S9`.
   - Retículas independientes con 10 colores de alto contraste por slot y trazado persistente de movimientos en pantalla.

---

## 2. Matriz de etapas físicas T6 (`FT1`–`FT12`)

| Etapa | Objetivo | Comando / Observación | Criterio de aprobación (`PASS`) |
|---|---|---|---|
| **FT1** | Arranque y estabilidad Dual-ACM | `uname`, `uptime`, `deferred`, `dmesg errors`, `/dev/ttyACM0` + `/dev/ttyACM1` | Linux `6.6.163-00055-*`, `8/8` CPUs, Dual-ACM activo, `0` fallos SMMU/NOC/XPU, `0` dispositivos diferidos |
| **FT2** | Regresión OpenDisplay a `90 Hz` | `drm_info`, `drm_pattern`, `drm_penguin` | `1080×2408 @ 90.00 Hz` (`180/180` vblanks), `DSI_ERR=0`, `S2DPS01A01` activo |
| **FT3** | Inicialización GENI `SPI0` + modo real | `dmesg grep 4a80000`, `touch_info` | `4a80000.spi` sondeado (`rc=0`), `i2c0` ausente, determinación empírica de `FIFO/SE_DMA` vs `GPI_DMA` en `/proc/interrupts` |
| **FT4** | Identificación trim ID Novatek | `dmesg grep NT36` | Registro `NT36xxx trim ID ... @ 0x3f004 -> NT36672C/NT36675 (event_buf=0x22d00 hw_crc=2)` (o perfil tabla Samsung válido) |
| **FT5** | Descarga de firmware a SRAM volátil | `dmesg grep firmware` | `request_firmware("tsp_novatek/nt36672_a23_csot.bin")` exitoso, `write_size=0x20000`, `ver=0x12`, `18` particiones escritas a SRAM |
| **FT6** | Verificación HW CRC y `boot-ready` | `dmesg grep boot-ready` + `FW info` | `state=0xa0..0xaf`, `ILM_CRC=0xfc7060db`, `DLM_CRC=0x5c2dd8c4` exactos, `FW info` complement check OK |
| **FT7** | Registro Linux Input (`evdev`) | `touch_info` | `/dev/input/eventN` `"Novatek NT36672C Touchscreen"`, `bustype=0x1c` (`BUS_SPI`), `DIRECT=1`, `MT_SLOT 0..9`, `X 0..1080`, `Y 0..2408` |
| **FT8** | Interrupciones `GPIO34` y eventos físicos | `touch_events 15` | `0` IRQs espurias en reposo; incremento monotónico de `spi0.0` IRQ y tramas `SYN` al tocar la pantalla |
| **FT9** | Coordenadas, trazado y multitáctil (`1..10`) | `touch_test 45` | Toque simple, 4 esquinas, arrastre fluido con trazo visible, 2 dedos y hasta 10 dedos simultáneos con liberación limpia (`active=0`, `0` slots pegados) |
| **FT10** | Coexistencia con brillo y `90 Hz` | `bl_set 32→127→255→127` + `drm_pattern` + `touch_events 10` | Brillo estable, `90.00 Hz` sin underruns (`DSI_ERR=0`), táctil sin degradación |
| **FT11** | Ciclos controlados de apagado/encendido del panel | Ciclo DRM DPMS/blank-unblank o suspend/resume controlado | `NT36672C_PANEL_POWERING_OFF` drena IRQ antes de `unprepare()`; `NT36672C_PANEL_POWERED` recarga SRAM y restablece eventos táctiles sin cuelgues ni errores de rail |
| **FT12** | Estabilidad térmica, OpenUFS RO y recuperación Stock | `thermal`, `ufs_ro_verify`, restauración Stock `BOOT`+`DTBO` + verificación `6/6` GPT | TSENS estable (`< 45 °C`), `ufs_ro_verify 18/18 MATCH`, Stock `4.19.157` operativo (`sys.boot_completed=1`), `BOOT`/`DTBO`/`6/6` GPT idénticos bit-a-bit |

---

## 3. Procedimiento de contingencia y aborto seguro

- Si `FT3`–`FT6` falla (p. ej., trim ID inesperado o modo GPI/SPI incompatible): el panel a `90 Hz` y Dual-ACM permanecen operativos; capturar `dmesg` completo + `touch_info`, **no** realizar escrituras crudas ni modificar registros, y restaurar Stock `BOOT` (`fdf58351...`) + `DTBO` (`9d490f7e...`) vía Heimdall.
- Si `FT8` muestra tormenta de IRQs en `GPIO34` sin contacto físico: detener prueba, restaurar Stock y revisar polaridad eléctrica de `GPIO34` antes de un segundo intento.
- `E8-DU-STABLE` (`d3f1e6a3...`) y los backups Stock (`fdf58351...`, `9d490f7e...`) permanecen inmutables en todo momento.
