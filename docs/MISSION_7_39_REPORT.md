# MISSION_7_39_REPORT — Integración OpenTouch-A23 sobre `E8-DU-STABLE` (`E8-DUT-FT1` LISTO PARA VALIDACIÓN FÍSICA)

- **Fecha:** 2026-12-10
- **Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, SM6225 / Khaje)
- **Referencia congelada preservada:** **`E8-DU-STABLE`** (`d3f1e6a37dc10429b54c7e0b67417a73b2d16d5e02bec67cc8ed380c6b124829`, OpenDisplay 90 Hz + OpenUFS RO, `C1–C11 PASS`, `342/342` SHA-256)
- **Candidato preparado (offline, sin blob propietario):** **`E8-DUT-FT1`** (`boot-e8-dut-ft1-nofw-linux-6.6.img`: `bf5c4fc115b5edc02c7af3681f74780776af3f687afae22c2fefd85acf42f34e` + `dtbo-control-e3-g.img`: `2758b258...`)
- **Kernel compilado en CI (`W=1`, `ccache` activo):** `6.6.163-00055-g68b2673f4f0e` ([GitHub Actions run `48714636088`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/48714636088), rama `ci/a235m-e8-mission-7.39`, commit `e6da926`, árbol Git `5893903ae33b7c20fbd18a6d39040d87098374f5`)
- **Estado de validación física OpenTouch:** **NO PROBADO EN HARDWARE TODAVÍA** (ningún flasheo ni reinicio ejecutado; no se declara OpenTouch funcional hasta obtener eventos táctiles físicos bajo Linux 6.6).

---

## 1. Resumen ejecutivo

Se completó íntegramente la auditoría T5 de OpenTouch-A23 (`b57fa0e94` / `09e583c77` / `1463ba273`), la auditoría sin activación de OpenGPU G4 (`2339640b6`), la verificación del cierre C11 de Misión 7.38, la corrección de **7 defectos bloqueantes** detectados en T5, la compilación ARM64 completa en GitHub Actions con `W=1` + `dt_binding_check` + `dtbs_check`, la construcción del entorno diagnóstico First Touch (`E6-DRM-TOUCH-DIAG4`: `touch_info`, `touch_events`, `touch_test` con fondo Khaje Core + Tux saludando + 10 contactos simultáneos y trazado CPU/KMS), y la validación offline completa (`fdtoverlay` + `libufdt` A12/A15 + harness legado Samsung `+3 870 B` slack + `unpack_bootimg` 3/3).

---

## 2. Defectos críticos descubiertos y corregidos en T5

1. **Makefile truncado en `b57fa0e94`:** faltaba `obj-$(CONFIG_TOUCHSCREEN_NOVATEK_NT36672C_SPI) += novatek-nt36672c-spi.o`. Restaurado en parche `0053`.
2. **Error de compilación por redefinición de `nvt_get_le32()`:** definido en `novatek-nt36672c-core.h:51` y redefinido en `novatek-nt36672c-spi.c:163`. Eliminado duplicado en parche `0053`.
3. **Kconfig/W=1:** eliminado símbolo inexistente `select INPUT_MT` y preservado `s2dps01a01.c` intacto (prototipo `W=1`).
4. **Perfil hardware `NT36672C` (`0x0C xx xx 72 66 03`) → `NT36675_memory_map` (`EVENT_BUF_ADDR = 0x22D00`, `hw_crc = 2`, 3 bytes de longitud):** demostrado matemáticamente porque `nt36672_a23_csot.bin` tiene `ILM.size = 0x12D17` (**17 bits**, que se habría truncado a `0x2D17` con 2 bytes). Corregido en parche `0053` con selección dinámica por tabla Samsung + fallback `0x1F64E`.
5. **Verificación HW CRC fuera de rango:** corregida lectura inválida de 72 bytes en `0x3F120` por verificación real de `R_ILM_CHECKSUM (0x3F120)` + `R_DLM_CHECKSUM (0x3F124)` + `BLD_ILM_DLM_CRC (0x3F133)` + `EVENT_MAP_FWINFO (0x78)` (parche `0053`).
6. **SPI chunk, carrera IRQ y pinctrl 9.6 MHz:** `NVT_FW_CHUNK = 3968 B` (`order-0`, `nents == 1` en FIFO/SE_DMA/GPI), `IRQF_ONESHOT | IRQF_NO_AUTOEN`, y `qup_spi0_a23_active` (`6 mA`, `bias-disable`, `gpio0..3` `qup0`) igualado a Stock `qupv3_se0_spi_active` (parches `0053`–`0054`).
7. **Schema YAML y replay notifier:** añadido `$ref: /schemas/spi/spi-peripheral-props.yaml#` (`binding_novatek,nt36672c-spi=0`) y replay dirigido `nb->notifier_call()` en `nt36672c_panel_touch_register()` (parches `0051`–`0052`).

---

## 3. Resultados de compilación, esquemas y empaquetado

- **CI GitHub Actions (`48714636088`):** `build` (`53m20s`, `ccache` poblado `0.9 GB` para futuras compilaciones rápidas) + `devicetree` (`4m16s`) → **`success`**.
- **W=1 & símbolos:** `0` warnings/errores en OpenTouch y OpenDisplay; `7/7` símbolos verificados en `System.map`; `1 130` módulos AArch64; `50` opciones `=y` / `7` `=m` / `4` ICE deshabilitadas.
- **Schemas DT:** `9/9` `dt_binding_check` `rc=0` (incluyendo `novatek,nt36672c-spi.yaml`); `7/7` `dtbs_check` `rc=0` (`0` diagnósticos en `spi0`/`touchscreen@0`).
- **ABL / `libufdt`:** `fdtoverlay` + `libufdt` A12 + `libufdt` A15 + harness legado Samsung (`repro_harness_dbg` y `repro_harness_ubsan_mem`) → **`PASS` (`slack = +3 870 B`)**.
- **First Touch Initramfs (`E6-DRM-TOUCH-DIAG4`):** `62/62` tests host `PASS`, ELF AArch64 estático `32 130 B`, `9/9` comandos allowlisted verificados (`drm_info`, `drm_pattern`, `drm_penguin`, `bl_set`, `ufs_ro_info`, `ufs_ro_verify`, `touch_info`, `touch_events`, `touch_test`).
- **Firmware privado:** verificado localmente (`139 264 B`, `3f5b36e3aeac67a0a3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`), **cero copias en Git/GitHub**, script determinista `stage_private_fw_initramfs.sh` listo tras autorización expresa.

---

## 4. Entregables generados (9/9)

1. `MISSION_7_39_REPORT.md`
2. `OPENTOUCH_INTEGRATION_REPORT.md`
3. `OPENTOUCH_GENI_SPI_AUDIT.md`
4. `OPENTOUCH_IRQ_VALIDATION_REPORT.md`
5. `OPENTOUCH_DISPLAY_COORDINATION.md`
6. `OPENTOUCH_FIRMWARE_SAFETY_REPORT.md`
7. `OPENTOUCH_FIRST_TOUCH_TEST_PLAN.md`
8. `E8_DUT_FT1_BOOT_READINESS.md`
9. `MISSION_7_39_SHA256SUMS.txt`

---

## 5. Veredictos de Misión 7.39

| Veredicto | Estado |
|---|---|
| **`OPENTOUCH-T5-AUDIT-GO`** | **`GO`** (7 defectos críticos resueltos y verificados offline) |
| **`OPENGPU-G4-NON-ACTIVATION-AUDIT`** | **`GO`** (`2339640b6` auditado; `gpu`/`adreno_smmu`/`gpucc` deshabilitados) |
| **`E8-DUT-FT1-CI-AND-DT-GO`** | **`GO`** (`48714636088` `W=1`, `9/9` bindings, `7/7` DTBs, `+3 870 B` slack) |
| **`OPENTOUCH-PHYSICAL-FIRST-TOUCH`** | **`PENDIENTE DE AUTORIZACIÓN EXPRESA`** (staging privado firmware + prueba física `FT1`–`FT12`) |
