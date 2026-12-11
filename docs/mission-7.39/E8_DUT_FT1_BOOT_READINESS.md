# E8_DUT_FT1_BOOT_READINESS — Validación Offline y Lista de Verificación Pre-Flasheo

- **Fecha:** 2026-12-10
- **Candidato:** `E8-DUT-FT1` (`boot-e8-dut-ft1-nofw-linux-6.6.img` + script de staging privado `stage_private_fw_initramfs.sh` + `dtbo-control-e3-g.img`)
- **Kernel compilado en GitHub Actions (`W=1`):** `6.6.163-00055-g68b2673f4f0e` (CI run `48714636088`, rama `ci/a235m-e8-mission-7.39`, commit CI `e6da926`, árbol Git `5893903ae33b7c20fbd18a6d39040d87098374f5`, `0` warnings `W=1` en OpenTouch/OpenDisplay)
- **Estado del dispositivo físico:** No conectado por USB durante esta fase de preparación offline. **Ningún flasheo ni reinicio ejecutado.**

---

## 1. Artefactos empaquetados y verificados bit-a-bit (sin blob propietario)

| Artefacto | Tamaño | SHA-256 | Verificación `unpack_bootimg` |
|---|---:|---|---|
| `boot-e8-dut-ft1-nofw-linux-6.6.img` | `15 388 672 B` | `bf5c4fc115b5edc02c7af3681f74780776af3f687afae22c2fefd85acf42f34e` | Header v2, `pagesize=4096`, `os_version=14.0.0`, `os_patch_level=2024-03`, `board=SRPUL29A015`, `hdr_sz=1660` |
| `Image.gz` (`6.6.163-00055-g68b2673f4f0e`) | `15 268 115 B` | `355dc21c7a592f4eefbae8d44b7c6c7c59f93854f9154801eac624259d4c4918` | **EXACT MATCH** (`7/7` símbolos OpenTouch/notifier en `System.map`) |
| `initramfs-e6-drm-touch-diag4-nofw.cpio.gz` | `32 130 B` | `ebe9c70c9f9216029d165dff82406e4c455a5669a0665e929ccda30e54d9ed0d` | **EXACT MATCH** (`9/9` comandos allowlisted en `/init`, `62/62` tests host PASS) |
| `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` | `81 280 B` | `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6` | **EXACT MATCH** |
| `dtbo-control-e3-g.img` | `4 096 B` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | Intacto (referencia congelada `E3-G`) |

---

## 2. Validaciones offline completadas

| Prueba offline | Resultado |
|---|---|
| Reconstrucción exacta de 55 parches (`0001`–`0055`) sobre `v6.6.163` (`EXPECTED_TREE = 5893903a...`) | **PASS** |
| Auditoría Kconfig (`50` built-in `=y`, `7` módulos `=m`, `4` deshabilitados ICE/crypto) | **PASS** |
| Compilación ARM64 completa `W=1` (`Image`, `Image.gz`, `1 130` módulos, `8` DTBs) en CI `48714636088` | **PASS (`0` warnings OpenTouch/Display)** |
| `nt36672c-core-test` (host, `-std=c11 -Wall -Wextra -Werror`, incluyendo binario local `nt36672_a23_csot.bin` + perfil `NT36672C` `hw_crc=2`) | **PASS** |
| `dt_binding_check` (`9/9` bindings `rc=0`, incluyendo `novatek,nt36672c-spi.yaml`) | **PASS (`0` errores/warnings)** |
| `dtbs_check` (`7/7` DTBs `rc=0`, `0` diagnósticos en `spi0`/`touchscreen@0`/`novatek,nt36672c-spi`) | **PASS** |
| `fdtoverlay` (`E8-DUT-FT1 DTB` + `e3-g-entry-1.dtbo` `3 896 B`) | **PASS** |
| `libufdt` Android 12 (`0.001671 s`) y Android 15 (`0.001432 s`) | **PASS** |
| Harness legado Samsung ABL (`repro_harness_dbg` + `repro_harness_ubsan_mem`) | **PASS (`out=85 176 B`, `used=81 306 B`, `slack = +3 870 B`)** |
| `unpack_bootimg` verificación 3/3 bit-a-bit (`kernel`, `ramdisk`, `dtb`) | **PASS** |
| Initramfs `E6-DRM-TOUCH-DIAG4` suite host (`62/62 PASS`) y `9/9` comandos en ELF AArch64 estático | **PASS** |
| Verificación dry-run de firmware local `nt36672_a23_csot.bin` (`139 264 B`, SHA-256 `3f5b36e3...`) | **PASS (sin copia sin `--authorized`)** |
| Preservación intacta de `E8-DU-STABLE`, `E8-D-DRM-DIAG7`, `E8-U5-RO` y backups Stock `4.19.157` | **PASS (`6/6` hashes exactos)** |
| Subsistemas deshabilitados (`i2c0`, `gpu@5900000`, `adreno_smmu@59a0000`, `gpucc`, `remoteproc@6080000`, BT, audio, ICE) | **PASS** |

---

## 3. Requisitos previos antes del primer flasheo físico (`FT1`–`FT12`)

1. Reconectar el teléfono `SM-A235M` por USB en Stock `4.19.157-perf` y reconfirmar ADB (`R58T43LK9LJ`), batería, hashes live de `/dev/block/by-name/{boot,dtbo}` y las 6 regiones GPT `sda–sdf` (y opcionalmente leer estado runtime de `spi0.0` vía KernelSU sin escrituras).
2. Autorización expresa del propietario para:
   - Ejecutar `./stage_private_fw_initramfs.sh --authorized` localmente en `/mnt/khaje-linux` para crear `private-staging/boot-e8-dut-ft1-private-linux-6.6.img` con `/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` (`3f5b36e3...`).
   - Flashear exclusivamente `--BOOT` (`boot-e8-dut-ft1-private-linux-6.6.img`) y `--DTBO` (`dtbo-control-e3-g.img`) vía Heimdall.

## 4. Veredicto de preparación

**`E8-DUT-FT1-BOOT-READINESS = GO (OFFLINE COMPLETADO; CONDICIONADO A AUTORIZACIÓN EXPRESA PARA STAGING PRIVADO Y PRUEBA FÍSICA FT1–FT12)`**
