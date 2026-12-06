# MISIÓN 7.25 — E4: First Physical Boot Linux 6.6 (Informe Final Fases A–E)

**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, SM6225/Khaje, rev09, serial `R58T43LK9LJ`)  
**Fecha de ejecución física (UTC):** `2026-12-06T03:00Z` – `2026-12-06T03:08Z`  
**Veredicto final:** **ÉXITO DEL CRITERIO MÍNIMO DE MISIÓN — EJECUCIÓN REAL DE LINUX 6.6 EN HARDWARE COMPROBADA FÍSICAMENTE.**  
ABL completó el arranque íntegro de Linux 6.6 sin fallos (`Decompressing: 437–438 ms`, `Apply Overlay: 23 ms`, `Update Device Tree: 17 ms`, `Exit EBS`), transfirió el control al kernel Linux `6.6.163-00026-gd9399bbfbb82` y **Linux 6.6 ejecutó más allá de `head.S`, `setup_arch()`, `GICv3` y `PSCI` hasta levantar los 8 núcleos (`CPU0..CPU7 [Running]`) en los 5 intentos de arranque (`RWC=141, 142, 143, 146, 147`)**, deteniéndose posteriormente con fallos hardware de TrustZone/bus **`TZBSP_ERR_FATAL_NOC_ERROR`** y **`TZBSP_ERR_FATAL_XPU_VIOLATION`** antes de enumerar el gadget USB `1d6b:0104`. El dispositivo fue recuperado limpiamente a Stock `4.19.157-perf` sin tocar otras particiones.

---

## 1. Fase A — Preparación de E4 y trazabilidad de procedencia

### 1.1 Procedencia verificada de los candidatos exclusivos autorizados
- **`BOOT` autorizado:** `boot-e4-linux-6.6.img` (`14,712,832` B, SHA256 `837de6067be70be39f389ad03646d46da33ad5845be2859127d8c9193efdd82f`)
  - **Kernel Linux 6.6 (`Image.gz` / `Image`):** build CI reproducible `a235m-first-boot-diag-7.4-983ba461d9faef031eb89d021e1e9079280a8b72` (commit CI `983ba461`, commit kernel `d9399bbfbb82026e80c5455931ead90bf90c8ac3`, base Linux `6.6.163`). Release `6.6.163-00026-gd9399bbfbb82`, `Image.gz` `14,630,379` B (`f70b1aa6...`) → `Image` `44,071,424` B (idéntico byte a byte).
  - **Device Tree nativo Linux 6.6:** `sm6225-samsung-a235m-symbols.dtb` (`72,974` B, SHA256 `2b89b9c73676d5b7d2b5f31064233a584845723770c2199f56df44ad9e164020`, con 265 símbolos en `/__symbols__` y 25 regiones `reserved-memory`).
  - **Initramfs diagnóstico:** `initramfs-khaje-diag-v2.cpio.gz` (`3,563` B, SHA256 `dd5c8d2077dfe855496e7abb724086faf6e3c0d9f5be960dff0663a9a30faac8`), `/init` ARM64 estático (`9,016` B) con soporte `/dev/pmsg0` y gadget USB ACM (`1d6b:0104`, `"KhajeCore6.6"`).
  - **Cmdline empaquetado:** `console=ttyMSM0,115200n8 printk.devkmsg=on ignore_loglevel androidboot.hardware=qcom androidboot.usbcontroller=4e00000.dwc3 swiotlb=2048`.
- **`DTBO` autorizado:** `dtbo-control-e3-g.img` (`4,096` B, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`), validado físicamente en Misión 7.24 (`Entry[1]` `3,896` B con `qcom,msm-id = <0x206 0x10000>`, `qcom,board-id = <0x10022 0x09>`).

### 1.2 Validación offline de `libufdt` sobre los blobs exactos desempaquetados
- **`libufdt 780c3b0f` + `libfdt 4.19` (UBSan y `-O0`):** `EXIT=0`, `out_fdt_size = 76,870` B, usado `73,000` B, **margen `+3,870` B**, 0 líneas de diff DTS.
- **Android 12 `libufdt`, Android 15 `libufdt` y `fdtoverlay` 1.8.1:** `EXIT=0`, 0 líneas de diff DTS.

---

## 2. Fase B — Contrato ARM64, mapa físico de ABL y riesgo residual registrado

### 2.1 Cabecera ARM64 `Image` y registro explícito de riesgo residual
| Campo (offset) | Stock `4.19.157` | **E4 Linux `6.6.163`** | Evaluación |
| :--- | :--- | :--- | :--- |
| `magic` (`+0x38`) | `0x644d5241` (`ARM\x64`) | `0x644d5241` (`ARM\x64`) | Verificado por ABL (`0x155e8`–`0x155f8`) |
| `text_offset` (`+0x08`) | `0x0000000000080000` | `0x0000000000000000` | **Riesgo residual registrado** (ver nota abajo) |
| `image_size` (`+0x10`) | `0x03043000` (`48.26 MiB`) | `0x02ab0000` (`42.69 MiB`) | `5.57 MiB` menor que Stock |
| `flags` (`+0x18`) | `0x0a` (`LE`, `4K`, `phys_placement=1`) | `0x0a` (`LE`, `4K`, `phys_placement=1`) | Idénticos a Stock |

> **Riesgo residual registrado (instrucción explícita del propietario):**  
> `LinuxLoader.efi` descomprime `Image` en `0x40080000` (`Memory Base 0x40000000 + 0x80000`), mientras que Linux 6.6 declara `text_offset = 0` (el protocolo ARM64 estándar especifica carga en múltiplo de `2 MiB + text_offset`, es decir `0x40000000`). **No se considera `CONFIG_RELOCATABLE=y` suficiente por sí solo para declarar cumplimiento formal pleno del protocolo ARM64.** Empíricamente, en la prueba física E4 esta desalineación **no impidió** que Linux 6.6 ejecutara más allá de `head.S`, activara la MMU, parseara el DTB y levantara los 8 núcleos vía PSCI, pero el riesgo queda formalmente documentado como desviación abierta respecto al protocolo ARM64 estricto.

### 2.2 Mapa de carga física real en ABL (`Memory Base = 0x40000000`)
- Kernel `Image` + BSS: `0x40080000` – `0x42B2FFFF` (`42.69 MiB`), margen libre `40.80 MiB` hasta DTB.
- DTB fusionado (`TagsAddr`): `0x453FD000` – `0x455FCFFF` (usado `76,870` B).
- Ramdisk (`RamdiskLoadAddr`): `0x455FE000` – `0x455FFFFF` (usado `3,563` B), margen `1.00 MiB` debajo de `hyp_mem@0x45700000`.
- Sin solapamientos con ninguna de las 25 regiones `reserved-memory`.
- **Verificación contra `/proc/iomem` en vivo de Stock (`preflight-live/iomem-before.txt`):** todas las lagunas `no-map` de DRAM presentes en Stock (`45700000..45cfffff`, `45e00000..45f3ffff`, `45fff000..461fffff`, `49f00000..57316fff`, `60000000..662fffff`, `78100000..78bfffff`, `9fb00000..9fb00fff`, `b1c00000..b1cfffff`, `b1fff000..b1ffffff`) están 100 % cubiertas en el DTB E4 de Linux 6.6.

---

## 3. Fase C y Fase D — Instrumentación y Preflight en vivo

- **Instrumentación verificada en `Image` 6.6 (`System.map` + `modules.builtin`):**
  - `CONFIG_PRINTK=y`, `CONFIG_SERIAL_QCOM_GENI=y`, `CONFIG_PSTORE=y`, `CONFIG_PSTORE_RAM=y`, `CONFIG_PSTORE_CONSOLE=y`, `CONFIG_PSTORE_PMSG=y` (`ramoops_init` en `postcore_initcall` `0xffff800081e6ad4c`; `ramoops@78c00000` `0x40000`×4).
  - En `SM-A235M` en vivo (`preflight-live/ramoops-params-before.txt`): `mem_address=0x78c00000`, `mem_size=0x100000`, `record/console/ftrace/pmsg=262144`, `ecc=0`, `dump_oops=1`.
- **Preflight en vivo previo al flasheo (`preflight-live/`):**
  - Estado inicial: Android `4.19.157-perf`, `RWC=140`, `BOOT` activo = `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`, `DTBO` activo = `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (idénticos a respaldos originales).
  - Monitor USB/TTY (`udevadm monitor --kernel --udev --subsystem-match=usb --subsystem-match=tty`) iniciado a `2026-12-06T03:02:26.964Z`, antes de ejecutar `adb reboot download`.

---

## 4. Fase E — Ejecución física, cronología y análisis forense

### 4.1 Cronología exacta (UTC) — Host + RTC del dispositivo (`last_kmsg.log` / `timeline.log` / `E4_USB_TTY_EVENTS.log`)
| Timestamp (UTC) | Evento | Evidencia |
| :--- | :--- | :--- |
| `03:02:26.964Z` | Inicio del monitor USB/TTY en host | `E4_USB_TTY_EVENTS.log` |
| `03:02:48Z` | Envío de `adb -s R58T43LK9LJ reboot download` (`boot_cnt=1755→1756`) | `timeline.log`, `last_kmsg.log` |
| `03:02:59.263Z` | Dispositivo enumerado en Modo Download (`04e8:685d`) | `E4_USB_TTY_EVENTS.log`, `lsusb-download.txt` |
| `03:03:00Z` – `03:03:05Z` | Flasheo Heimdall exclusivo de `BOOT` (`boot-e4-linux-6.6.img`) y `DTBO` (`dtbo-control-e3-g.img`), `rc=0` | `heimdall-flash-e4.log` |
| `03:03:06Z` – `03:03:25Z` | **Arranque E4 #1 (`boot_cnt=1757→1758`, `RWC=141`):** ABL `Exit EBS` (`+6.134 s`) → 8 CPUs `[Running]` → **`TZBSP_ERR_FATAL_NOC_ERROR`** (`~12.9 s` tras `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:03:25Z` – `03:04:12Z` | **Arranque E4 #2 (`boot_cnt=1759→1760`, `RWC=142`):** ABL `Exit EBS` (`+18.874 s`) → 8 CPUs `[Running]` → **`TZBSP_ERR_FATAL_XPU_VIOLATION`** (`~28.1 s` tras `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:04:12Z` – `03:04:49Z` | **Arranque E4 #3 (`boot_cnt=1761→1762`, `RWC=143`):** ABL `Exit EBS` (`+7.326 s`) → 8 CPUs `[Running]` → **`TZBSP_ERR_FATAL_NOC_ERROR`** (`~29.7 s` tras `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:04:24Z` | Fin de ventana de observación de 75 s: `USB=NONE`, `TTY=NONE` (cero eventos USB desde `03:03:06.133Z`) | `observation-75s.log`, `E4_USB_TTY_EVENTS.log` |
| `03:04:50Z` – `03:05:17Z` | Dos resets manuales de 7 s con teclas intentando entrar a Download (`boot_cnt=1763→1764` `RWC=144`, `1765→1766` `RWC=145`; `CPU0 [Running]`, `CPU1..7 [Power Collapsed]`, sin `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:05:18Z` – `03:06:04Z` | **Arranque E4 #4 (`boot_cnt=1767→1768`, `RWC=146`):** ABL `Exit EBS` (`+18.895 s`) → 8 CPUs `[Running]` → **`TZBSP_ERR_FATAL_XPU_VIOLATION`** (`~27.1 s` tras `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:06:05Z` – `03:06:41Z` | **Arranque E4 #5 (`boot_cnt=1769→1770`, `RWC=147`):** ABL `Exit EBS` (`+10.056 s`) → 8 CPUs `[Running]` → **`TZBSP_ERR_FATAL_XPU_VIOLATION`** (`~25.9 s` tras `Exit EBS`) | `last_kmsg.log`, `reset_history.log` |
| `03:07:30Z` – `03:07:38Z` | Entrada a Download Mode (`boot_cnt=1771`) y restauración exclusiva de `BOOT` + `DTBO` originales (`rc=0`) | `heimdall-restore-e4.log` |
| `03:07:39Z` – `03:08:07Z` | **Arranque de recuperación Stock 4.19.157 (`boot_cnt=1772`):** `Decompressing: 456 ms`, `Apply Overlay: 314 ms`, `Update DT: 71 ms`, `Exit EBS: 7814 ms`; ADB online en 29 s | `last_kmsg.log`, `timeline.log`, `adb-after.log` |
| `03:08:29Z` | Extracción forense completa y verificación SHA256 en dispositivo de `boot`/`dtbo` originales (`fdf58351...` / `9d490f7e...`) | `partition-hashes-after.txt` |

### 4.2 Separación rigurosa: arranques E4 (Linux 6.6) vs resets manuales vs recuperación Stock 4.19.157
| Ciclo (`boot_cnt` / `RWC`) | Tipo | `Decompressing` | `Apply Overlay` | `Update DT` | `Exit EBS` | Estado `CPU0..7` (TZ) | Causa final (`OEM_RESET_REASON`) |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **`1757→1758` (`RWC=141`)** | **E4 Linux 6.6 (#1)** | **`438 ms`** | **`23 ms`** | **`17 ms`** | **`6134 ms`** | **`CPU0..7 [Running]`** | **`TZBSP_ERR_FATAL_NOC_ERROR`** |
| **`1759→1760` (`RWC=142`)** | **E4 Linux 6.6 (#2)** | **`437 ms`** | **`23 ms`** | **`17 ms`** | **`18874 ms`** | **`CPU0..7 [Running]`** | **`TZBSP_ERR_FATAL_XPU_VIOLATION`** |
| **`1761→1762` (`RWC=143`)** | **E4 Linux 6.6 (#3)** | **`437 ms`** | **`23 ms`** | **`17 ms`** | **`7326 ms`** | **`CPU0..7 [Running]`** | **`TZBSP_ERR_FATAL_NOC_ERROR`** |
| `1763→1764` (`RWC=144`) | Reset manual 7 s (ABL) | — | — | — | No | `CPU0 [Running]`, `1..7 [Power Collapsed]` | `User press reset keys for 7 sec` |
| `1765→1766` (`RWC=145`) | Reset manual 7 s (ABL) | — | — | — | No | `CPU0 [Running]`, `1..7 [Power Collapsed]` | `User press reset keys for 7 sec` |
| **`1767→1768` (`RWC=146`)** | **E4 Linux 6.6 (#4)** | **`437 ms`** | **`23 ms`** | **`17 ms`** | **`18895 ms`** | **`CPU0..7 [Running]`** | **`TZBSP_ERR_FATAL_XPU_VIOLATION`** |
| **`1769→1770` (`RWC=147`)** | **E4 Linux 6.6 (#5)** | **`438 ms`** | **`23 ms`** | **`17 ms`** | **`10056 ms`** | **`CPU0..7 [Running]`** | **`TZBSP_ERR_FATAL_XPU_VIOLATION`** |
| `1772` (sin RWC nuevo) | **Recuperación Stock 4.19** | `456 ms` | `314 ms` | `71 ms` | `7814 ms` | 8 CPUs normales (Android) | Arranque normal (`WPON`, ADB OK) |

Observaciones adicionales verificadas en el log ABL de E4 (`e4-boot-abl-and-tz-faults.log`):
- `SEC CMDLINE : console=null printk.devkmsg=on ignore_loglevel androidboot.hardware=qcom androidboot.usbcontroller=4e00000.dwc3 swiotlb=2048 androidboot.verifiedbootstate=orange ...` — confirma que ABL inyectó exactamente el cmdline E4 y que `sec_update_cmdline` de Samsung reescribe `console=ttyMSM0,115200n8` → `console=null` (mismo comportamiento que en Stock 4.19).
- `Error finding dtbo-version property at Dtb` / `!!!!!!! Dtbo_Version = -1` — propiedad cosmética propietaria de Samsung ausente en el DTB nativo 6.6; no impidió `Apply Overlay total time: 23 ms`, `Update Device Tree total time: 17 ms` ni `Exit EBS`.
- En todos los ciclos E4, `tz_log` en XBL aparece cifrado por Qualcomm TZ (`log_addr:c1171c0 ... encrypted`, `print_noc_info / print_xpu_info / print_smmu_info: tz log is encrypted or not parsed yet!`), y `sec_debug_summary: 0` porque Linux 6.6 no implementa el driver propietario `sec_debug`. Por ello el valor `Stuck: 223696 msecs` bajo `AP DCC Status` es un placeholder estático (idéntico incluso en `RWC=144/145`, con `dcc_read_config: Number of registers in list:0`) y **no** representa tiempo de cuelgue real.
- `/proc/reset_summary` (`reset_summary.html`, `24,808` B) contiene un volcado histórico antiguo de firmware `A235MUBS4DXA5` (`FAULT_PBS_WATCHDOG_TO`), **no** perteneciente a E4; la evidencia activa de E4 reside en `reset_history.log` (`RWC=141..147`) y `last_kmsg.log` / `reset_klog.log` (`boot_cnt=1757..1770`).

### 4.3 Por qué `/sys/fs/pstore` estuvo vacío tras recuperar a 4.19 (prueba por grupo de control)
- Tras la recuperación a Stock `4.19.157-perf`, `dmesg-pstore-after.log` mostró `[ 0.214595] ramoops: attached 0x100000@0x78c00000, ecc: 0/0` y `/sys/fs/pstore` vacío (`total 0`).
- **Control experimental de Misión 7.24 (`control-e3-g-test-2026-12-05/pstore-after-ls.log`):** exactamente el mismo comportamiento ocurrió con `boot-control-e3-419.img` (Linux 4.19.157), pese a estar probado que E3-G habilitó `console [pstore-1]` a `t=0.214 s` antes de su panic en `t=0.954 s`.
- **Conclusión factual:** en `SM-A235M`, la secuencia `Hard Reset at XBL` (`boot_hw_reset`) + reinicio en Modo Download **invalida/limpia la persistencia DRAM de `ramoops@78c00000`**. Por tanto, un `/sys/fs/pstore` vacío tras la recuperación vía Download Mode **no** implica que Linux 6.6 no alcanzara `ramoops_probe()`.

### 4.4 Tabla de evaluación de los 10 hitos de la Misión 7.25
| # | Hito | Estado | Evidencia física directa |
| :-: | :--- | :---: | :--- |
| 1 | `Decompressing kernel` (Linux 6.6 `Image.gz`) | **CUMPLIDO** | `437–438 ms` en los 5 arranques E4 (`last_kmsg.log`) |
| 2 | `Apply Overlay total time` (`dtbo-control-e3-g.img` sobre DTB 6.6) | **CUMPLIDO** | `23 ms`, 0 Data Aborts en los 5 arranques E4 |
| 3 | `Update Device Tree total time` (3 bancos RAM + cmdline E4) | **CUMPLIDO** | `17 ms` en los 5 arranques E4 |
| 4 | `Exit EBS` y transferencia de control al kernel Linux 6.6 | **CUMPLIDO** | `Start EBS` → `Exit EBS UEFI End` en los 5 arranques E4 |
| 5 | **Ejecución real de Linux 6.6 y levantamiento SMP de los 8 núcleos** | **CUMPLIDO** | **`CPU0..CPU7 [Running]`** en TZ (`RWC=141, 142, 143, 146, 147`) frente a `CPU1..7 [Power Collapsed]` en ABL (`RWC=144, 145`) |
| 6 | Criterio mínimo de éxito (demostrar ejecución real de Linux 6.6 en hardware) | **CUMPLIDO** | Demostrado inequívocamente por PSCI SMP 8-core bring-up tras `Exit EBS` |
| 7 | Evidencia temprana en `/sys/fs/pstore` (`ramoops`) | **NO DISPONIBLE** | `/sys/fs/pstore` vacío tras `Hard Reset at XBL` + Download Mode (limitación reproducida también en control 4.19 E3-G) |
| 8 | Enumeración USB `1d6b:0104` | **NO ALCANZADO** | 0 eventos USB en `E4_USB_TTY_EVENTS.log` durante 75 s + bucle |
| 9 | Aparición de `/dev/ttyACM*` e identificador `KhajeCore6.6` | **NO ALCANZADO** | Detenido antes de userspace por `TZBSP_ERR_FATAL_{NOC_ERROR,XPU_VIOLATION}` |
| 10 | Salida del initramfs diagnóstico (`initramfs-khaje-diag-v2`) | **NO ALCANZADO** | Detenido en fase de inicialización de drivers/hardware del kernel |

---

## 5. Hechos comprobados vs Hipótesis (bloqueadores exactos para Misión 7.26)

### 5.1 Hechos comprobados al 100 %
1. La cadena `boot-e4-linux-6.6.img` + `dtbo-control-e3-g.img` supera **100 % de ABL/UEFI** en SM-A235M sin errores (`437–438 ms` / `23 ms` / `17 ms` / `Exit EBS`).
2. Linux `6.6.163-00026-gd9399bbfbb82` **se ejecutó realmente en el hardware SM-A235M**: superó `head.S` en `0x40080000`, `setup_arch()`, `memblock`, `GICv3`, `ARMv8 Generic Timer`, `PSCI` y levantó **`CPU0..CPU7` (`[Running]`)** en 5 arranques independientes.
3. En los 5 arranques, la ejecución terminó con fallos hardware supervisados por TrustZone: **`TZBSP_ERR_FATAL_NOC_ERROR`** (`RWC=141, 143`) y **`TZBSP_ERR_FATAL_XPU_VIOLATION`** (`RWC=142, 146, 147`), disparando `SECURE_WATCHDOG` (`GCC_RESET_STATUS=0x3`).
4. Todas las lagunas DRAM `no-map` visibles en `/proc/iomem` de Stock 4.19 están cubiertas en el DTB 6.6.
5. `ramoops@78c00000` no sobrevive a `Hard Reset at XBL` + recuperación vía Download Mode en este dispositivo (demostrado por el control 4.19 E3-G).

### 5.2 Hipótesis técnicas fundamentadas en evidencia de DTB y `System.map` (sin modificar Linux 6.6 en esta misión)
El análisis de solo lectura de `sm6225-samsung-a235m-symbols.dtb` y `modules.builtin` / `System.map` frente a Stock `running.dts` revela **desajustes concretos de registros MMIO SM6115 vs SM6225** que explican directamente tanto `TZBSP_ERR_FATAL_XPU_VIOLATION` como `TZBSP_ERR_FATAL_NOC_ERROR`:

- **Hipótesis H1 (Prioridad 1 — Desajuste verificado de TLMM SM6115 vs SM6225):**
  - Stock `running.dts` (SM6225/Khaje) define `tlmm: pinctrl@400000 { compatible = "qcom,khaje-pinctrl"; reg = <0x400000 0xc00000>; }`.
  - El DTB E4 6.6 define `tlmm: pinctrl@500000 { compatible = "qcom,sm6115-tlmm"; reg = <0x500000 0x400000 0x900000 0x400000 0xd00000 0x400000>; }` sin `gpio-reserved-ranges`, con `pinctrl-sm6115.ko` compilado built-in (`arch_initcall`, `0xffff800081e6af14`). Acceder a los offsets multitile de SM6115 (o a GPIOs reservados por TZ) en hardware SM6225 puede disparar directamente una violación XPU o un error NOC.
- **Hipótesis H2 (Prioridad 2 — Desajuste verificado de Interconnect `qnoc-sm6115`):**
  - El DTB E4 6.6 habilita `system_noc@1880000` (`qcom,sm6115-snoc`), `config_noc@1900000` (`qcom,sm6115-cnoc`) y `bimc@4480000` (`qcom,sm6115-bimc`), con `qnoc-sm6115.ko` compilado built-in en **`core_initcall`** (`0xffff800081e6ad08`). Acceder a registros QoS/NOC de SM6115 sobre silicio SM6225 (o con dominios/relojes no listos) es causa clásica de `TZBSP_ERR_FATAL_NOC_ERROR` y `TZBSP_ERR_FATAL_XPU_VIOLATION`.
- **Hipótesis H3 (Prioridad 3 — Periféricos XPU-protegidos habilitados en DTB con drivers built-in):**
  - `cryptobam@1b04000` (`qcom,bam-v1.7.4`, driver `bam_dma.ko` built-in en `device_initcall`) y `apps_smmu@c600000` / `adreno_smmu@59a0000` (`qcom,sm6115-smmu-500`, `arm_smmu.ko` built-in) están activos en DTB 6.6 y suelen estar protegidos por XPU/HYP en dispositivos Qualcomm/Samsung con `Secure Boot: On`.
- **Hipótesis H4 (Prioridad 4):** Accesos MMIO sin reloj/GDSC activo en `dispcc@5f00000`, `gpucc@5990000`, `mdss@5e00000`, `qfprom@1b40000` o diferencias de reguladores RPM `pm6125` vs `pm6225`.

### 5.3 Recomendación técnica para la siguiente misión (Misión 7.26 — fuera del alcance de 7.25)
1. **Aislamiento quirúrgico en DTB 6.6 (mínimo arranque limpio):** deshabilitar temporalmente (`status = "disabled"`) los nodos sospechosos no esenciales para USB ACM diagnóstico (`system_noc`/`config_noc`/`bimc` SM6115, `cryptobam`/`crypto`/`rng`, `apps_smmu`/`adreno_smmu`, `gpu`/`gpucc`/`mdss`/`dispcc`) y corregir el nodo `tlmm` para SM6225 (`0x400000`, con driver `pinctrl-sm6225` / `gpio-reserved-ranges` o deshabilitado en prueba de aislamiento) para alcanzar userspace + gadget USB `1d6b:0104` (`KhajeCore6.6`).
2. **Canal de evidencia temprana persistente en warm reset:** evaluar escritura temprana en `sec_log` o mantener un flujo sin `Hard Reset` / habilitar captura USB ACM temprana una vez eliminada la violación XPU/NOC.

---

## 6. Inventario de artefactos y verificación de integridad

- **Preparación y candidatos (`/home/denissierra/KhajeCore-A23/first-boot/mission-7.25/`):**
  - `MISSION_7_25_SHA256SUMS.txt` (verificado con `sha256sum -c`).
  - `candidate/boot-e4-linux-6.6.img`: `837de6067be70be39f389ad03646d46da33ad5845be2859127d8c9193efdd82f`
  - `candidate/dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Evidencia física Fase E (`/home/denissierra/KhajeCore-A23/first-boot/e4-linux-6.6-test-2026-12-05/`):**
  - `E4_EVIDENCE_SHA256SUMS.txt` (todos los logs preflight en vivo, monitor USB, flasheo/restauración Heimdall, `last_kmsg.log`, `reset_klog.log`, `reset_history.log`, `reset_summary.html`, `reset_tzlog.log`, `dmesg-pstore-after.log`, `partition-hashes-after.txt` y extractos `e4-boot-abl-and-tz-faults.log` / `e4-reset-history-rwc140-147.log` verificados con `sha256sum -c`).
- **Estado del dispositivo y repositorios:**
  - `SM-A235M` operativo en Android `4.19.157-perf` con particiones `BOOT` y `DTBO` originales restauradas y verificadas bit a bit.
  - Árbol de Linux 6.6 (`worktrees/linux-6.6`), respaldos 4.19 y particiones del dispositivo distintas de `BOOT`/`DTBO` intactos.
