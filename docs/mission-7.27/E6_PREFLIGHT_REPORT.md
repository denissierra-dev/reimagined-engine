# Informe de Preflight y Validación Offline — Candidato E6 (`boot-e6-diag-linux-6.6.img`)

**Misión:** 7.27 — E6: Interactive Diagnostic Environment  
**Estado:** **PASS OFFLINE COMPLETO — PENDIENTE DE AUTORIZACIÓN EXPLÍCITA PARA FLASHEO FÍSICO DE E6**  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)

> [!IMPORTANT]
> Todos los resultados de este informe corresponden a **validación offline**. No se ha reiniciado ni flasheado el dispositivo; **E5 permanece ejecutándose activamente** durante la monitorización extendida (Fase A).

---

## 1. Composición del candidato E6 y preservación exacta de E5

E6 modifica **exclusivamente** el archivo `ramdisk` (`initramfs-khaje-diag-e6.cpio.gz`). El `Image.gz`, el DTB E5 Minimal, el DTBO E3-G y todos los parámetros de la cabecera Android Boot Image v2 permanecen **idénticos byte-a-byte** a la referencia funcional E5:

| Componente | Archivo E6 | Tamaño (B) | SHA256 | Comparación vs E5 (`cmp`) |
|---|---|---:|---|---|
| **BOOT candidato E6** | [`boot-e6-diag-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/boot-e6-diag-linux-6.6.img) | `14 725 120` | `b3fc0deb1ba151d17b80beef98a394fc434821bc785e66bc5528869b4f3bb9fe` | Nuevo candidato (`+12 288 B` = +3 páginas) |
| **DTBO (sin cambios)** | [`dtbo-control-e3-g.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/dtbo-control-e3-g.img) | `4 096` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | **IDÉNTICO (`cmp` PASS)** |
| **Kernel `Image.gz`** | [`unpacked/kernel`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/unpacked/kernel) | `14 630 379` | `f70b1aa6306e8405a651bc252e0d4a4c32e8ebbf22e36270eb54896c0f76c74f` | **IDÉNTICO (`cmp` PASS)** |
| **DTB E5 Minimal** | [`unpacked/dtb`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/unpacked/dtb) | `72 571` | `c8339af96cc78292f9346159975a487a60615980378d197878af769420ac15f2` | **IDÉNTICO (`cmp` PASS)** |
| **Initramfs E6** | [`initramfs-khaje-diag-e6.cpio.gz`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/initramfs-khaje-diag-e6.cpio.gz) | `14 597` | `00c207b938fa54cd4a6d9bf612d009df98ccbd700fed82f7fd8dc77019feffc6` | Único cambio (`3 563 B` → `14 597 B`) |

### Diff completo de cabecera `unpack_bootimg` (E5 vs E6)
```diff
--- boot-e5-header.txt
+++ boot-e6-header.txt
@@ -1,7 +1,7 @@
 boot magic: ANDROID!
 kernel_size: 14630379
 kernel load address: 0x00008000
-ramdisk size: 3563
+ramdisk size: 14597
 ramdisk load address: 0x02000000
```
Todos los demás campos (`header_version=2`, `page_size=4096`, `board=SRPUL29A015`, `os_version=11.0.0`, `os_patch_level=2026-02`, `kernel/ramdisk/tags/dtb` offsets y `cmdline` íntegro) son **100 % idénticos**.

---

## 2. Validación offline del initramfs y ELF ARM64 (Fase F)

| Verificación | Resultado | Evidencia |
|---|---|---|
| **Tipo y arquitectura ELF** | **PASS** | `ELF 64-bit LSB executable, ARM aarch64, version 1 (SYSV), statically linked, stripped`, `ET_EXEC`, entry `0x400190` (`_start`), `GNU_STACK RW` (pila no ejecutable) ([`elf-inspection.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/elf-inspection.txt)) |
| **Dependencias dinámicas** | **PASS** | `No hay sección dinámica en este fichero` (`0` `PT_INTERP`, `0` `DT_NEEDED`, `0` relocalizaciones) ([`elf-dynamic-check.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/elf-dynamic-check.txt)) |
| **Layout de segmentos (`PT_LOAD`)** | **PASS** | `LOAD 00`: `0x400000` (`27 248 B` `R E`); `LOAD 01`: `0x41ffe8` (`4 B` en fichero `.data`, `290 208 B` en RAM `.data+.bss` `RW`, cero coste en `cpio.gz`) |
| **Auditoría de syscalls (`svc #0`)** | **PASS** | `46/46` llamadas verificadas sobre 19 syscalls permitidas; `0` `socket`/`reboot`/`init_module`/`mmap`/`execve` ([`syscall-audit.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/syscall-audit.txt)) |
| **Estructura CPIO y permisos** | **PASS** | `131 bloques` `newc`, propietario `root:root (0:0)`, `/init` `-rwxr-xr-x 66 216 B`, directorios `/dev`, `/proc`, `/sys` `drwxr-xr-x` ([`cpio-contents.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/cpio-contents.txt)) |
| **Reproducibilidad bit-a-bit** | **PASS** | 2 compilaciones limpias independientes produjeron idéntico SHA256 de `/init` (`7cb6fb7f...`) y de `initramfs-khaje-diag-e6.cpio.gz` (`00c207b9...`) |
| **Pruebas funcionales y de seguridad** | **PASS** | `49/49 PASS` (`0 FAIL`) ejecutando los módulos reales `security.c` + `diag_core.c` sobre jerarquía simulada `/proc`+`/sys`+`debugfs`+`pstore`+`dmesg` |

---

## 3. Verificación de límites físicos de ramdisk en ABL y compatibilidad `libufdt`

No se asumió que el nuevo ramdisk encaja automáticamente; se recalcularon explícitamente las cotas físicas reales de Samsung ABL ([`abl-memory-layout-e6.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/offline-validation/abl-memory-layout-e6.txt)):

| Región física (Base DRAM `0x40000000`) | Dirección / Rango | Tamaño usado / asignado | Margen / Evaluación |
|---|---|---:|---|
| **Partición `BOOT` (UFS PIT)** | `BOOT` id 26 (`96 MiB`) | `14 725 120 B` (`14.04 MiB`) | **14.63 % usado** (`+81.96 MiB` libres) |
| **Kernel `Image` + BSS** | `0x40080000 .. 0x42B2FFFF` | `42.69 MiB` (`image_size=0x2ab0000`) | Idéntico a E4/E5; **riesgo residual `0x40080000`/`text_offset=0` registrado** |
| **Brecha libre Kernel → DTB** | `0x42B30000 .. 0x453F9FFF` | `42 770 432 B` (`40.79 MiB`) | **0 solapamientos** |
| **Ventana DTB fusionado (`2 MiB`)** | `0x453FA000 .. 0x455F9FFF` | `76 467 B` usados en `2.00 MiB` | `3.65 %` usado |
| **Ramdisk E6 (`initramfs.cpio.gz`)** | `0x455FB000 .. 0x455FFFFF` | `14 597 B` (`14.25 KiB`) en `20 480 B` | **55.5× menor que Stock 4.19 (`810 683 B`)**, solo `+11 034 B` sobre E5 |
| **Brecha ABL ceiling → `hyp_mem`** | `0x45600000 .. 0x456FFFFF` | `1 048 576 B` (`1.00 MiB`) | **0 solapamientos** con `hyp_mem@0x45700000` ni las 25 regiones `reserved-memory` |

### Revalidación offline ABL / `libufdt` (4 motores sobre el DTB desempaquetado de E6)
- `libufdt 780c3b0f + libfdt 4.19` (`repro_harness_ubsan_mem`, `o0`, `dbg`): **PASS (`RC=0`)**, `out_fdt_size=76 467 B`, `used=72 597 B`, **margen `+3 870 B`**, `0` líneas de diff DTS.
- Android 12 `libufdt` (`ufdt_overlay_test_app`, `1.24 ms`): **PASS**, `0` líneas de diff DTS.
- Android 15 `libufdt` (`ufdt_overlay_test_app_15`, `1.17 ms`): **PASS**, `0` líneas de diff DTS.
- Upstream `fdtoverlay`: **PASS**, `0` líneas de diff DTS.

---

## 4. Procedimiento de flasheo (solo tras autorización) y recuperación inmediata

- **Particiones autorizadas exclusivamente:** `BOOT` (y `DTBO` E3-G sin cambios, aunque ya está flasheado en el dispositivo):
  ```bash
  heimdall flash --BOOT /home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/boot-e6-diag-linux-6.6.img \
                 --DTBO /home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/dtbo-control-e3-g.img
  ```
- **Recuperación inmediata a referencia estable E5 Linux 6.6:**
  ```bash
  heimdall flash --BOOT /home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/boot-e5-minimal-linux-6.6.img \
                 --DTBO /home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/dtbo-control-e3-g.img
  ```
- **Recuperación completa a Stock Android 4.19.157:**
  ```bash
  heimdall flash --BOOT /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img \
                 --DTBO /home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img
  ```
- **Nota de acceso TTY en el host Fedora:** Al enumerar E6 (`/dev/ttyACM0` telemetría + `/dev/ttyACM1` shell interactivo), el host creará ambos nodos con `root:dialout 0660`, requiriendo `sudo chmod 666 /dev/ttyACM0 /dev/ttyACM1` (o pertenecer al grupo `dialout`) para leer y conversar desde usuario normal.
