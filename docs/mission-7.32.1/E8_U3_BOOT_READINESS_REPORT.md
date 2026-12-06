# Informe de Preparación de Arranque `E8-BASE3` y `E8-U3` — Misión 7.32.1

**Estado:** **`E8-BASE3` y `E8-U3` PASS OFFLINE (`fdtoverlay` + DTBs `-symbols` idénticos byte-a-byte a la validación `4/4` `libufdt` y arranque ABL físico de M7.30–M7.32)** — **No flasheados; esperando autorización expresa.**

| Candidato | Archivo BOOT (`14 966 784 B`) | SHA-256 BOOT | DTB `-symbols` | Validación FDT (`+E3-G`) |
|---|---|---|---|---|
| **`E8-BASE3`** | [`boot-e8-base3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-base3-linux-6.6.img) | `036c759e3a12d00d9b1d9bccdc5a02987af7fb7aeffcc48f39dee940e6586055` | `79 673 B` (`c9a94f3a...`, idéntico a `E8-BASE2`) | **PASS (`fdtoverlay` + `4/4` `libufdt` `+3 870 B` slack, `0` diff)** |
| **`E8-U3`** | [`boot-e8-u3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-u3-linux-6.6.img) | `e406dfe2a217b47d9a75617f6bd414aa07c7259291e503cdd73ae6d7e37e1b7a` | `79 752 B` (`1e31d123...`, idéntico a `E8-U2`) | **PASS (`fdtoverlay` + `4/4` `libufdt` `+3 870 B` slack, `0` diff)** |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | — | Validado físicamente (M7.24–M7.32) |

- **Geometría ABL v2:** idéntica a `E7-TI` / `E8-BASE2` / `E8-U2` (`pagesize=4096`, `kernel_offset=0x8000`, `ramdisk_offset=0x2000000`, `dtb_offset=0x1f00000`, `board=SRPUL29A015`).
- **Initramfs:** `khaje-diag-e6-v1.0` (`00c207b9...`, `SECURITY=READ_ONLY_ALLOWLIST`, cero escrituras a UFS).
- **Aislamiento preservado:** ICE, MDSS, Bluetooth y MPSS deshabilitados; SMMU activo; todos los baselines anteriores (`E7-TI`, `E8-BASE`, `E8-U`, `E8-BASE2`, `E8-U2` y Stock `4.19.157`) intactos.
