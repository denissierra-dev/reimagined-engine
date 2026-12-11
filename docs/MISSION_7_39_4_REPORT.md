# MISIÓN 7.39.4 — Parche `0057` y Preparación Offline de `E8-DUT-FT3`

- **Fecha:** 2026-12-11
- **Estado físico:** **NO FLASHEADO TODAVÍA — PENDIENTE DE AUTORIZACIÓN EXPRESA.** OpenTouch-A23 **NO se declara funcional** hasta capturar eventos táctiles físicos reales, multitáctil, ausencia de contactos fantasma y coexistencia estable en `E8-DUT-FT3`.
- **Commits:**
  - Kernel worktree (`khaje-core/sm6225-6.6-e8-touch`): **`8a4c500ed`** (parche `0057` sobre `d73a31cd4`, tree `f9ca87acf24414bbe4b8f42fa21d5dc7bf89fa0d`, `0001`–`0056` preservados intactos)
  - CI worktree (`ci/a235m-e8-mission-7.39`, sin blobs): **`4d4189c`** (`denissierra-dev/reimagined-engine`)
  - GitHub Actions CI Run: **[`48859499550`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/48859499550)** (`build`: `success` en **`4m11s`** con `ccache` `87.25 %`; `devicetree`: `success` en `5m45s`)

---

## 1. Cambios del Parche `0057` (Fidelidad Exacta a Samsung `4.19.157`)

Ver auditoría detallada en `OPENTOUCH_COORDINATE_AUDIT_SAMSUNG_419.md`:

1. **Validación `FWINFO` alineada con `nt36xxx.c:957-1005`:** `nvt_parse_fw_info()` exige `buf[0] != 0 && (u8)(buf[0] + buf[1]) == 0xff` más `x_num/y_num/abs_x/abs_y` válidos — elimina la comparación injustificada `0xA0 != 0x12`, aceptando el `FWINFO` real `0xA0/0x5F` (`1080×2520`) confirmado en vivo tanto en Stock `4.19.157` como en `E8-DUT-FT2`, y rechazando complemento corrupto o versión `0x00/0xFF`.
2. **Integridad hardware preservada al 100 %:** `nvt_arm_hw_crc_and_boot_ready()`, `nvt_check_reset_state()`, `nvt_dump_bld_hw_crc()` en la ruta de fallo, `IRQF_ONESHOT | IRQF_NO_AUTOEN`, `nvt_release_all()` y `nvt_is_esd_handshake()` se mantienen íntegros.
3. **Límites de coordenadas `Y` sin escalado ni clamp arbitrario (`nt36xxx.c:973-974, 2494, 3123-3125`):**
   - `nvt_probe()` registra el dispositivo Linux Input en `0..1080 × 0..2408` (resolución DT, coincidente con Stock `getevent -p /dev/input/event4`) e inicializa `fw_abs_x_max=1080`, `fw_abs_y_max=2408`.
   - Al arrancar SRAM, `nvt_download_firmware()` actualiza `ts->fw_abs_x_max = fw_info.abs_x` (`1080`) y `ts->fw_abs_y_max = fw_info.abs_y` (`2520`), sin volver a modificar los parámetros del dispositivo Input.
   - `nvt_decode_frame_limits()` descarta únicamente `x > fw_abs_x_max || y > fw_abs_y_max` y entrega `x`/`y` **verbatim** sin escalar ni recortar.
4. **Regresiones host (`tests/opentouch/nt36672c-core-test.c`, `-std=c11 -O2 -Wall -Wextra -Werror`):** **`NT36672C core tests: PASS`** incluyendo `FWINFO 0xA0/0x5F 1080×2520`, límites `Y = 2408 / 2409 / 2520 / 2521` bajo `max_y = 2408` y `max_y = 2520`, multitáctil simultáneo de 10 contactos, liberación completa, ESD handshake, CRC incorrecto, timeout y 3 ciclos de panel.

---

## 2. Validación CI `48859499550` y Candidato Privado Local `E8-DUT-FT3`

| Artefacto / Verificación | Valor / Resultado |
|---|---|
| **`boot-e8-dut-ft3-private-linux-6.6.img`** (`15 458 304 B`, solo host) | `4aa932cd591b63cb6ac1c8a607d0e65430d288cbe66db1199e61924bfd7bea4b` |
| **`dtbo-control-e3-g.img`** (`4 096 B`) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |
| `Image.gz` (`6.6.163-00057-g57499b1ae3bf`, `15 269 024 B`) | `9e15f019879fdce2034eacbdbecff6f8b3ad32e0d1cb53e439bd493941da0941` |
| `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`99 616 B`) | `3f62727c8e1ef80f9b3a364da9f51ef28477f64a46b099ebbe94ee5db9928ad2` |
| `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` (`81 280 B`) | `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6` |
| **CI `48859499550`** | `1156/1156` `SHA256SUMS` `OK`, `0` warnings `W=1`, `9/9` `dt_binding_check`, `7/7` `dtbs_check`, `7/7` símbolos en `System.map` |
| **`unpack_bootimg` + 4 motores overlay** | `3/3` `EXACT MATCH`, `fdtoverlay` + `libufdt` A12 (`0.000896 s`) + A15 (`0.000859 s`) + Samsung-legacy `repro_harness_dbg`/`ubsan_mem` **`PASS` (`slack=+3 870 B`)** |
| **Referencias congeladas + Stock `4.19.157`** | **`10/10` EXACT MATCH** |
