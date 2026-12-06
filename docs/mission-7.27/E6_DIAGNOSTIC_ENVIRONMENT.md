# Entorno Diagnóstico Interactivo E6 (`khaje-diag-e6`) — Diseño, Interfaces y Seguridad

**Misión:** 7.27 — E6: Interactive Diagnostic Environment  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Kernel preservado (sin recompilar):** `Linux 6.6.163-00026-gd9399bbfbb82 aarch64` (idéntico byte-a-byte a E5)  
**DTB y DTBO preservados (sin cambios):** `sm6225-samsung-a235m-e5-minimal-symbols.dtb` + `dtbo-control-e3-g.img`

---

## 1. Selección técnica: BusyBox estático vs intérprete diagnóstico ARM64 freestanding de código abierto (Fase B)

Se evaluaron dos enfoques reproducibles de código abierto para el initramfs interactivo ARM64:

| Criterio | Opción A: BusyBox estático ARM64 (`ash` + applets) | Opción B (Seleccionada): [`khaje-diag-e6`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/init_main.c) (C freestanding ARM64 estático, `-nostdlib`) |
|---|---|---|
| **Dependencias de compilación** | Requiere sysroot `musl`/`glibc` ARM64 externo (el compilador cruzado del host `aarch64-linux-gnu-gcc 16.2.1` tiene `sys-root/` vacío) | **Cero dependencias externas** — compila nativamente con el mismo `aarch64-linux-gnu-gcc 16.2.1` ya probado físicamente en E5 |
| **Tamaño comprimido del ramdisk** | `~650 – 950 KiB` (comparable o superior al ramdisk stock de `791.7 KiB`) | **`14 597 B` (`14.25 KiB`)** — **55.5× más pequeño que Stock 4.19** y solo `+11.0 KiB` sobre E5 (`3.48 KiB`) |
| **Seguridad de solo lectura (Fase E)** | `ash` permite redirecciones (`>`), escrituras en `/sys`, montajes o rutas arbitrarias salvo hardening complejo | **Solo lectura por construcción:** intérprete con lista blanca explícita de comandos y rutas, `0` syscalls de red/montaje de bloques/reboot, `O_RDONLY` en todas las lecturas diagnósticas |
| **Auditoría binaria y pruebas offline** | Decenas de miles de líneas + `libc` estática | **~900 líneas de C auditables**, **46/46 `svc #0` auditados** en desensamblado ARM64 y **49/49 pruebas unitarias y de seguridad en host** |

**Decisión:** Se implementa **`khaje-diag-e6` v1.0**, solución equivalente de código abierto en C freestanding ARM64, con máxima seguridad, mínima huella en RAM/ABL y reproducibilidad bit-a-bit verificada.

---

## 2. Arquitectura USB ACM de doble canal con respaldo automático a E5

El controlador `snps,dwc3` (`4e00000.usb`) junto con `u_serial` (`MAX_U_SERIAL_PORTS = 8`, [`u_serial.h:15`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/usb/gadget/function/u_serial.h#L15)) y `CONFIG_USB_CONFIGFS_ACM=y` permiten instanciar múltiples funciones `acm.usbN` sobre un mismo gadget ConfigFS (`1d6b:0104`, `KhajeCore6.6`, `SM-A235M E6 Interactive Diag`, `KHAJE66E6DIAG`):

1. **Modo primario — `DUAL_ACM` (IAD `bDeviceClass=0xef/0x02/0x01`):**
   - `functions/acm.usb0` → `/dev/ttyGS0` (host **`/dev/ttyACM0`**): canal dedicado de **telemetría dinámica periódica** (cada `5 s`) + bloque estático inicial (repetido cada `60 s` o al recibir salto de línea para oyentes tardíos), sin interferencia con la consola.
   - `functions/acm.usb1` → `/dev/ttyGS1` (host **`/dev/ttyACM1`**): canal dedicado para el **intérprete interactivo restringido de solo lectura** (`khaje66-e6> `), libre de ruido de telemetría.
2. **Respaldo automático sin regresión — `SINGLE_ACM_FALLBACK`:**
   - Si el enlace `UDC` con `acm.usb0 + acm.usb1` devolviera error (`rc < 0`), [`setup_usb_acm_gadget`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/init_main.c#L140-L197) desmonta `acm.usb1`, restaura exactamente los descriptores de clase `0x00` validados en E5 y enlaza `acm.usb0` únicamente, multiplexando en `/dev/ttyGS0` tanto la telemetría (con pausa automática de `30 s` al teclear y comando `telemetry on|off`) como la consola interactiva.
3. **Protección contra bloqueos de PID 1:**
   - Ambos TTY se abren con `O_RDWR | O_NOCTTY | O_NONBLOCK`, gestionados por `ppoll()` con escrituras acotadas por timeout (`50 ms` en telemetría para que un puerto sin lector nunca detenga al shell; `2000 ms` en shell para transmitir `dmesg`/`clk_summary` sin truncamientos).
   - Señales `SIGHUP`, `SIGINT`, `SIGPIPE`, `SIGTERM` ignoradas y `_start` protegido con bucle `wfe` infinito: **PID 1 nunca sale ni provoca kernel panic.**

---

## 3. Verificación previa de disponibilidad real de interfaces en `Image` E5 (Fase C)

Extraído el `.config` exacto embebido en `Image` E5 mediante `scripts/extract-ikconfig` ([`e5-image-exact.config`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/audit/e5-image-exact.config), `10 669` líneas) y contrastado con `System.map` y el DTB E5 (`merged-780c3b0f.dts`), **sin recompilar el kernel**:

| Interfaz Fase C / D | Estado en `Image` E5 | Evidencia exacta (`IKCONFIG` / `System.map` / DTB) | Comando E6 |
|---|---|---|---|
| `uname -a` | **DISPONIBLE** | Syscall `__NR_uname` (`160`) | `uname [-a]` |
| `dmesg` | **DISPONIBLE** | `CONFIG_PRINTK=y`, `CONFIG_PRINTK_TIME=y`, `__arm64_sys_syslog` (`116`, `SYSLOG_ACTION_READ_ALL=3`) | `dmesg [tail N\|head N\|grep X\|errors]` |
| `/proc/uptime` & `/proc/loadavg` | **DISPONIBLE** | `CONFIG_PROC_FS=y`, `proc_uptime_init`, `proc_loadavg_init` | `uptime` |
| `/proc/cpuinfo` & `cpu/online` | **DISPONIBLE** | `proc_cpuinfo_init`, `CONFIG_SYSFS=y` | `cpuinfo` |
| `/proc/meminfo` | **DISPONIBLE** | `proc_meminfo_init` | `meminfo` |
| `/proc/iomem` | **DISPONIBLE** | `ioresources_init`, `iomem_resource` | `iomem` |
| `/proc/interrupts` | **DISPONIBLE** | `proc_interrupts_init`, `show_interrupts` | `interrupts` |
| `/proc/cmdline` | **DISPONIBLE** | `proc_cmdline_init` | `cmdline` |
| `/proc/mounts` | **DISPONIBLE** | `proc_mounts_operations` | `mounts` |
| `/proc/device-tree` | **DISPONIBLE** | `of_core_init` (enlace a `/sys/firmware/devicetree/base`) | `dt [subpath]` |
| `/sys/bus/platform/{devices,drivers}` | **DISPONIBLE** | `CONFIG_SYSFS=y` | `platform devices\|drivers [filtro]` |
| `/sys/kernel/debug/devices_deferred` | **DISPONIBLE (al montar `debugfs`)** | `CONFIG_DEBUG_FS=y`, `debugfs_init`, `deferred_devs_show` | `deferred` |
| `/sys/kernel/debug/clk/clk_summary` | **DISPONIBLE (al montar `debugfs`)** | `CONFIG_COMMON_CLK=y`, `CONFIG_DEBUG_FS=y`, `clk_summary_show` | `clks [filtro]` |
| `/sys/kernel/debug/regulator/regulator_summary` | **DISPONIBLE (al montar `debugfs`)** | `CONFIG_REGULATOR=y`, `CONFIG_DEBUG_FS=y`, `regulator_summary_show` | `regulators [filtro]` |
| `/sys/class/udc` | **DISPONIBLE** | `CONFIG_USB_GADGET=y` (verificado `4e00000.usb` en E5) | `udc` |
| `/sys/fs/pstore` | **DISPONIBLE** | `CONFIG_PSTORE=y`, `CONFIG_PSTORE_RAM=y`, `CONFIG_PSTORE_CONSOLE=y`, `CONFIG_PSTORE_PMSG=y` | `pstore [archivo]` |
| `/sys/class/thermal/thermal_zone*` | **CONDICIONAL (`0` zonas esperadas en E5 DTB)** | `CONFIG_THERMAL=y`, `CONFIG_QCOM_TSENS=y`, pero `tsens0@4411000` y `pm6125_adc_tm` están `status = "disabled"` en E5 Minimal DTB. E6 detecta dinámicamente cualquier zona válida y reporta limpiamente `none (0 zones)` si no existen. | `thermal` |

> **Nota clave sobre `debugfs`:** En E5, `/init` no montaba `debugfs`. E6 monta `mount("debugfs", "/sys/kernel/debug", "debugfs", MS_NOSUID|MS_NODEV|MS_NOEXEC, NULL)` en arranque, desbloqueando de inmediato `devices_deferred`, `clk_summary` y `regulator_summary` sin tocar el kernel.

---

## 4. Telemetría estática vs dinámica separada (Fase D)

Para corregir la limitación de E5 (que cacheaba `UPTIME=0.77 5.29` al arrancar y lo retransmitía sin refresco), [`diag_core.c`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/diag_core.c) separa estrictamente dos bloques:

1. **Bloque estático (`=== KHAJE_E6_STATIC_INFO ===`):** Recolectado una sola vez al iniciar PID 1 (`UNAME`, `DT_MODEL`, `DT_COMPATIBLE`, `CMDLINE`, `CPU_POSSIBLE`, `BOOT_UPTIME_INITIAL`, `ELF_RW_CHECK`, códigos de retorno de los 6 montajes pseudo-FS, nodos `/dev/*`, `USB_MODE`, `USB_UDC`, política de seguridad). Accesible bajo demanda mediante `static`.
2. **Bloque dinámico (`=== KHAJE_E6_TELEMETRY seq=<N> ===`):** Releído **en vivo desde `/proc`, `/sys`, `debugfs` y `syslog(READ_ALL)`** en cada ciclo de `5 s` (y bajo demanda mediante `telemetry`):
   - `SEQ` (contador monotónico de muestras)
   - `UPTIME_LIVE` (lectura fresca de `/proc/uptime`)
   - `LOADAVG` (lectura fresca de `/proc/loadavg`)
   - `CPU_ONLINE` y conteo en vivo (`/sys/devices/system/cpu/online`)
   - `MEM_LIVE` (`MemTotal`, `MemFree`, `MemAvailable` frescos desde `/proc/meminfo`)
   - `USB_STATE` (`udc`, `state`, `current_speed` frescos desde `/sys/class/udc/<udc>/`)
   - `THERMAL` (escaneo en vivo de `/sys/class/thermal/thermal_zone*/{type,temp}`, o `none (0 zones)`)
   - `KMSG_STATS` (bytes totales, líneas totales y conteo de líneas de error/warning en el ring buffer vivo, sin limpiarlo)
   - `PLATFORM_STATE` (conteo vivo de `devices`, `drivers`, `deferred` y `pstore_files`)

---

## 5. Seguridad por construcción y pruebas automatizadas (Fase E)

Implementado en [`security.c`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/security.c) y verificado doblemente por auditoría binaria ARM64 + suite de pruebas en host ([`test_host.c`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/test_host.c)):

- **Almacenamiento / particiones:** `DATA`, `SYSTEM`, `VENDOR`, `UFS` y `/dev/block/*` nunca se montan ni se abren. Los 7 `mount()` del binario montan exclusivamente pseudo-sistemas de archivos en memoria (`devtmpfs`, `tmpfs` fallback, `proc`, `sysfs`, `debugfs`, `configfs`, `pstore`).
- **Memoria física y MMIO:** `/dev/mem`, `/dev/kmem`, `/dev/port` y cualquier ruta bajo `/dev` o con `..` son rechazados por [`khaje_path_is_allowed()`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e6-initramfs/src/security.c#L45-L115). Cero escrituras MMIO, cero cambios a voltajes/frecuencias/reguladores/TrustZone/XPU.
- **Aislamiento de red:** Cero syscalls `socket()` (`198`) presentes en el binario ELF ARM64; acceso restringido exclusivamente al USB ACM físico de desarrollo.
- **Bloqueo de operadores y comandos mutantes:** El intérprete rechaza `>`, `<`, `|`, `;`, `&`, `$`, `` ` `` así como `mount`, `umount`, `reboot`, `poweroff`, `dd`, `devmem`, `insmod`, `rmmod`, `sh`, `write`.
- **Resultados de validación offline:**
  - **Suite unitaria y de seguridad en host:** **49 / 49 PASS (`0 FAIL`)** ([`repro-build1.log`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/repro-build1.log)).
  - **Auditoría de syscalls en desensamblado ARM64:** **46 / 46 instrucciones `svc #0`** pertenecen exclusivamente a 19 syscalls esperadas; **0** llamadas a `socket(198)`, `reboot(142)`, `init_module(105)`, `mmap(222)` o `execve(221)` ([`syscall-audit.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/syscall-audit.txt)).
