# MISIÓN 7.25 — E4: First Physical Boot Linux 6.6 (Fases A–D Completadas; Fase E Pendiente de Autorización)

**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, SM6225/Khaje, rev09)  
**Estado actual:** **Fases A, B, C y D completadas offline al 100 %**. Candidato definitivo **`boot-e4-linux-6.6.img` + `dtbo-control-e3-g.img`** empaquetado y validado. **Detenido antes de Fase E** a la espera de reconexión USB del dispositivo y autorización explícita del usuario para flashear.

---

## 1. Fase A — Preparación de E4 y trazabilidad de procedencia

### 1.1 Procedencia verificada de cada componente
- **Kernel Linux 6.6 (`Image` / `Image.gz`):**
  - Origen: build CI reproducible `a235m-first-boot-diag-7.4-983ba461d9faef031eb89d021e1e9079280a8b72` (commit CI `983ba461`, commit kernel `d9399bbfbb82026e80c5455931ead90bf90c8ac3`, árbol base Linux `6.6.163` `e2bb30811`).
  - Release: `6.6.163-00026-gd9399bbfbb82`, compilado con `aarch64-linux-gnu-gcc 13.3.0` / `binutils 2.42`, 1,138 módulos in-tree en el baseline `run-47400816731`.
  - Incluye el fragmento diagnóstico de primer arranque `d9399bbf` (`CONFIG_PSTORE=y`, `CONFIG_PSTORE_RAM=y`, `CONFIG_PSTORE_CONSOLE=y`, `CONFIG_PSTORE_PMSG=y`), OpenUSB (`USB_DWC3_QCOM=y`, `USB_DWC3_GADGET=y`, `USB_F_ACM=y`, `USB_F_FS=y`, `PHY_QCOM_USB_SNPS_FEMTO_V2=y`), OpenBluetooth, OpenModem y Khaje Core SM6225.
  - Verificación de descompresión: `gzip.decompress(Image.gz) == Image` (`14,630,379` B → `44,071,424` B, **idéntico byte a byte**).
- **Device Tree nativo Linux 6.6 (`sm6225-samsung-a235m-symbols.dtb`):**
  - Tamaño: `72,974` B, SHA256 `2b89b9c73676d5b7d2b5f31064233a584845723770c2199f56df44ad9e164020` (idéntico al evaluado en Misión 7.22 `e4-evaluation/merged-libfdt.dtb`).
  - **Diferencia crítica respecto a intentos previos 7.4/7.11:** contiene **`/__symbols__` (265 símbolos)**, requisito indispensable verificado en `LinuxLoader.efi` (`0xd164d: "Bad main_symbols in ufdt_overlay_do_fixups"`).
- **DTBO validado físicamente (`dtbo-control-e3-g.img`):**
  - Tamaño: `4,096` B, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`.
  - Validado físicamente en Misión 7.24 (`RWC=139` y `RWC=140`) hasta `Apply Overlay total time: 144 ms`, `Update Device Tree total time: 64 ms`, `Exit EBS` y ejecución del kernel.
- **Initramfs de diagnóstico (`initramfs-khaje-diag-v2.cpio.gz`):**
  - Tamaño: `3,563` B, SHA256 `dd5c8d2077dfe855496e7abb724086faf6e3c0d9f5be960dff0663a9a30faac8`.
  - Contiene `/init` ELF ARM64 estático (`9,016` B) que monta `/proc`, `/sys`, `devtmpfs`, `configfs`, `/sys/fs/pstore`, lee `/proc/device-tree/model`, `/proc/uptime`, `/proc/cpuinfo`, `/proc/meminfo`, escribe evidencia en `/dev/kmsg` y `/dev/pmsg0`, y configura el gadget USB ACM (`idVendor=0x1d6b`, `idProduct=0x0104`, `"KhajeCore6.6"` / `"SM-A235M FirstBoot Diag"`).

### 1.2 Validación offline definitiva de ABL/`libufdt` sobre los blobs exactos desempaquetados de `boot-e4-linux-6.6.img` + `dtbo-control-e3-g.img`

| Motor | Entrada exacta | `out_fdt_size` (B) | Usado (B) | Margen (B) | Resultado | Diff DTS vs base |
| :--- | :--- | ---: | ---: | ---: | :---: | :---: |
| **`libufdt 780c3b0f` + `libfdt 4.19` (UBSan)** | `unpacked/dtb` (`72,974` B) + `dtbo-entry-.1` (`3,896` B) | **76,870** | **73,000** | **+3,870** | **PASS (`EXIT=0`)** | **0 líneas** |
| **`libufdt 780c3b0f` + `libfdt 4.19` (`-O0`)** | `unpacked/dtb` + `dtbo-entry-.1` | **76,870** | **73,000** | **+3,870** | **PASS (`EXIT=0`)** | **0 líneas** |
| Android 12 `libufdt` (`ufdt_overlay_test_app`) | `unpacked/dtb` + `dtbo-entry-.1` | 76,870 | — | — | **PASS (`EXIT=0`)** | **0 líneas** |
| Android 15 `libufdt` (`ufdt_overlay_test_app_15`) | `unpacked/dtb` + `dtbo-entry-.1` | 76,870 | — | — | **PASS (`EXIT=0`)** | **0 líneas** |
| `fdtoverlay` (moderno 1.8.1) | `unpacked/dtb` + `dtbo-entry-.1` | — | — | — | **PASS (`EXIT=0`)** | **0 líneas** |

- Selección ABL verificada: tanto el DTB base (`sm6225-samsung-a235m-symbols.dtb`) como `Entry[1]` de `dtbo-control-e3-g.img` declaran `qcom,msm-id = <0x206 0x10000>` y `qcom,board-id = <0x10022 0x09>` (mismos identificadores validados físicamente en Misión 7.24 con `androidboot.dtb_idx=0 androidboot.dtbo_idx=1 androidboot.revision=9`).

---

## 2. Fase B — Validación del contrato ARM64 y mapa de memoria física en ABL

### 2.1 Cabecera ARM64 `Image` (contraste Linux 6.6 vs Stock 4.19.157 y [arm64/booting.html](https://docs.kernel.org/6.6/arch/arm64/booting.html))

| Campo (offset) | Stock `4.19.157` | **E4 Linux `6.6.163`** | Evaluación |
| :--- | :--- | :--- | :--- |
| `magic` (`+0x38`) | `0x644d5241` (`ARM\x64`) | `0x644d5241` (`ARM\x64`) | **PASS** (verificado por ABL en `0x155e8`–`0x155f8`) |
| `code0` / `code1` | `0x91005a4d` / `0x148bffff` | `0xfa405a4d` / `0x14725827` | **PASS** (rama válida a `primary_entry`) |
| `text_offset` (`+0x08`) | `0x0000000000080000` | `0x0000000000000000` | **PASS** (`CONFIG_RELOCATABLE=y` en `head.S:876` absorbe `0x40080000 & (SZ_2M-1) = 0x80000`) |
| `image_size` (`+0x10`) | `0x03043000` (48.26 MiB) | **`0x02ab0000` (42.69 MiB)** | **PASS** (`5.57 MiB` menor que Stock; verificado por ABL en `0x155fc`–`0x15610`) |
| `flags` (`+0x18`) | `0x0a` (`LE`, `4K`, `phys_placement=1`) | `0x0a` (`LE`, `4K`, `phys_placement=1`) | **PASS** (idénticos a Stock) |

### 2.2 Mapa de carga física real reconstruido de `LinuxLoader.efi` (`0x15108`–`0x151e8`, constantes en `0xbd098`–`0xbd0a4`)

Con `Memory Base Address = 0x40000000` (confirmado en los logs físicos de E3-G):

| Región | Dirección física real en ABL | Tamaño | Solapamiento |
| :--- | :--- | ---: | :---: |
| **Linux 6.6 `Image` (descomprimido + BSS)** | `0x40080000` – `0x42B2FFFF` | `42.69 MiB` (`0x02AB0000`) | **NINGUNO** |
| *Espacio libre entre fin de Kernel y DTB* | `0x42B30000` – `0x453FCFFF` | **`40.80 MiB`** (`0x028CD000`) | — |
| **DTB fusionado (`TagsAddr`)** | `0x453FD000` – `0x455FCFFF` (slot 2 MiB; usado `76,870` B) | `75.07 KiB` (`0x00012C46`) | **NINGUNO** |
| **Ramdisk (`RamdiskLoadAddr`)** | `0x455FE000` – `0x455FFFFF` (usado `3,563` B) | `3.48 KiB` (`0x00000DEB`) | **NINGUNO** |
| *Techo de región ABL (`Base + 0x05600000`)* | `0x45600000` – `0x456FFFFF` | **`1.00 MiB`** | — |
| **Primera memoria reservada (`hyp_mem`)** | `0x45700000` – `0x45CFFFFF` | `6.00 MiB` (`no-map`) | **NINGUNO** |

### 2.3 Contrato hardware base en DTB 6.6 frente a Stock `running.dts`
- **SoC / placa / revisión:** `qcom,msm-id = <0x206 0x10000>`, `qcom,board-id = <0x10022 0x09>`, `compatible = "samsung,a235m", "qcom,sm6225"` — **coincidencia exacta**.
- **CPUs / MPIDR:** `cpu@0..3` (`reg = <0 0..3>`) y `cpu@100..103` (`reg = <0 0x100..0x103>`), `enable-method = "psci"` — **coincidencia exacta**.
- **PSCI:** `compatible = "arm,psci-1.0"`, `method = "smc"` — **coincidencia exacta**.
- **GICv3 (`interrupt-controller@f200000`):** `reg = <0 0xf200000 0 0x10000 0 0xf300000 0 0x100000>`, `redistributor-stride = <0 0x20000>`, `#redistributor-regions = <1>`, `interrupts = <1 9 4>` — **coincidencia exacta**.
- **ARM Generic Timer:** `compatible = "arm,armv8-timer"`, `interrupts = <1 1 0xf08 1 2 0xf08 1 3 0xf08 1 0 0xf08>` — **coincidencia exacta**.
- **Nodo `/memory`:** `memory { device_type = "memory"; reg = <0 0 0 0>; };` — formato exacto esperado por `UpdateDeviceTree` de ABL para inyectar los 3 bancos reales (`0x40000000/0x3DD00000`, `0x80000000/0x40000000`, `0xC0000000/0x80000000`).
- **Memoria reservada Qualcomm y Samsung (25 regiones):** todas las regiones críticas `no-map` (`hyp_mem@45700000`, `xbl_aop_mem@45e00000`, `sec_apps_mem@45fff000`, `smem_mem@46000000`, `cdsp_sec_mem@46200000`, `pil_modem_mem@49f00000`, `pil_video_mem@51400000`, `wlan_msa_mem@51900000`, `pil_cdsp_mem@51a00000`, `pil_adsp_mem@53800000`, `pil_ipa_fw/gsi/gpu`, `cont_splash@5c000000`, `dfps_data@5cf00000`, `removed_mem@60000000`, `sec_debug_mem@78100000`, `ss_plog_mem@78a00000`, `ramoops@78c00000`, `hdm_mem@9fb00000`, `rkp_mem@b0200000`, `tima_mem@b1c00000`, `kaslr_mem@b1fff000`, `uh_heap_mem@b2000000`, `modem_shared_mem@d0000000`) verificadas contra Stock `running.dts`.

---

## 3. Fase C — Informe de instrumentación y evidencia temprana

### 3.1 Opciones Kconfig y símbolos verificados en `Image` 6.6 (`CI-7.4 System.map` + `.config`)
- `CONFIG_PRINTK=y`, `CONFIG_PRINTK_TIME=y`, `CONFIG_CONSOLE_LOGLEVEL_DEFAULT=7` (más `printk.devkmsg=on ignore_loglevel` en cmdline).
- `CONFIG_SERIAL_EARLYCON=y`, `CONFIG_SERIAL_QCOM_GENI=y`, `CONFIG_SERIAL_QCOM_GENI_CONSOLE=y`, `qcom_geni_serial_earlycon_setup` presente (`0xffff800081cfc3c8`).
  - **Decisión de seguridad validada:** **NO** se activa `earlycon` en cmdline por defecto, para evitar un posible SError por acceso MMIO temprano a `0x4a90000` si XBL/ABL apaga el reloj de `qupv3_se4` en `Exit EBS`. En su lugar se usa `console=ttyMSM0,115200n8`, que se inicializa de forma segura tras habilitar relojes en `qcom_geni_serial`.
- `CONFIG_PSTORE=y`, `CONFIG_PSTORE_RAM=y`, `CONFIG_PSTORE_CONSOLE=y`, `CONFIG_PSTORE_PMSG=y`, `CONFIG_PSTORE_COMPRESS=y` (`ramoops_probe` en `0xffff800080487da8`, `pstore_register_pmsg` en `0xffff8000804872a8`, registrado en `postcore_initcall`).

### 3.2 Canales forenses y compatibilidad con recuperación desde 4.19.157

| Canal | Dirección física | Qué demuestra | ¿Sobrevive recuperación a 4.19? | Limitaciones conocidas |
| :--- | :--- | :--- | :---: | :--- |
| **1. Log persistente ABL/XBL (`sec_log`) + `reset_history`** | `0x78100000`–`0x789FFFFF` (`no-map` en DTB 6.6) | Hitos 1–4 (`Decompressing kernel`, `Apply Overlay`, `Update Device Tree`, `Exit EBS`) + estado TZ de `CPU0..7` (`[Running]` vs `[Power Collapsed]`) | **SÍ (probado en Misión 7.24)** | Linux 6.6 no implementa el driver propietario `sec_debug` de Samsung, por lo que los `printk` de 6.6 **no** aparecerán dentro de `/proc/last_kmsg` de Samsung (solo aparecerán los logs de ABL/XBL y el estado de CPUs en `reset_history`). |
| **2. Linux `ramoops` / `pstore`** | `0x78C00000`–`0x78CFFFFF` (`0x40000`×4: `record`, `console`, `ftrace`, `pmsg`) | Hitos 5–8: `console-ramoops-0` (reproduce todo el ring buffer `printk` desde `0.000000` al registrarse `pstore_console` en `postcore_initcall`), `dmesg-ramoops-*` (si panic), `pmsg-ramoops-0` (si `/init` escribe en `/dev/pmsg0`) | **SÍ (geometría idéntica y `CONFIG_PSTORE_{RAM,CONSOLE,PMSG}=y` verificados en `a23_eur_open_defconfig` 4.19)** | Solo se escribe si Linux 6.6 llega al menos a `postcore_initcall(ramoops_init)`. Si el fallo ocurre antes (p. ej. en `head.S`, `setup_arch` o `init_IRQ`), `ramoops` estará vacío y dependeremos del estado de `CPU0..7` y ESR/FAR en `reset_history` (TZ). Un corte total de energía (hard power-off) borra la RAM; un warm reset/watchdog la preserva. |
| **3. Gadget USB ACM en vivo (`initramfs-khaje-diag-v2`)** | DWC3 `0x4e00000` (`1d6b:0104`) | Hitos 9–10: enumeración USB en vivo (`"KhajeCore6.6"`) + consola/diagnóstico desde userspace `/init` | **En vivo durante ejecución de 6.6** | Requiere que `gcc-sm6225`, `rpmcc`, `qcom-usb-hs-phy`, `dwc3-qcom` y `/init` inicialicen correctamente. |

---

## 4. Distinción explícita: hechos comprobados, hipótesis y requisitos pendientes

- **Hechos comprobados:**
  1. `dtbo-control-e3-g.img` supera físicamente ABL hasta `Exit EBS` y ejecución de kernel (Misión 7.24).
  2. `boot-e4-linux-6.6.img` cumple la cabecera ARM64, no solapa con DTB/ramdisk/`hyp_mem`, y su DTB nativo `72,974` B + `dtbo-control-e3-g.img` pasa `libufdt 780c3b0f` + UBSan con **`+3,870` B de margen** y 0 diff DTS.
  3. `Image` 6.6 incluye `ramoops_probe`, `pstore_console`, `pstore_register_pmsg`, `dwc3_qcom_probe` y `qcom_geni_serial`.
  4. `ramoops@78c00000` (`0x40000`×4) es idéntico en Linux 6.6 y Stock 4.19.157 (`CONFIG_PSTORE_{RAM,CONSOLE,PMSG}=y`).
- **Hipótesis a verificar físicamente en Fase E:**
  1. Que `LinuxLoader.efi` descomprima `Image.gz` 6.6 (`14.6 MiB` → `44.07 MiB`), aplique `dtbo-control-e3-g.img` sobre el DTB nativo 6.6 (`72,974` B) y transfiera el control en `0x40080000`.
  2. Que `head.S` (`CONFIG_RELOCATABLE=y`) + `setup_arch` + `GICv3` + `PSCI` + `ramoops_probe()` alcancen al menos `postcore_initcall` dejando evidencia inequívoca en `console-ramoops-0` / `dmesg-ramoops-*` (y potencialmente `pmsg-ramoops-0` / USB `1d6b:0104`).
- **Requisito pendiente antes de ejecutar Fase E:**
  1. Reconectar el `SM-A235M` por USB al host (actualmente desconectado en `lsusb`) para hacer la captura rápida pre-flasheo en vivo (`adb`, `RWC`, hashes `boot`/`dtbo`) e ingresar a Modo Download.
  2. Autorización explícita del usuario para flashear exclusivamente `BOOT` = `boot-e4-linux-6.6.img` y `DTBO` = `dtbo-control-e3-g.img`.

---

## 5. Artefactos y SHA256 (Misión 7.25 — Preparación E4)

Directorio: `/home/denissierra/KhajeCore-A23/first-boot/mission-7.25/` (verificado con `sha256sum -c MISSION_7_25_SHA256SUMS.txt`):
- `candidate/boot-e4-linux-6.6.img`: `837de6067be70be39f389ad03646d46da33ad5845be2859127d8c9193efdd82f` (`14,712,832` B)
- `candidate/dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` (`4,096` B)
- `candidate/boot-e4-header.txt`, `candidate/e4-package-manifest.json`, `offline-sim/merged-780c3b0f.dtb`, `E4_PREFLIGHT_REPORT.md` y este informe registrados íntegramente en `MISSION_7_25_SHA256SUMS.txt`.
