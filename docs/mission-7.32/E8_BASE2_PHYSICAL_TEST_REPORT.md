# Informe de Prueba Física `E8-BASE2` (Fase 1 — Control de Regresiones) — Misión 7.32

**Fecha:** 2026-12-06  
**Candidato:** [`boot-e8-base2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-base2-linux-6.6.img) (`8243ff9fe30bd0ab7a21dedffbe1787134c949682a3ba599fbc659babe034de5`)  
**DTBO:** [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/dtbo-control-e3-g.img) (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)  
**Veredicto global `E8-BASE2`:** **`PASS` (`0` regresiones respecto a `E8-BASE` M7.30)**

---

## 1. Telemetría física verificada

- **Kernel efectivo:** `Linux 6.6.163-00038-ga3d3f55a2373 #1 SMP PREEMPT Sun Dec 6 21:23:33 UTC 2026 aarch64`
- **Enumeración Dual-ACM:** `/dev/ttyACM0` y `/dev/ttyACM1` activos a **`+9.02 s`** tras flasheo (`udc:4e00000.usb state:configured speed:high-speed`).
- **Estabilidad continua:** `uptime = 199.01 s` (>3 minutos continuos), `loadavg = 0.00`, `pstore_files: 0`, `0` Oops, `0` panic, `0` watchdog, `0` fallos SMMU.
- **CPU y RAM:** `CPU_ONLINE=0-7 (count=8)`, `MemTotal: 3 536 152 kB`, `MemFree: 3 503 868 kB`, `MemAvailable: 3 434 608 kB`.
- **TSENS:** `4411000.thermal-sensor` (`rc=0`, `11 271 µs`), `16` zonas activas en **`36.6–38.2 °C`**.
- **Interconnect SM6225:**
  - `4/4` `qnoc_driver_init` = `0`, **`0` colisiones `-EEXIST`**, `drivers=977` (+1 vs `976` en E8).
  - **`6/6` proveedores SM6225 en `rc=0`:** `4480000.interconnect` (`12 468 µs`), `1880000.interconnect:interconnect-clk` (`5 340 µs`), `mmrt` (`2 174 µs`), `mmnrt` (`3 556 µs`), `1880000.interconnect` (`39 863 µs`), `1900000.interconnect` (`3 097 µs`).
  - **`deferred: 0`** (mejorado respecto a `deferred: 2` en `E8-BASE` M7.30).
- **SMMU:** `c600000.iommu` (SMMUv2, stage-1, 50 stream groups, 48 context banks) inicializado en `9 492 µs` sin fallos.

---

## 2. Recuperación verificada (KernelSU en Stock `4.19.157-perf`)

- `/dev/block/by-name/boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**coincide bit-a-bit**)
- `/dev/block/by-name/dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**coincide bit-a-bit**)
- `uname -r`: `4.19.157-perf`, `sys.boot_completed = 1`, `/proc/reset_reason`: `MPON`, `/sys/fs/pstore`: `0` archivos.
