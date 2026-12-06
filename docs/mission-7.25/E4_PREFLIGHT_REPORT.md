# Misión 7.25 — Informe de Preflight Final (E4: Linux 6.6 + DTBO E3-G)

**Fecha UTC:** `2026-12-06T02:56Z`  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, SM6225/Khaje, rev09)  
**Estado de flasheo:** **NO AUTORIZADO TODAVÍA (detenido al cierre de Fase D)**

---

## 1. Candidatos exactos preparados para Fase E

| Partición | Archivo | Tamaño (B) | Límite partición (B) | SHA256 |
| :--- | :--- | ---: | ---: | :--- |
| **`BOOT`** | `mission-7.25/candidate/boot-e4-linux-6.6.img` | `14,712,832` (14.03 MiB) | `100,663,296` (96 MiB) | `837de6067be70be39f389ad03646d46da33ad5845be2859127d8c9193efdd82f` |
| **`DTBO`** | `mission-7.25/candidate/dtbo-control-e3-g.img` | `4,096` (4 KiB) | `8,388,608` (8 MiB) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |

### Componentes desempaquetados verificados byte a byte (`unpack_bootimg` + `cmp`)
- **Kernel (`Image.gz`):** `14,630,379` B (`f70b1aa6532224cfd64ceb66f5bdb13855c7ad042619eb1ad718974713da0b73`), descomprime byte-idéntico a `Image` (`44,071,424` B), release `6.6.163-00026-gd9399bbfbb82` (build CI `983ba461d9faef031eb89d021e1e9079280a8b72`, commit kernel `d9399bbfbb82026e80c5455931ead90bf90c8ac3`, 1,138 módulos).
- **Ramdisk (`initramfs-khaje-diag-v2.cpio.gz`):** `3,563` B (`dd5c8d2077dfe855496e7abb724086faf6e3c0d9f5be960dff0663a9a30faac8`), `/init` estático ARM64 que monta `/proc`, `/sys`, `devtmpfs`, `configfs`, `/sys/fs/pstore`, emite marcadores a `/dev/kmsg` y `/dev/pmsg0`, y levanta gadget USB ACM (`1d6b:0104`, `"KhajeCore6.6"`).
- **DTB nativo Linux 6.6 (`sm6225-samsung-a235m-symbols.dtb`):** `72,974` B (`2b89b9c73676d5b7d2b5f31064233a584845723770c2199f56df44ad9e164020`), **con 265 símbolos en `/__symbols__`** (requisito de `ufdt_overlay_do_fixups` en ABL `0xd164d`), `/memory { reg = <0 0 0 0>; }` y 25 regiones `reserved-memory`.
- **DTBO (`dtbo-control-e3-g.img`):** `4,096` B, idéntico byte a byte al validado físicamente en Misión 7.24 (`Entry[1]` `dt_offset=200`, `dt_size=3896 == fdt_totalsize`, `internal_fdt_pad=3532`).
- **Cabecera BOOT:** Android boot header v2 (`pagesize=4096`, `os_version=11.0.0`, `os_patch_level=2026-02`, `board=SRPUL29A015`, `cmdline="console=ttyMSM0,115200n8 printk.devkmsg=on ignore_loglevel androidboot.hardware=qcom androidboot.usbcontroller=4e00000.dwc3 swiotlb=2048"`).

---

## 2. Lista de verificación Fase D (Preflight)

| # | Comprobación | Estado | Evidencia |
| :---: | :--- | :---: | :--- |
| 1 | Respaldos originales `BOOT` y `DTBO` (`backup-live-2026-12-04`) | **PASS** | `sha256sum -c SHA256SUMS` → **4/4 OK** (`boot.img` `fdf58351...`, `dtbo.img` `9d490f7e...`, `recovery.img`, `vbmeta.img`) |
| 2 | PIT y Heimdall | **PASS** | `heimdall v2.2.2` disponible; PIT verificado (`BOOT` id 26 / 96 MiB, `DTBO` id 34 / 8 MiB) |
| 3 | Tamaños de candidatos vs particiones | **PASS** | `BOOT` 14.03 MiB / 96 MiB (14.6 %); `DTBO` 4 KiB / 8 MiB (0.05 %); ambos alineados a 4096 B |
| 4 | Contrato ARM64 Image y ausencia de solapamientos en ABL | **PASS** | `magic = 0x644d5241`, `image_size = 0x2ab0000` (42.69 MiB < 48.26 MiB stock), `flags = 0xa`, `CONFIG_RELOCATABLE=y` maneja `0x40080000` (verificado en `arch/arm64/kernel/head.S:876`); **40.80 MiB libres** entre fin del kernel (`0x42b30000`) y `TagsAddr` (`0x453fd000`), y **1 MiB libre** bajo `hyp_mem@0x45700000` |
| 5 | Validación offline ABL/`libufdt 780c3b0f` + UBSan | **PASS** | `repro_harness_ubsan_mem` (`EXIT=0`) y `repro_harness_o0` (`EXIT=0`): `ABL out_fdt_size = 72,974 + 3,896 = 76,870`, `used = 73,000`, **`slack = +3,870` B**; Android 12/15 `libufdt` y `fdtoverlay` = `EXIT=0`, **0 líneas de diff DTS** |
| 6 | Instrumentación y compatibilidad de recuperación (`pstore`/`ramoops`) | **PASS** | `CONFIG_PRINTK=y`, `CONFIG_SERIAL_EARLYCON=y`, `CONFIG_PSTORE=y`, `CONFIG_PSTORE_RAM=y`, `CONFIG_PSTORE_CONSOLE=y`, `CONFIG_PSTORE_PMSG=y`; `ramoops@78c00000` (`0x100000`, `0x40000`×4) **idéntico** al de Stock 4.19 (`CONFIG_PSTORE_{RAM,CONSOLE,PMSG}=y`); `sec_debug_mem@78100000` (`0x900000`) protegido `no-map` |
| 7 | Estado operativo del dispositivo / USB / Download Mode | **PENDIENTE RECONEXIÓN USB** | Al cierre de Misión 7.24 el equipo quedó recuperado en Android 4.19.157 (`RWC=140`, particiones stock verificadas). Actualmente `lsusb` no detecta el teléfono por cable USB. **Antes de flashear en Fase E se reconectará por USB, se verificará ADB + `RWC` + hashes actuales y se ingresará a Modo Download (`04e8:685d`)** |
| 8 | Procedimiento de recuperación y monitorización USB | **LISTO** | `udevadm monitor` + cronología UTC + `heimdall flash --BOOT backup/boot.img --DTBO backup/dtbo.img` validado en Misiones 7.22 y 7.24 |

---

## 3. Comandos exactos preparados para Fase E (solo tras reconexión USB y autorización explícita)

- **Flasheo único autorizado (BOOT E4 Linux 6.6 + DTBO E3-G):**
  ```bash
  heimdall flash \
    --BOOT /home/denissierra/KhajeCore-A23/first-boot/mission-7.25/candidate/boot-e4-linux-6.6.img \
    --DTBO /home/denissierra/KhajeCore-A23/first-boot/mission-7.25/candidate/dtbo-control-e3-g.img
  ```
- **Recuperación exclusiva de BOOT y DTBO originales (si no arranca o tras captura):**
  ```bash
  heimdall flash \
    --BOOT /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img \
    --DTBO /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img
  ```
