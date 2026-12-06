# Informe del Candidato E5 Minimal Hardware Bring-up (Stage 0) y Preflight Offline

**Misión:** 7.26 — E5: SM6225 Hardware Bring-up  
**Estado:** **PASS OFFLINE + PASS FÍSICO CONTROLADO (USERSPACE LINUX 6.6.163 + USB ACM `/dev/ttyACM0` + ESTABILIDAD >5 MINUTOS VERIFICADA)**  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, ADB `R58T43LK9LJ`)

> [!IMPORTANT]
> Las Secciones 1–5 documentan la preparación y validación offline previas al flasheo. La **Sección 6** documenta la ejecución física autorizada del 2026-12-06 UTC y la evidencia directa capturada sobre el dispositivo real.

---

## 1. Candidato E5 — Composición y procedencia verificada

Se ha preservado **sin recompilar** el mismo `Image.gz` (`6.6.163-00026-gd9399bbfbb82`), el mismo `initramfs-khaje-diag-v2.cpio.gz` y el mismo `dtbo-control-e3-g.img` validados físicamente en las misiones 7.24 y 7.25, sustituyendo exclusivamente el DTB integrado por el nuevo [`sm6225-samsung-a235m-e5-minimal-symbols.dtb`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/sm6225-samsung-a235m-e5-minimal-symbols.dtb) y añadiendo instrumentación segura en `cmdline`.

| Artefacto | Tamaño (bytes) | SHA256 | Procedencia |
|---|---|---|---|
| [`boot-e5-minimal-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/boot-e5-minimal-linux-6.6.img) | `14 712 832` | `661474773b824714b1891ffe24f3b4a4c283655a77283d0e119d3770a9161b50` | Empaquetado Android Boot Header v2 (`mkbootimg`) |
| [`dtbo-control-e3-g.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/dtbo-control-e3-g.img) | `4 096` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | Idéntico byte-a-byte al DTBO E3-G validado físicamente (M7.24 & M7.25) |
| [`unpacked/kernel`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/unpacked/kernel) (`Image.gz`) | `14 630 379` | `f70b1aa6306e8405a651bc252e0d4a4c32e8ebbf22e36270eb54896c0f76c74f` | Idéntico byte-a-byte a E4 (`cmp` PASS) |
| [`unpacked/ramdisk`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/unpacked/ramdisk) (`initramfs-khaje-diag-v2`) | `3 563` | `dd5c8d20816fb99be675e1c264015403d00cc5d43d7b89c80ec065b912b5fa3f` | Idéntico byte-a-byte a E4 (`cmp` PASS) |
| [`sm6225-samsung-a235m-e5-minimal-symbols.dtb`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/sm6225-samsung-a235m-e5-minimal-symbols.dtb) | `72 571` | `c8339af96cc78292f9346159975a487a60615980378d197878af769420ac15f2` | Compilado con `dtc -@` desde [`ddd50f15e`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-e5-minimal.dts) |

### Cabecera Android Boot Image v2 ([`boot-e5-header.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/boot-e5-header.txt))
- `header_version = 2`, `page_size = 4096`, `board = SRPUL29A015`, `os_version = 11.0.0`, `os_patch_level = 2026-02`
- `kernel_offset = 0x00008000`, `ramdisk_offset = 0x02000000`, `tags_offset = 0x01e00000`, `dtb_offset = 0x01f00000`
- `cmdline`:
  ```text
  console=ttyMSM0,115200n8 initcall_debug clk_ignore_unused pd_ignore_unused printk.devkmsg=on ignore_loglevel androidboot.hardware=qcom androidboot.usbcontroller=4e00000.dwc3 swiotlb=2048
  ```

---

## 2. Validación offline completa de ABL / `libufdt` (4 motores)

Ejecutado sobre [`candidate/unpacked/dtb`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/unpacked/dtb) (`72 571` B) + `Entry[1]` de `dtbo-control-e3-g.img` (`3 896` B):

| Motor de validación | Resultado | `out_fdt_size` | `used` | Margen (`slack`) | Diff DTS vs base |
|---|---|---|---|---|---|
| `libufdt 780c3b0f + libfdt 4.19` (`repro_harness_ubsan_mem`) | **PASS (`RC=0`)** | `76 467` B | `72 597` B | **`+3 870` B** | **0 líneas** |
| `libufdt 780c3b0f + libfdt 4.19` (`repro_harness_o0`) | **PASS (`RC=0`)** | `76 467` B | `72 597` B | **`+3 870` B** | **0 líneas** |
| `libufdt 780c3b0f + libfdt 4.19` (`repro_harness_dbg`) | **PASS (`RC=0`)** | `76 467` B | `72 597` B | **`+3 870` B** | **0 líneas** |
| Android 12 `libufdt` (`ufdt_overlay_test_app`) | **PASS (`0.81 ms`)** | `76 467` B | — | — | **0 líneas** |
| Android 15 `libufdt` (`ufdt_overlay_test_app_15`) | **PASS (`0.76 ms`)** | `76 467` B | — | — | **0 líneas** |
| Upstream `fdtoverlay` (`libfdt`) | **PASS (`RC=0`)** | `72 571` B | — | — | **0 líneas** |

Propiedades de selección ABL y correcciones verificadas dentro del DTB fusionado ([`merged-780c3b0f.dts`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/offline-sim/merged-780c3b0f.dts)):
- `model = "Samsung Galaxy A23 4G (SM-A235M, rev09, E5-minimal)";`
- `qcom,msm-id = <0x206 0x10000>;`
- `qcom,board-id = <0x10022 0x09>;`
- `gpio-reserved-ranges = <0x0e 0x04>;` (`<14 4>`) en `/soc@0/pinctrl@500000`
- `clock-names = "ref", "cfg_ahb";` en `/soc@0/phy@1613000`
- `vreg_l12a`: `regulator-min-microvolt = <0x1a0040>` (`1 704 000 uV`)
- `vreg_l15a`: `regulator-min-microvolt = <0x2e8a10>` (`3 050 000 uV`)
- Total nodos `compatible` habilitados: **44** (reducido desde **80** en E4).

---

## 3. Contrato ARM64 y riesgo residual registrado

- Mapa físico de carga en ABL (idéntico a E4 validado físicamente): Kernel `0x40080000..0x42B2FFFF` (`44 071 424` B descomprimidos, `image_size=0x2ab0000`, `text_offset=0`, `flags=0xa`), brecha de `40.80 MiB`, DTB `0x453FD000..0x455FCFFF` (`76 467` B fusionado << `2 MiB`), Ramdisk `0x455FE000..0x455FFFFF` (`3 563` B), brecha de `1.00 MiB` bajo `hyp_mem@0x45700000`. **Cero solapamientos.**
- **Riesgo residual registrado:** La alineación física de `Image` en `0x40080000` con `text_offset=0` continúa abierta respecto al contrato estricto ARM64 (`2 MiB + text_offset`). `CONFIG_RELOCATABLE=y` no se considera prueba formal de cumplimiento, aunque E4 ya demostró empíricamente superar `head.S`, MMU y SMP (8/8 núcleos) en 5/5 arranques físicos.

---

## 4. Evaluación de instrumentación y observabilidad (Fase E)

| Canal | Estado en E5 | Viabilidad física real y limitaciones |
|---|---|---|
| **Gadget USB ACM (`1d6b:0104`, `"KhajeCore6.6"`, `/dev/ttyACM*`)** | **ACTIVO (canal primario)** | `initramfs-khaje-diag-v2` configura ConfigFS `acm.usb0` sobre `4e00000.usb` (`dwc3`) y emite `KHAJE_CORE_FIRST_BOOT=OK`, `UNAME`, `DT_MODEL`, `UPTIME`, `CPU_COUNT`, `MEMINFO`, `STAGES`, `DEVS`, `USB_UDC`. Proporciona **evidencia directa de ejecución de userspace** en tiempo real. |
| **`initcall_debug`** | **ACTIVO en bootargs** | `initcall_debug` (`0xffff800082a0f028`) y `CONFIG_KALLSYMS_ALL=y` están compilados en `Image` E4. Registra cada initcall en `dmesg` y en el buffer `ramoops` console. |
| **`ramoops@78c00000` (`pstore`)** | **ACTIVO (`0x40000` × 4)** | Sobrevive reinicios en caliente dentro del mismo kernel, pero **no sobrevive `Hard Reset at XBL` + Download Mode** al restaurar Stock 4.19 (probado experimentalmente en M7.24 E3-G y M7.25 E4). Su ausencia tras restauración no demuestra ausencia de ejecución. |
| **Consola serie UART4 (`4a90000`)** | **DESHABILITADA en Stage 0** | Clocks y registros verificados (`GCC_QUPV3_WRAP0_S4_CLK`, `SPI 331`, `gpio12/13`), pero Samsung ABL reescribe `console=null` y el equipo sellado no tiene cable UART conectado. |
| **Qualcomm EUD (`1610000`)** | **NO HABILITADO** | Presente en Stock DT con `qcom,secure-eud-en` (requiere autorización TZ/SCM bajo `Secure Boot: On`) y `Image` E4 no incluye driver earlycon EUD. Sin escrituras MMIO especulativas. |
| **Marcadores en direcciones arbitrarias** | **PROHIBIDO / NO USADO** | No se escribe en ninguna dirección física inventada ni no validada. |

---

## 5. Preflight del dispositivo y procedimiento de recuperación

- **Dispositivo operativo:** `SM-A235M` (`R58T43LK9LJ`) en línea vía ADB USB, ejecutando `4.19.157-perf`.
- **Particiones activas verificadas byte-a-byte contra respaldos originales:**
  - `BOOT` (`/dev/block/by-name/boot` == `backup-live-2026-12-04/boot.img`): `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (PASS)
  - `DTBO` (`/dev/block/by-name/dtbo` == `backup-live-2026-12-04/dtbo.img`): `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (PASS)
- **Tamaños:** `boot-e5-minimal-linux-6.6.img` (`14.03 MiB` << `96 MiB` partición `BOOT`), `dtbo-control-e3-g.img` (`4 KiB` << `24 MiB` partición `DTBO`).
- **Herramienta de flasheo y recuperación:** `heimdall v2.2.2` disponible en `/usr/bin/heimdall`.
- **Comando de flasheo E5 (SOLO tras autorización explícita):**
  ```bash
  heimdall flash --BOOT boot-e5-minimal-linux-6.6.img --DTBO dtbo-control-e3-g.img
  ```
- **Comando de recuperación inmediata (si falla):**
  ```bash
  heimdall flash --BOOT backup-live-2026-12-04/boot.img --DTBO backup-live-2026-12-04/dtbo.img
  ```
- **Ventana de observación propuesta tras flasheo autorizado:** 60–90 s monitorizando eventos USB (`1d6b:0104`), `/dev/ttyACM*`, captura serie ACM y estabilidad sin reinicios/watchdog. Si hay bootloop, detener tras 1–2 ciclos, restaurar exclusivamente `BOOT` y `DTBO` originales y extraer inmediatamente `reset_history`, `reset_klog`, `last_kmsg` y `pstore`.

---

## 6. Resultados de la prueba física controlada de E5 (2026-12-06 UTC)

### 6.1 Preflight vivo y flasheo autorizado
- Hashes verificados antes de flashear ([`hashes-pre.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/preflight-live/hashes-pre.txt)):
  - `BOOT` candidato: `661474773b824714b1891ffe24f3b4a4c283655a77283d0e119d3770a9161b50` (coincidencia exacta)
  - `DTBO` candidato: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` (coincidencia exacta)
  - Respaldos `4.19.157` verificados intactos: `boot.img` (`fdf58351...`), `dtbo.img` (`9d490f7e...`)
- Flasheo exclusivo `BOOT` + `DTBO` vía Heimdall (`04:38:29Z` → `04:38:35Z`, `rc=0`, [`heimdall-flash-e5.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/heimdall-flash-e5.log)). Ninguna otra partición fue modificada.

### 6.2 Evidencia física de arranque y userspace Linux 6.6
- **Enumeración USB ACM a los +11 s (`2026-12-06T04:38:46Z`)** ([`host-kernel-journal-e5.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/host-kernel-journal-e5.log), [`e5-lsusb-v-1d6b-0104.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/e5-lsusb-v-1d6b-0104.txt)):
  - `Bus 003 Device 075: ID 1d6b:0104 Linux Foundation Multifunction Composite Gadget` (High Speed `480 Mbps`, `bcdUSB 2.01`, `bcdDevice 6.06`)
  - `iManufacturer = KhajeCore6.6`, `iProduct = SM-A235M FirstBoot Diag`, `iSerial = KHAJE66DIAG`
  - Enlazado a `/dev/ttyACM0` (`cdc_acm 3-3:1.0`)
- **Captura directa desde `/dev/ttyACM0`** ([`e5-ttyACM-capture.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/e5-ttyACM-capture.log), 16 tramas completas de 493 B recibidas cada `5.0 s`, `7 888` B totales):
  - `KHAJE_CORE_FIRST_BOOT=OK`
  - `UNAME=Linux 6.6.163-00026-gd9399bbfbb82 aarch64`
  - `DT_MODEL=Samsung Galaxy A23 4G (SM-A235M, rev09)` *(confirma aplicación real por ABL de `dtbo-control-e3-g.img` Entry[1])*
  - `UPTIME=0.77 5.29` · `CPU_COUNT=8`
  - `MEMINFO=MemTotal: 3536752 kB | MemFree: 3506448 kB | MemAvailable: 3436768 kB`
  - `ELF_RW_CHECK: data=1 bss_zero=1`
  - `STAGES: devtmpfs=0 dev_tmpfs=0 proc=0 sysfs=0 configfs=0 pstore=0`
  - `DEVS: kmsg=1 console=0 pmsg0=1 ttyGS0=1`
  - `USB_UDC=4e00000.usb (ACM_BOUND)`

### 6.3 Estabilidad inicial de 5 minutos y estado final del dispositivo
- Ventana verificada: `2026-12-06T04:38:46Z` → `2026-12-06T04:44:28Z` (**342 s = 5 min 42 s continuos**).
- Resultado: **`Bus 003 Device 075` ininterrumpido**, **0 desconexiones**, **0 reinicios**, **0 errores de watchdog**, **16/16 tramas ACM intactas** ([`E5_USB_STABILITY.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/E5_USB_STABILITY.log), [`host-kernel-journal-e5-post5min.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/host-kernel-journal-e5-post5min.log)).
- Estado preservado: El dispositivo **permanece activo en Linux 6.6** sin restaurar Stock 4.19. Se señala que `initramfs-khaje-diag-v2` es solo baliza de telemetría (sin shell interactivo) y que este éxito multi-variable **no demuestra todavía de forma aislada** que TLMM GPIO 14 haya sido el único factor de los fallos de E4.
