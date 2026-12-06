# MISIÓN 7.27 — E6: Interactive Diagnostic Environment — Informe Maestro

**Fecha:** 2026-12-06 UTC  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Referencia funcional preservada:** E5 Minimal Linux `6.6.163-00026-gd9399bbfbb82` (intacta, `20/20` checksums verificados)  
**Estado de la misión:** **ÉXITO FÍSICO COMPLETO — E6 ACTIVO EN HARDWARE CON DUAL-ACM (`/dev/ttyACM0` TELEMETRÍA DINÁMICA + `/dev/ttyACM1` SHELL INTERACTIVO DE SOLO LECTURA), 100 % DE INTERFACES FASE C/D/E VERIFICADAS EN VIVO**

---

## 1. Resumen ejecutivo por fases

### Fase A — Preservación y estabilidad prolongada de E5
- Todos los artefactos de E5 (`mission-7.26/`, `e5-linux-6.6-test-2026-12-05/`), E4 (`mission-7.25/`) y respaldos `4.19.157` (`backup-live-2026-12-04/`) permanecen **intactos**. No se ha reiniciado ni restaurado 4.19.
- **Resultado de monitorización extendida ([`E5_EXTENDED_STABILITY_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/E5_EXTENDED_STABILITY_REPORT.md)):**
  - **`00m 00s` – `19m 26s` (`04:38:46Z` – `04:58:12Z`):** Estabilidad perfecta en `Bus 003 Device 075` (`1d6b:0104`, `bcd=6.06`, `480 Mbps`), `0` desconexiones, `104` tramas ACM consecutivas cada `5.0 s` (`max_gap_s=5.49 s`) en el monitor extendido (sin confundir el `UPTIME=0.77 5.29` cacheado de E5 con uptime real).
  - **`19m 26s` – `20m 28s` (`04:58:12Z` – `04:59:14Z`):** `4` desconexiones con re-enumeración en `<1 s` (`dev 75→81→82→83→84`), lo cual descarta reinicios completos del SoC (`~11 s`).
  - **`21m 21s` (`05:00:07Z` – `05:00:09Z`):** Desconexión definitiva con 4 intentos `full-speed` fallidos (`device descriptor read/64, error -71`, `Device not responding to setup address`, `unable to enumerate USB device`). No se alcanzó la marca de 30 minutos continuos. El monitor `e5_extended_monitor_v2.py` sigue activo y se documentaron las 3 hipótesis abiertas (cable/puerto USB-C, energía/PHY/LPM/térmica sin cargador, o bloqueo tardío de EP0/CPU).

### Fase B — Candidato independiente E6 (solo cambia el initramfs)
- Se preservan **idénticos byte-a-byte** (`cmp` PASS) el `Image.gz` (`f70b1aa6...`), el DTB E5 Minimal (`c8339af9...`), el DTBO E3-G (`2758b258...`) y todos los parámetros `cmdline`/cabecera de E5.
- Se diseñó e implementó [`khaje-diag-e6`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/init_main.c) (C freestanding ARM64 estático de código abierto, `-nostdlib -static`, `14 597 B` comprimido) frente a BusyBox estático (`~650–950 KiB`, sin sysroot libc en el host y con mayor superficie de escritura).
- **USB ACM de doble canal con respaldo automático:**
  - Primario `DUAL_ACM`: `acm.usb0` → `/dev/ttyGS0` (`/dev/ttyACM0`, telemetría dinámica cada `5 s`) + `acm.usb1` → `/dev/ttyGS1` (`/dev/ttyACM1`, intérprete interactivo restringido `khaje66-e6> `).
  - Respaldo automático `SINGLE_ACM_FALLBACK`: si el enlace dual falla, vuelve de forma automática al perfil de 1 ACM validado físicamente en E5, multiplexando consola y telemetría en `/dev/ttyGS0`.

### Fase C — Auditoría real de interfaces en `Image` E5 (sin recompilar kernel)
- Extraído `e5-image-exact.config` (`10 669` líneas vía `extract-ikconfig`) y auditado `System.map`: **16/16 interfaces principales están compiladas built-in en `Image` E5**, incluyendo `debugfs` (`devices_deferred`, `clk_summary`, `regulator_summary`) que ahora queda accesible al montar `/sys/kernel/debug` en E6.
- `/sys/class/thermal/thermal_zone*` tiene soporte de kernel (`CONFIG_THERMAL=y`, `CONFIG_QCOM_TSENS=y`), pero `tsens0` y `pm6125_adc_tm` están deshabilitados en el DTB E5; E6 detecta dinámicamente cualquier zona válida y reporta `none (0 zones)` en ausencia.

### Fase D — Telemetría estática vs dinámica separada
- Bloque estático (`KHAJE_E6_STATIC_INFO`): recolectado una sola vez al arrancar PID 1 (`UNAME`, `DT_MODEL`, `DT_COMPATIBLE`, `CMDLINE`, `BOOT_UPTIME_INITIAL`, montajes, nodos, modo USB).
- Bloque dinámico (`KHAJE_E6_TELEMETRY seq=<N>`): releído **en vivo** cada `5 s` (`UPTIME_LIVE`, `LOADAVG`, `CPU_ONLINE`, `MEM_LIVE`, `USB_STATE`, `THERMAL`, `KMSG_STATS`, `PLATFORM_STATE` con conteo vivo de `devices`, `drivers`, `deferred` y `pstore_files`).

### Fase E — Seguridad estricta de solo lectura
- Verificada tanto en código ([`security.c`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/security.c)) como en auditoría binaria ARM64 (`46/46` syscalls `svc #0`, `0` `socket`, `0` `reboot`, `0` `init_module`, `0` `execve`, `0` `mmap`) y en **49/49 pruebas unitarias y negativas en host** (`cat /dev/mem`, traversal `..`, `/sys/kernel/config`, `mount`, `reboot`, `devmem`, redirección `>`, encadenamiento `;` bloqueados con `DENIED:`).
- Nunca monta `DATA`, `SYSTEM`, `VENDOR` ni `UFS`; nunca escribe registros MMIO, voltajes ni frecuencias; sin red; limitado al USB físico de desarrollo.

### Fase F — Validación offline completa
- ELF ARM64 estático `ET_EXEC`, `0` dependencias dinámicas, pila no ejecutable (`GNU_STACK RW`), CPIO `root:root (0:0)` con `/init` `0755`, **100 % reproducible bit-a-bit** (`init` `7cb6fb7f...`, `cpio.gz` `00c207b9...`).
- **Límites físicos de ramdisk verificados explícitamente:** `14 597 B` (`14.25 KiB`, **55.5× menor que Stock 4.19 `810 683 B`**), `Ramdisk` `0x455FB000..0x455FFFFF`, brecha de `40.79 MiB` sobre `Image+BSS` (`0x42B30000`) y `1.00 MiB` bajo `hyp_mem@0x45700000` (`0` solapamientos).
- **4 motores ABL/`libufdt` (`780c3b0f`, Android 12, Android 15, `fdtoverlay`):** **PASS**, margen **`+3 870 B`**, `0` líneas de diff DTS.

---

## 2. Entregables generados

1. [`MISSION_7_27_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/MISSION_7_27_REPORT.md) (este informe)
2. [`E5_EXTENDED_STABILITY_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/E5_EXTENDED_STABILITY_REPORT.md)
3. [`E6_DIAGNOSTIC_ENVIRONMENT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/E6_DIAGNOSTIC_ENVIRONMENT.md)
4. [`E6_PREFLIGHT_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/E6_PREFLIGHT_REPORT.md)
5. Código fuente reproducible del initramfs E6: [`e6-initramfs/src/`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/Makefile) (`sys_compat.h`, `security.h`, `security.c`, `diag_core.h`, `diag_core.c`, `init_main.c`, `test_host.c`, `Makefile`)
6. Candidato BOOT E6: [`boot-e6-diag-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/boot-e6-diag-linux-6.6.img) (`14 725 120 B`, SHA256 `b3fc0deb1ba151d17b80beef98a394fc434821bc785e66bc5528869b4f3bb9fe`) + DTBO E3-G sin cambios (`4 096 B`, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)
7. Manifiesto SHA256 verificado: [`MISSION_7_27_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/MISSION_7_27_SHA256SUMS.txt)
8. Commits reproducibles en `ci-repo` (código fuente del initramfs + informes + manifiestos).

---

## 3. Prueba física autorizada de E6 — Verificación en vivo (2026-12-06 UTC)

Tras la confirmación del propietario (dispositivo intacto en logo Samsung sin haber sido tocado — descartando manipulación de cable o batería agotada en la caída USB de E5 a `+21m 21s`) y la autorización explícita en Download Mode (`Bus 003 Device 093`, `04e8:685d`), se flashearon exclusivamente **`BOOT` = `boot-e6-diag-linux-6.6.img`** (`b3fc0deb...`) y **`DTBO` = `dtbo-control-e3-g.img`** (`2758b258...`):

- `05:07:40Z` → `05:07:45Z`: `heimdall flash` completado (`rc=0`, [`heimdall-flash-e6.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/heimdall-flash-e6.log)).
- **`05:07:53Z` (+8 s desde fin de flasheo):** **Enumeración Dual-ACM High Speed (`480 Mbps`) a la primera** ([`host-kernel-journal-e6.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/host-kernel-journal-e6.log)):
  - `Bus 003 Device 094: ID 1d6b:0104`, `bcdDevice = 6.06`, `KhajeCore6.6`, `SM-A235M E6 Interactive Diag`, `KHAJE66E6DIAG`
  - `cdc_acm 3-3:1.0` → **`/dev/ttyACM0`** (canal de telemetría dinámica)
  - `cdc_acm 3-3:1.2` → **`/dev/ttyACM1`** (intérprete interactivo restringido `khaje66-e6> `)

### Resultados verificados en vivo sobre SM-A235M ([`live-captures/`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/02-static.txt))
1. **Telemetría dinámica real en `/dev/ttyACM0` ([`ttyACM0-live-telemetry.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/ttyACM0-live-telemetry.log)):**
   - Bloques estático (`KHAJE_E6_STATIC_INFO`) y dinámico (`KHAJE_E6_TELEMETRY seq=13..25`) estrictamente separados.
   - `UPTIME_LIVE` real avanzando cada `~5.18 s`: `31.68` → `36.82` → `42.00` → `47.18` → `52.36` → `57.50` → `62.68` → `67.86` → `73.04` → `78.20` → `83.38` → `88.56 s`.
   - `CPU_ONLINE=0-7 (count=8)`, `MEM_LIVE=MemTotal: 3536748 kB | MemFree: 3506504 kB | MemAvailable: 3437208 kB`, `USB_STATE=udc:4e00000.usb state:configured speed:high-speed`, `THERMAL=none (0 zones)`, `PLATFORM_STATE=devices:29 drivers:975 deferred:0 pstore_files:0`.
2. **Consultas interactivas Fase C en `/dev/ttyACM1` (26/26 comandos ejecutados limpiamente):**
   - `dmesg` completo capturado por primera vez en SM-A235M (**`137 995 B`**, **`1 926` líneas**, [`24-dmesg-full.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/24-dmesg-full.txt)) con **`0` errores reales de probe de drivers** (las 9 líneas marcadas en [`23-dmesg-errors.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/23-dmesg-errors.txt) son 6 initcalls con `"panic"` en el nombre retornando `0`, 2 avisos de `clk_ignore_unused`/`pd_ignore_unused` y `unable to open an initial console` por `console=null` de ABL).
   - `debugfs` montado con `rc=0`: **`devices_deferred` = vacío (`0` diferidos)**, [`18-clk-summary.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/18-clk-summary.txt) (`32 597 B`, `193` líneas) y [`19-regulator-summary.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/19-regulator-summary.txt) confirmando en vivo `l4=880 mV`, `l12=1704 mV`, `l15=3056 mV` alimentando `1613000.phy`.
   - [`10-iomem.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/10-iomem.txt) confirma la ubicación real en DRAM (`Kernel code 40100000..41d8ffff`, `DTB 454fa000..4550cfff`, `Ramdisk E6 456fb000..456fefff`, `hyp_mem 45700000..45cfffff`, `0` solapamientos).
   - [`11-interrupts.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/11-interrupts.txt) confirma `arm-smmu global fault = 0`, `arm-smmu-context-fault = 0`, `Err: 0`, `glink-rpm` (`45`), `dwc3` (`1334`), `arch_timer` y `arch_mem_timer` activos en los 8 núcleos.
   - [`15-platform-devices.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/15-platform-devices.txt): 29 dispositivos de plataforma enlazados limpiamente (`sm6115-tlmm`, `gcc-sm6225`, `arm-smmu`, `qcom_scm`, `qcom-smem`, `qcom_glink_rpm`, `qcom-clk-smd-rpm`, `qcom-rpmpd`, `qcom_rpm_smd_regulator`, `qcom-snps-hs-femto-v2-phy`, `dwc3-qcom`, `dwc3`, `ramoops`, `psci-cpuidle`).
3. **Verificación en vivo de seguridad Fase E ([`25-security-live-verification.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/25-security-live-verification.txt)):**
   - `cat /dev/mem`, `cat /proc/../dev/mem`, `cat /sys/kernel/config`, `mount /dev/sda /mnt`, `reboot`, y `cat /proc/uptime > /sys/power/state` fueron **todos rechazados en vivo con `DENIED:`**.
   - [`07-mounts.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/07-mounts.txt) confirma únicamente pseudo-FS (`rootfs`, `devtmpfs`, `proc`, `sysfs`, `debugfs`, `configfs`, `pstore`); **cero particiones UFS/DATA/SYSTEM/VENDOR montadas**.

El entorno interactivo **E6 Linux 6.6 permanece activo y disponible en el dispositivo** para las siguientes fases de investigación de hardware SM6225.
