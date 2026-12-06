# Informe de Prueba Física `E8-U4` (Fase 2 — DMA/SMMU + OpenUFS) — Misión 7.34

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-u4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-u4-linux-6.6.img) (`c9a80288b4b904dca4e423862a03cc891e63c36b647385b282ab805daaef705a`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)

---

## 1. Veredictos escalonados U1–U5

| Etapa | Veredicto | Evidencia física directa (`SM-A235M`) |
|---|---|---|
| **U1 — Arranque general** | **PASS** | `Linux 6.6.163-00040-g63ab7e50eab6`, `8/8 CPUs`, `MemTotal 3 536 156 kB`, Dual-ACM `high-speed`/`configured`, `120 s` completos (`uptime 144.30 s`), TSENS `36.3–37.8 °C`, `0` Oops/panic/watchdog. |
| **U2 — Interconnect** | **PASS** | `6/6` proveedores `qnoc-sm6225` en `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `deferred: 0`, voting RPM-SMD exitoso. |
| **U3 — Inicialización UFS + SMMU** | **PASS** | `4807000.phy` `rc=0` (`2 820 µs`); **`ufshcd-qcom 4804000.ufs: Adding to iommu group 1`** (SID `0x100`, `0` fallos SMMU); `scsi host0: ufshcd` (`probe=0`, `30 054 µs`); **`NOP OUT` / `NOP IN` exitoso (`0` `-EAGAIN`)**; dispositivo `SAMSUNG KM5P9001DM-B424 rev 0002` inicializado. *(1 evento UIC no fatal a `t=3.80 s` recuperado en `184 ms` a `HBA state operational`, `0` errores posteriores.)* |
| **U4 — Enumeración del almacenamiento** | **PASS** | **`6/6` LUNs (`sda–sdf`) + `3` Well-Known LUNs (`49488/49476/49456`)**, capacidades y tamaño de sector `4096 B` **100 % exactos** respecto a Samsung `4.19.157`. |
| **U5 — Reconocimiento GPT** | **PASS** | **`78` particiones GPT reconocidas automáticamente** (`sda1..34`, `sdb1..2`, `sdc1..2`, `sdd1..2`, `sde1..36`, `sdf1..2`), `0` escrituras, `READ_ONLY_ALLOWLIST` intacto; lecturas SHA-256 repetidas registradas como `NOT VERIFIED`. |

---

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, batería `86 %`, temperatura `34.2 °C`, `/proc/reset_reason = MPON`, `/sys/fs/pstore = 0` archivos.
