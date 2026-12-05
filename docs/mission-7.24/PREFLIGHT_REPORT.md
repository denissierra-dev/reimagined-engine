# Misión 7.24 — Informe de Preflight (Fase A — Candidato E3-G)

**Fecha UTC:** `2026-12-05T23:33:12Z`  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, serial `R58T43LK9LJ`)  
**Estado de flasheo:** **NO AUTORIZADO TODAVÍA (detenido al cierre de Fase A)**

## Resultados de las 8 comprobaciones obligatorias

| # | Comprobación | Resultado | Evidencia verificada |
| :---: | :--- | :---: | :--- |
| 1 | Commit `81a7202` y 30 checksums de Misión 7.23 | **PASS** | `81a7202f16aee4109fcf0be8ab31217508dff09b` en `ci-repo`; `sha256sum -c MISSION_7_23_SHA256SUMS.txt` → **30/30 OK** |
| 2 | Dispositivo operativo en Linux 4.19.157 | **PASS** | ADB online (`R58T43LK9LJ`), `SM-A235M`, `sys.boot_completed = 1`, `4.19.157-perf`, `reset_reason = MPON`, `RWC = 138`; `/dev/block/by-name/{boot,dtbo}` coinciden byte a byte con respaldos originales |
| 3 | Respaldos originales BOOT/DTBO y procedimiento Heimdall | **PASS** | `backup-live-2026-12-04/SHA256SUMS` **4/4 OK** (`boot.img` `fdf58351...`, `dtbo.img` `9d490f7e...`, `recovery.img`, `vbmeta.img`); `heimdall v2.2.2` operativo; particiones PIT verificadas (`BOOT`, `DTBO`) |
| 4 | `boot-control-e3-419.img` idéntico a E3-F | **PASS** | `19,378,176` B, SHA256 `f5e6cfef2cbfe575590adf9733cdb2fc4c881b6e9f266e4c46163209af857269` (idéntico al manifest de Misión 7.22) |
| 5 | `dtbo-control-e3-g.img` = `4096` B y SHA256 exacto | **PASS** | `4096` B, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |
| 6 | Padding incluido dentro de `fdt_totalsize` del overlay seleccionado | **PASS** | `Entry[1]`: `fdt_magic = 0xd00dfeed`, `used = 364` B (`off_strings=296 + size_strings=68`), `fdt_totalsize = 3896` B, **`internal_fdt_pad = 3532` B** (`trailing_all_zero = True`) |
| 7 | Entrada seleccionada por ABL aporta `3896` B previstos | **PASS** | `Entry[0]` (`dt_offset=96`, `dt_size=101`) solo contiene `dtbo-version=<1>` (no coincide con `msm-id`/`board-id`). `Entry[1]` (`dt_offset=200`, `dt_size=3896 == fdt_totalsize`) coincide con `qcom,msm-id=<0x206 0x10000>` y `qcom,board-id=<0x10022 0x09>`, con `/__fixups__ {}` y `fragment@0` vacío |
| 8 | Re-validación offline final con harness de Misión 7.23 | **PASS** | `repro_harness_ubsan_mem` (`EXIT=0`) y `repro_harness_o0` (`EXIT=0`): `ABL out_fdt_size = 516,516 + 3,896 = 520,412`, `used = 517,109`, **`slack = +3,303` B**, salida idéntica byte a byte a `out-e3g-780c3b0f.dtb` (`03929f62...`) |

## Comandos preparados para Fase B (pendiente autorización explícita)

- **Flasheo único autorizado (en Modo Download):**
  ```bash
  heimdall flash \
    --BOOT /home/denissierra/KhajeCore-A23/first-boot/mission-7.18/cross-controls/candidate-e3/boot-control-e3-419.img \
    --DTBO /home/denissierra/KhajeCore-A23/first-boot/mission-7.23/e3-g-candidate/dtbo-control-e3-g.img
  ```
- **Recuperación inmediata (exclusivamente BOOT y DTBO originales):**
  ```bash
  heimdall flash \
    --BOOT /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img \
    --DTBO /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img
  ```
- **Monitorización preparada:** captura de eventos USB (`udevadm monitor` / `lsusb` con marcas de tiempo UTC), cronología exacta, espera activa de `adb wait-for-device` / `sys.boot_completed` con límite acotado para evitar ciclos de watchdog prolongados, y extracción inmediata de `/proc/reset_reason`, `/proc/reset_rwc`, `/proc/reset_history`, `/proc/reset_summary`, `/proc/last_kmsg`, `/proc/reset_klog`, `/sys/fs/pstore` y `dmesg` / `/sys/firmware/fdt` si arranca.
