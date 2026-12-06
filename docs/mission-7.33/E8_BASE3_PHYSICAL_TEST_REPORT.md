# Informe de Prueba Física `E8-BASE3` (Fase 1 — Control de Regresiones) — Misión 7.33

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-base3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-base3-linux-6.6.img) (`036c759e3a12d00d9b1d9bccdc5a02987af7fb7aeffcc48f39dee940e6586055`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)  
**Veredicto global `E8-BASE3`:** **`PASS` (`0` regresiones respecto a `E8-BASE2`)**

---

## 1. Telemetría física verificada

- **Kernel efectivo:** `Linux 6.6.163-00039-g64cc3374f0ba #1 SMP PREEMPT Sun Dec 6 22:07:30 UTC 2026 aarch64`
- **Estabilidad Dual-ACM:** `120 s` completos de snapshots (`+30/+60/+90/+120 s`), `uptime = 172.57 s`, `udc:4e00000.usb state:configured speed:high-speed`, `pstore_files: 0`, `0` Oops, `0` panic, `0` watchdog, `0` fallos SMMU.
- **CPU / RAM / TSENS:** `CPU_ONLINE=0-7 (count=8)`, `MemTotal: 3 536 160 kB`, `MemFree: 3 504 616 kB`, TSENS `37.0–38.6 °C`.
- **Interconnect SM6225:** `4/4` `qnoc_driver_init` = `0`, `0` `-EEXIST`, `0` `-ENXIO`, **`6/6` proveedores SM6225 en `rc=0`**, `drivers=977`, **`deferred: 0`**.

---

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, `/proc/reset_reason = MPON`, `/sys/fs/pstore = 0` archivos.
