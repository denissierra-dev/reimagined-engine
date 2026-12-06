# Informe de Preparación de Arranque `E8-BASE2` y `E8-U2` — Misión 7.31.1

**Estado:** **`E8-BASE2` y `E8-U2` PASS OFFLINE (`4/4` motores `libufdt`)** — **No flasheados; esperando autorización expresa.**

| Candidato | Archivo BOOT (`14 966 784 B`) | SHA-256 BOOT | DTB `-symbols` | FDT fusionado (`+E3-G`) | Slack FDT | `4/4` motores `libufdt` |
|---|---|---|---|---:|---:|---|
| **`E8-BASE2`** | [`boot-e8-base2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-base2-linux-6.6.img) | `8243ff9fe30bd0ab7a21dedffbe1787134c949682a3ba599fbc659babe034de5` | `79 673 B` (`c9a94f3a...`) | `83 569 B` (`used=79 699 B`) | **`+3 870 B`** | **PASS (`0` diff DTS)** |
| **`E8-U2`** | [`boot-e8-u2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-u2-linux-6.6.img) | `f26a4684cdd3ec086086211d4dc532eaa030b3965aa4d29baedf7faece76c3d2` | `79 752 B` (`1e31d123...`) | `83 648 B` (`used=79 778 B`) | **`+3 870 B`** | **PASS (`0` diff DTS)** |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | — | — | — | Validado físicamente (M7.24–M7.31) |

- **Geometría ABL v2:** idéntica a `E7-TI` / `E8-BASE` / `E8-U` (`pagesize=4096`, `kernel_offset=0x8000`, `ramdisk_offset=0x2000000`, `dtb_offset=0x1f00000`, `board=SRPUL29A015`).
- **Initramfs:** `khaje-diag-e6-v1.0` idéntico byte-a-byte (Dual-ACM, `SECURITY=READ_ONLY_ALLOWLIST`, cero escrituras a UFS).
- **Aislamiento preservado:** ICE/crypto deshabilitados en Kconfig (`CONFIG_SCSI_UFS_CRYPTO` y `CONFIG_BLK_INLINE_ENCRYPTION` sin definir); `MDSS`, `Bluetooth` y `MPSS` en `disabled`; `25/25` regiones `reserved-memory` sin solapamientos; TLMM `gpio-reserved-ranges = <14 4>` intacto.
- **Baselines previos intactos:** `E7-TI` (`60ebdb89...`), `E8-BASE` (`c9308021...`), `E8-U` (`66981a0e...`) y respaldos Stock `4.19.157` (`fdf58351...`, `9d490f7e...`).
