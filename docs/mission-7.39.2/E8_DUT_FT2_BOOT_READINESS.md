# E8_DUT_FT2_BOOT_READINESS — Validación Offline y Lista de Verificación Pre-Flasheo

- **Estado:** **LISTO OFFLINE (`E8-DUT-FT2-OFFLINE-GO`) — PENDIENTE DE AUTORIZACIÓN EXPRESA PARA FLASHEO FÍSICO ÚNICO.**
- **Restricciones activas:** GPU (`gpu@5900000`), `adreno_smmu` (`iommu@59a0000`), `gpucc`, `i2c0`, Bluetooth, MPSS e ICE permanecen estrictamente deshabilitados. Firmware privado almacenado **exclusivamente en el host** (`/mnt/khaje-linux`), cero copias en Git/GitHub.

## 1. Artefactos Definitivos de `E8-DUT-FT2`

| Artefacto | Tamaño | SHA-256 | Ubicación |
|---|---:|---|---|
| **`boot-e8-dut-ft2-private-linux-6.6.img`** (privado local) | `15 462 400 B` | `c074046118c5dd835f6d9452d7b81c53f57a0fdf6e94e17ca8a82543207ff48b` | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.39.2/private-candidate/` |
| **`dtbo-control-e3-g.img`** (validado físicamente) | `4 096 B` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.23/e3-g-candidate/` |
| `Image.gz` (`6.6.163-00056-gbeac3603fd40`) | `15 272 346 B` | `adc87f668273bef020ad565b8fa14b2ec9f244a4c2f863867756a5b6f28bee74` | `mission-7.39.2/ci-artifacts/` |
| `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`E6-DRM-TOUCH-DIAG4.1`) | `99 616 B` | `3f62727c8e1ef80f9b3a364da9f51ef28477f64a46b099ebbe94ee5db9928ad2` | `mission-7.39.1/private-candidate/` |
| `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` | `81 280 B` | `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6` | `mission-7.39/candidates/` |
| `nt36672_a23_csot.bin` (incrustado en ramdisk privado) | `139 264 B` | `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` | solo lectura local |

## 2. Validaciones Offline Ejecutadas (`100 % PASS`)

| Comprobación | Resultado |
|---|---|
| `unpack_bootimg` (`kernel` + `ramdisk` + `dtb` `cmp -s`) | **3/3 EXACT MATCH** |
| SHA-256 de `/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` dentro del ramdisk desempaquetado | **EXACT MATCH (`3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`)** |
| `fdtoverlay` contra `e3-g-entry-1.dtbo` (`3 896 B`) | **PASS** |
| `libufdt` Android 12 (`ufdt_overlay_test_app`) | **PASS (`0.000723 s`)** |
| `libufdt` Android 15 (`ufdt_overlay_test_app_15`) | **PASS (`0.000862 s`)** |
| Samsung-legacy `repro_harness_dbg` y `repro_harness_ubsan_mem` | **PASS (`out=85 176 B`, `used=81 306 B`, `slack=+3 870 B`)** |
| Referencias congeladas (`E8-DU-STABLE`, `E8-D-DRM-DIAG7`, `E8-U5-RO`, `E8-DUT-FT1`, Stock `boot.img`/`dtbo.img`) | **9/9 EXACT MATCH** |

## 3. Criterios para la Prueba Física `E8-DUT-FT2` (Previa Autorización Expresa)

1. Confirmar `FT1–FT5` sin regresiones y **`FT6 PASS`**: log `NT36672C SRAM boot-ready: state=0xa* ver=0x12 ... abs_x=1080 abs_y=2408` + `NT36672C touch IRQ 89 enabled`.
2. Confirmar **`FT7–FT9`**: interrupciones reales en `msmgpio 34 Edge spi0.0`, `touch_info`, `touch_events`, y prueba visual interactiva **`touch_test`** realizada personalmente por el propietario (centro + 4 esquinas, deslizamientos H/V, figuras, 2/5/10 dedos, liberación limpia, 60 s sin toques fantasma e interacción con Tux).
3. Confirmar **`FT10–FT12`**: regulación de brillo + 90 Hz, **3 ciclos `panel_cycle 3`** verificando recarga automática del firmware en SRAM y eventos táctiles tras cada ciclo, **`120 s + 600 s`** de estabilidad conjunta con `ufs_ro_verify` y monitorización TSENS/SPI/IRQ/SMMU/DSI/UIC, y recuperación Stock `4.19.157-perf` verificada vía KernelSU.
