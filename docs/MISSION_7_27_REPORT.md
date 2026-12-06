# MISIÓN 7.27 — E6: Interactive Diagnostic Environment — Informe Maestro

**Fecha:** 2026-12-06 UTC  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Referencia funcional preservada:** E5 Minimal Linux `6.6.163-00026-gd9399bbfbb82` (intacta, `20/20` checksums verificados)  
**Estado de la misión:** **FASES A–F DE PREPARACIÓN Y VALIDACIÓN OFFLINE COMPLETADAS — CANDIDATO E6 LISTO, PENDIENTE DE AUTORIZACIÓN EXPLÍCITA PARA FLASHEO FÍSICO**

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

## 3. Solicitud de autorización explícita antes de flashear E6

Antes de ejecutar cualquier prueba física con E6, se solicita confirmación del propietario respecto a:
1. Verificar el estado físico actual del dispositivo/cable USB-C tras la caída `error -71` registrada a las `05:00:07Z` (`+21m 21s` de E5), por si deseas primero comprobar si reconectar el cable restablece E5 o entrar directamente a Download Mode.
2. Autorización explícita para flashear exclusivamente **`BOOT` = `boot-e6-diag-linux-6.6.img`** (conservando **`DTBO` = `dtbo-control-e3-g.img`**) con el SHA256 publicado en [`MISSION_7_27_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/MISSION_7_27_SHA256SUMS.txt).
