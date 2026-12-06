# MISIÓN 7.30 — Validación Física de Khaje Core `E8-BASE` — Informe Maestro

**Fecha de ejecución física:** 2026-12-06 UTC (`20:52:56Z` – `21:00:53Z`)  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje, serial `R58T43LK9LJ`)  
**Candidatos flasheados (autorización expresa):**
- `BOOT`: [`boot-e8-base-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-base-linux-6.6.img) — SHA256 `c93080212e03dfed962ad017600fb26863dbfafc6b9d1c71b5335b6425f9add3` (`14 966 784 B`)
- `DTBO`: [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/dtbo-control-e3-g.img) — SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` (`4 096 B`)

**Resultado global de Misión 7.30:** **`PASS` FÍSICO COMPLETO (120 s continuos sin desconexiones ni regresiones frente a `E7-TI`; Stock `4.19.157-perf` restaurado y verificado)**  
**Veredicto independiente para Misión 7.31 (`E8-U`):** **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA Y MODO ESTRICTAMENTE SOLO LECTURA)**

---

## 1. Tabla de criterios de aceptación (Sección 5)

| Criterio | Veredicto | Evidencia directa |
|---|---|---|
| **1. ABL y aplicación del DTBO `E3-G`** | **`PASS`** | Flasheo único `20:53:37Z` → `20:53:42Z` (`5 s`, `rc=0`); ABL aceptó `BOOT` + `DTBO` sin errores y entregó control al kernel en `+22 s` (`20:54:04Z`). |
| **2. Entrada efectiva a Linux `6.6.163`** | **`PASS`** | Evidencia directa vía `/dev/ttyACM1` `static`: `UNAME=Linux 6.6.163-00036-g6583ebc0fce8 #1 SMP PREEMPT Sun Dec 6 20:36:03 UTC 2026 aarch64` (coincidencia exacta con CI run `47694863284`). |
| **3. Inicialización de memoria y CPU** | **`PASS`** | `8/8` CPUs online (`CPU_ONLINE=0-7`), `arch_timer` activo en los 8 núcleos, `MemTotal = 3 536 160 kB`, `MemFree = 3 504 872 kB`, `MemAvailable = 3 435 632 → 3 435 640 kB` constante durante 120 s. |
| **4. Ejecución del initramfs y PID 1** | **`PASS`** | `KHAJE_CORE_E6_BOOT=OK`, `BOOT_UPTIME_INITIAL=1.07 7.53`, `ELF_RW_CHECK: data=1 bss_zero=1`, `MOUNTS: devtmpfs=0 proc=0 sysfs=0 debugfs=0 configfs=0 pstore=0`, `UPTIME_LIVE = 73.44 s → 194.67 s`. |
| **5. Diagnóstico USB Dual-ACM** | **`PASS`** | `Bus 003 Device 071` (`1d6b:0104`, `bcd=6.06`, `480 Mbps`), `udc=4e00000.usb (configured)`, `0` desconexiones, `0` errores `EPROTO`, `8 099` IRQs `dwc3`, `23 242 B` en `/dev/ttyACM0`, `5/5` snapshots en `/dev/ttyACM1`. |
| **6. Ausencia de kernel panic, watchdog o reinicios inesperados** | **`PASS`** | `0` líneas diff en `dmesg` entre `t=0 s` y `t=120 s` (`1 926` líneas, `0` errores reales); post-recuperación `/proc/reset_history` confirma `Upload Cause = 0xbf36869e / User press reset keys for 7 sec` (`RWC=151`), `pstore` vacío. |
| **7. Estabilidad del Interconnect SM6225 Stage I2** | **`NOT VERIFIED` (binding HW) / `PASS` (registro built-in sin conflictos)** | Evidencia directa en [`E8_BASE_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_KERNEL_BOOT.log): `qnoc_driver_init` ×4 (incluyendo `qnoc-sm6225` built-in) retornó `0` sin colisiones y `6/6` proveedores enlazaron (`glink-rpm = 215` IRQs, `0` fallos NoC/SMMU). Conforme al diseño de aislamiento de `E8-BASE`, los nodos DT permanecen en `qcom,sm6115-*` (el enlace físico de `qcom,sm6225-*` Stage I2 se valida en `E8-U` en Misión 7.31). |
| **8. Ausencia de regresiones críticas respecto a `E7-TI`** | **`PASS`** | Comparativa directa 1:1 en [`E8_BASE_REGRESSION_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_REGRESSION_REPORT.md): `0` regresiones en CPUs, RAM, TSENS (`16/16`, `33.6–35.1 °C`), RPM (`215` IRQs), SMMU (`0+0` faults), `deferred=0`, reguladores (`L4/L12/L15`) y `dmesg`. |

---

## 2. Recuperación verificada a Stock `4.19.157-perf` (Sección 6)

- **Restauración Heimdall:** `21:00:03Z` → `21:00:12Z` (`9 s`, `rc=0`, exclusivamente `BOOT` + `DTBO`).
- **Arranque Android:** `21:00:53Z` (`+41 s`), `sys.boot_completed=1`, `Linux localhost 4.19.157-perf #1 SMP PREEMPT Thu Nov 26 22:33:49 UTC 2026 aarch64 Toybox`.
- **Hashes verificados en particiones restauradas (`/dev/block/by-name/{boot,dtbo}`):**
  - `boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**MATCH 100 %**)
  - `dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**MATCH 100 %**)
- **Evidencia post-recuperación archivada:** `recovery/reset_klog.txt` (`2.0 MiB`), `recovery/last_kmsg.txt` (`2.0 MiB`), `recovery/reset_history.txt` (`19 KiB`), `recovery/reset_summary.txt` (`25 KiB`), `recovery/pstore-dump.txt` (vacío).

---

## 3. Entregables de Misión 7.30

1. [`MISSION_7_30_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/MISSION_7_30_REPORT.md)
2. [`E8_BASE_PHYSICAL_TEST_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_PHYSICAL_TEST_REPORT.md)
3. [`E8_BASE_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_KERNEL_BOOT.log)
4. [`E8_BASE_USB_EVENTS.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_USB_EVENTS.log)
5. [`E8_BASE_REGRESSION_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_REGRESSION_REPORT.md)
6. [`E8_U_READINESS_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_U_READINESS_REPORT.md)
7. [`MISSION_7_30_SHA256SUMS.txt`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/MISSION_7_30_SHA256SUMS.txt)
