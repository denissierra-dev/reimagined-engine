# E8_DU_STABLE_BOOT_READINESS — Validación Offline y Lista de Verificación Pre-Flasheo

- **Fecha:** 2026-12-06
- **Candidato:** `E8-DU-STABLE` (`boot-e8-du-stable-linux-6.6.img` + `dtbo-control-e3-g.img`)
- **Estado del dispositivo físico:** Intacto en Stock `4.19.157-perf` (`sys.boot_completed=1`, `BOOT`/`DTBO`/`6/6` GPT verificados vía KernelSU). **Ningún flasheo ejecutado.**

---

## 1. Artefactos empaquetados y verificados bit-a-bit

| Artefacto | Tamaño | SHA-256 | Verificación `unpack_bootimg` |
|---|---:|---|---|
| `boot-e8-du-stable-linux-6.6.img` | `15 372 288 B` | `d3f1e6a37dc10429b54c7e0b67417a73b2d16d5e02bec67cc8ed380c6b124829` | Header v2, `pagesize=4096`, `os_version=14.0.0`, `os_patch_level=2024-03`, `board=SRPUL29A015` |
| `Image.gz` (`6.6.163-00050-gaf82a779478f`) | `15 262 717 B` | `23388d05541749a3c769b898a2fb379e2c0aaa536eb01e189e3ed872a015e354` | **EXACT MATCH** |
| `initramfs-e6-drm-diag3.cpio.gz` | `25 534 B` | `b0bb12f47dbc959abda755ef5c54db53cd95f496c281a2843fe08a8328f7be8b` | **EXACT MATCH** (`6/6` comandos verificados en `/init`) |
| `sm6225-samsung-a235m-e8-du-stable-symbols.dtb` | `80 120 B` | `c4d4a651b51e482aa3cbcb787469e5eb524481bb7399ac2cd8cc56ee3c12f0c9` | **EXACT MATCH** |
| `dtbo-control-e3-g.img` | — | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | Intacto (referencia `E3-G`) |

---

## 2. Validaciones offline completadas

| Prueba offline | Resultado |
|---|---|
| `dtc` compilación de `sm6225-samsung-a235m-e8-du-stable.dts` (diff exacto de 5 líneas sobre `DIAG7`) | **PASS** |
| `fdtoverlay` (`E8-DU-STABLE DTB` + `e3-g-overlay.dtbo`) | **PASS** |
| `libufdt` Android 12 (`ufdt_overlay_test_app`, `0.001157 s`) | **PASS** |
| `libufdt` Android 15 (`ufdt_overlay_test_app_15`, `0.001378 s`) | **PASS** |
| `unpack_bootimg` + verificación SHA-256 3/3 (`kernel`, `ramdisk`, `dtb`) | **PASS** |
| Verificación binaria de los 6 comandos en `/init` (`drm_info`, `drm_pattern`, `drm_penguin`, `bl_set`, `ufs_ro_info`, `ufs_ro_verify`) | **PASS (`6/6`)** |
| Auditoría `L4A`/`L18A` y balance de referencias PHY (`SHARED_REGULATOR_AUDIT.md`) | **PASS** |
| Auditoría SMMU (`0x100`, `0x420/0x421`, `0xf6`, `0xe3`, `0x120`), Interconnect SM6225 y `reserved-memory` (`25` regiones, `0` solapamientos) | **PASS** |
| Verificación de subsistemas deshabilitados (`gpu@5900000`, `remoteproc@6080000`, `bluetooth`, ICE) | **PASS** |
| Preservación intacta de `E8-U5-RO`, `E8-D-DRM-DIAG1..DIAG7` y backups Stock `4.19.157` | **PASS** |

---

## 3. Veredicto de preparación

**`E8-DU-STABLE-BOOT-READINESS = GO (CONDICIONADO A AUTORIZACIÓN EXPRESA DE FLASHEO)`**
