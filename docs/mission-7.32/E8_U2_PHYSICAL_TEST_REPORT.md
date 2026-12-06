# Informe de Prueba Física `E8-U2` (Fase 2 — Interconnect SM6225 + OpenUFS) — Misión 7.32

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-u2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-u2-linux-6.6.img) (`f26a4684cdd3ec086086211d4dc532eaa030b3965aa4d29baedf7faece76c3d2`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)

---

## 1. Veredictos escalonados U1–U5

| Etapa | Veredicto | Evidencia física directa |
|---|---|---|
| **U1 — Arranque general** | **PASS** | `Linux 6.6.163-00038-ga3d3f55a2373`, `8/8 CPUs`, `MemTotal 3 536 156 kB`, Dual-ACM `high-speed`/`configured`, `uptime 160.71 s` (`120 s` completos de snapshots `+30/+60/+90/+120 s`), TSENS `38.6–39.7 °C`, `0` Oops, `0` panic, `0` watchdog. |
| **U2 — Interconnect SM6225** | **PARCIAL (`PASS` binding / `FAIL` voting UFS)** | `qnoc-sm6225` coexistiendo con `qnoc-sm6115` (`0` `-EEXIST`, `drivers=977`, `deferred=0`), **`6/6` proveedores SM6225 en `rc=0`**. Voting RPM-SMD rechazado con `-ENXIO (-6)` exclusivamente en `mas 167` (`xm_ufs_mem`) y `slv 262` (`qhs_ufs_mem_cfg`), ambos marcados `qcom,ap-owned;` en `running.dts`. |
| **U3 — Controlador y PHY UFS** | **PARCIAL (`PASS` PHY + fix Oops / `FAIL` init HCI)** | `4807000.phy` **PASS** (`rc=0`, `2 745 µs`). **Oops en `ufs_qcom_setup_clocks()` eliminado (`0` Oops).** `4804000.ufs` abortó limpiamente en `ufshcd_variant_hba_init` con `-ENXIO (-6)` (`failed to set bandwidth request: -6`). |
| **U4 — DMA y SCSI** | **NOT VERIFIED** | `c600000.iommu` SMMUv2 OK (`0` fallos DMA/SMMU). Sin enumeración SCSI/LUNs debido al aborto temprano en U3. |
| **U5 — Validación de lectura / GPT** | **NOT VERIFIED** | `0` escrituras, `SECURITY=READ_ONLY_ALLOWLIST` intacto, lecturas SHA-256 repetidas registradas como `NOT VERIFIED`. |

---

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide bit-a-bit**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide bit-a-bit**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, batería `86 %`, temperatura `34.4 °C`, `/proc/reset_reason`: `MPON`, `/sys/fs/pstore`: `0` archivos.
