# MISIÓN 7.39.2 — Parche `0056` y Preparación Offline de `E8-DUT-FT2`

- **Fecha:** 2026-12-11
- **Estado físico:** **NO FLASHEADO TODAVÍA — PENDIENTE DE AUTORIZACIÓN EXPRESA DEL PROPIETARIO.** OpenTouch-A23 **NO se declara funcional** hasta capturar eventos táctiles físicos reales, multitáctil, ausencia de contactos fantasma y coexistencia estable en `E8-DUT-FT2`.
- **Commits:**
  - Kernel worktree (`khaje-core/sm6225-6.6-e8-touch`): **`d73a31cd4`** (parche `0056` sobre `ce4e22f82`, tree `bf617dec7d0bb2c9bbdf3f0de1ea7184a34949ab`, preservando `0001`–`0055` intactos)
  - CI worktree (`ci/a235m-e8-mission-7.39`, sin blobs): **`8c05d9f`** (`denissierra-dev/reimagined-engine`)
  - GitHub Actions CI Run: **[`48726546593`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/48726546593)** (`build`: `success` en `7m16s` con `ccache` `87.25 %` hit rate; `devicetree`: `success` en `4m47s`)

---

## 1. Contraste Línea por Línea con Samsung `4.19.157` (`nt36xxx_fw_update.c:954-972` y `nt36xxx.c`)

1. **Verificación de integridad hardware preservada íntegramente (NO eliminada):**
   - `nvt_arm_hw_crc_and_boot_ready()` conserva intacta la programación de ambos bancos HW CRC (`nvt_set_crc_bank()` de 3 bytes para ILM 17-bit `0x12D17` con `golden=0xfc7060db` y DLM con `golden=0x5c2dd8c4`), la activación de `NVT_BLD_CRC_EN_ADDR (0x3F30E |= 0x80)`, la limpieza de `EVENT_RESET (0x22D60 = 0)`, el comando `NVT_FW_CRC_ENABLE (0xAE)` en `0x22D50` y `NVT_BOOT_RDY_ADDR (0x3F10D = 1)` + `5 ms`.
   - De este modo, es el propio bootloader ROM del silicio `NT36672C` quien calcula el CRC32 hardware de ILM/DLM e impide el arranque si existe cualquier discrepancia.
2. **Corrección de la lectura post-transición a SRAM (`nt36xxx_fw_update.c:954-972`):**
   - Cuando `nvt_check_reset_state()` detecta `RESET_STATE_INIT (0xA0..0xAF)` en `0x22D60`, el MCU ya abandonó el ROM bootloader y los registros `0x3F133`/`0x3F120`/`0x3F124` quedan deshabilitados (`0xFF`).
   - El parche `0056` ya no consulta esos registros en el camino exitoso; en su lugar ejecuta la verificación **obligatoria** `nvt_verify_fw_info()` sobre `EVENT_MAP_FWINFO (0x22D78)` (hasta 3 intentos, `10 ms` entre ellos, conforme a Samsung `nt36xxx.c:957-1002`), exigiendo:
     - `(buf[0] + buf[1]) == 0xff` (complemento válido),
     - `buf[0] == image.version` (`0x12`, coincidencia exacta con el binario cargado),
     - `tx > 0`, `rx > 0`, `abs_x` y `abs_y` dentro de `[1..4096]`.
   - Si `nvt_verify_fw_info()` falla, el arranque **se rechaza** y reintenta (nunca habilita IRQ 89 con firmware inválido).
3. **Ruta diagnóstica CRC preservada en fallos (`nt36xxx_fw_update.c:846-904, 967-971`):**
   - `nvt_dump_bld_hw_crc()` lee `0x3F133` (`crc_done`, `ilm_crc_flag`, `dlm_crc_flag`), `0x3F100`/`0x3F120` (ILM golden vs result) y `0x3F104`/`0x3F124` (DLM golden vs result) únicamente cuando se agotan los reintentos tras fallo de `nvt_check_reset_state()` o `nvt_verify_fw_info()`, detectando además el caso `gated=1` (`0xFF`).
4. **Auditoría de decodificación táctil contra `nvt_ts_work_func()` / `nvt_ts_touch_report()` (`nt36xxx.c:1734-1748, 1890-1917, 2475-2645`):**
   - Verificado bit-a-bit `struct nvt_ts_event_coord` (`status = f[0] & 7`, `id = f[0] >> 3`, `x = (f[1]<<4)|(f[3]>>4)`, `y = (f[2]<<4)|(f[3]&0xf)`, `width = f[4]`, `pressure = f[5]`) y checksum complemento a 2 sobre `POINT_DATA_CHECKSUM_LEN = 65` (`sum(1..65) & 0xff == 0`).
   - Añadido `nvt_is_esd_handshake()` (`packet[1..6] == 0x77`, igual a `nvt_fw_recovery()`) para ignorar pulsos ESD del firmware sin emitir falsos errores de checksum ni soltar contactos.
   - Añadida tabla `nvt_spi_ids` (`"nt36672c-spi"`) para eliminar el aviso `has no spi_device_id` en `dmesg`.

---

## 2. Pruebas de Regresión Host (`tests/opentouch/nt36672c-core-test.c`)

Compilado con `-std=c11 -O2 -Wall -Wextra -Werror` en host y en CI `48726546593` (**`NT36672C core tests: PASS`**):

1. **Inicialización exitosa:** verifica transición `BOOT_RDY=1` → `0xA0` → `FWINFO` (`ver=0x12`, `1080×2408`) con **`dump_bld_calls == 0`** (cero lecturas post-boot a `0x3F1xx`).
2. **CRC hardware incorrecto:** bootloader detenido → timeout en `check_reset_state` (3 intentos) → **`dump_bld_calls == 1`**, decodificación exacta de `crc_done=1, ilm_crc_flag=1, dlm_crc_flag=0`, `ilm_match=false` (`0xdeadbeef != 0xfc7060db`), retorno de error (IRQ bloqueada).
3. **Timeout y `FWINFO` corrupto / versión errónea:** rechaza complemento inválido y `ver=0x11 != 0x12`, verifica detección `regs_gated=true`, nunca otorga PASS artificial.
4. **Recuperación tras 3 ciclos del panel (`OFF→ON`):** incluye fallo transitorio en intento 0 del ciclo 2 recuperado en intento 1, verificando secuencia `irq_enabled: false → true`.
5. **ESD handshake (`0x77×6`) y binario real `nt36672_a23_csot.bin`** (`write_size=0x20000`, `ver=0x12`, `parts=18`, `ILM=0x12d17`, `0xfc7060db`, `0x5c2dd8c4`).

---

## 3. Resultados CI `48726546593` (`W=1`, `ccache`, `dt_binding_check`, `dtbs_check`)

- **`kernel_release`:** `6.6.163-00056-gbeac3603fd40` (`1 130` módulos, `19 400` símbolos, `1156/1156` `SHA256SUMS` `OK`).
- **`ccache`:** `7 816 / 8 958` direct hits (**`87.25 %`**), compilación completa `W=1` en **`7m16s`**.
- **Warnings `W=1` en OpenTouch / OpenDisplay:** **`0` warnings / `0` errores**.
- **Símbolos verificados en `System.map` (`7/7`):** `nt36672c_panel_touch_register`, `nvt_probe`, `nvt_dump_bld_hw_crc`, `nvt_verify_fw_info`, `nvt_download_firmware`, `nvt_irq_thread`, `nvt_spi_ids`.
- **`devicetree` (`4m47s`):** `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`. DTB `sm6225-samsung-a235m-e8-dut-ft1.dtb` idéntico bit-a-bit al de Misión 7.39 (`cmp -s` `PASS`).

---

## 4. Nota Térmica Pendiente (OpenDisplay / OpenPower)

Se registra en `OPENDISPLAY_OPENPOWER_LCD_CHIN_THERMAL_NOTE.md` el calentamiento localizado observado por el usuario en el borde inferior delantero del panel LCD bajo Stock `4.19.157` dependiente del brillo (`83 %` frente a `30 %`), como línea pendiente de investigación de **OpenDisplay / OpenPower**. No se modificó ningún voltaje, regulador ni corriente de retroiluminación durante esta misión.
