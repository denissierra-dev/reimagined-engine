# Informe de Prueba Física `E8-U3` (Fase 2 — Interconnect SM6225 + OpenUFS) — Misión 7.33

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-u3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-u3-linux-6.6.img) (`e406dfe2a217b47d9a75617f6bd414aa07c7259291e503cdd73ae6d7e37e1b7a`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)

---

## 1. Veredictos escalonados U1–U5

| Etapa | Veredicto | Evidencia física directa |
|---|---|---|
| **U1 — Arranque general** | **PASS** | `Linux 6.6.163-00039-g64cc3374f0ba`, `8/8 CPUs`, `MemTotal 3 536 164 kB`, Dual-ACM `high-speed`/`configured`, `120 s` completos (`uptime 120.32 s`), TSENS `37.4–38.6 °C`, `0` Oops/panic/watchdog. |
| **U2 — Interconnect SM6225** | **PASS** | **`6/6` proveedores `qnoc-sm6225` en `rc=0`**, **`0` `-EEXIST`**, **`0` `-ENXIO`**, **`0` errores `qcom_icc_rpm_smd_send`**, `deferred: 0`, `sync_state()` completado, y `4804000.ufs` votó sus rutas de ancho de banda con éxito. |
| **U3 — PHY y Host UFS** | **PARCIAL (`PASS` PHY + HCI + `probe=0` + UniPro / `FAIL` `NOP OUT -11`)** | `4807000.phy` **PASS** (`rc=0`, `2 587 µs`), `0` Oops, **`scsi host0: ufshcd`**, **`probe of 4804000.ufs returned 0 after 33136 usecs`**, enlace UniPro levantado (`0` errores UIC). Fallo en primer UPIU: `ufshcd_verify_dev_init: NOP OUT failed -11` (`-EAGAIN`) → `ufshcd_async_scan failed: -11`. |
| **U4 — DMA y SCSI** | **NOT VERIFIED** | `0` fallos SMMU; bloqueado por `NOP OUT failed -11` antes de enumerar los 6 LUNs. |
| **U5 — Reconocimiento GPT** | **NOT VERIFIED** | `0` escrituras, `SECURITY=READ_ONLY_ALLOWLIST` intacto, lecturas SHA-256 repetidas `NOT VERIFIED`. |

---

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, batería `87 %`, temperatura `34.0 °C`, `/proc/reset_reason = MPON`, `/sys/fs/pstore = 0` archivos.
