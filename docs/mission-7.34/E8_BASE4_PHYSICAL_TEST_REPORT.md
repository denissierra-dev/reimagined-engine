# Informe de Prueba Física `E8-BASE4` (Fase 1 — Control de Regresiones) — Misión 7.34

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-base4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-base4-linux-6.6.img) (`570298aad7b36c8b7f5f3c265be6aa186f3340ae73bb3a721cd485ab93a82b6b`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)  
**Veredicto global `E8-BASE4`:** **`PASS` (`0` regresiones respecto a `E8-BASE3`)**

---

## 1. Telemetría física verificada

- **Kernel efectivo:** `Linux 6.6.163-00040-g63ab7e50eab6 #1 SMP PREEMPT Sun Dec 6 22:47:08 UTC 2026 aarch64`
- **Estabilidad Dual-ACM:** `120 s` completos (`uptime 130.20 s`), `udc:4e00000.usb state:configured speed:high-speed`, `0` desconexiones, `pstore_files: 0`, `0` Oops/panic/watchdog/SMMU.
- **CPU / RAM / TSENS:** `CPU_ONLINE=0-7 (count=8)`, `MemTotal: 3 536 160 kB`, `16` zonas TSENS en `38.2–39.7 °C`.
- **Interconnect SM6225:** `6/6` proveedores en `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `drivers=977`, `deferred: 0`.

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, `/proc/reset_reason = MPON`, `/sys/fs/pstore = 0` archivos.
