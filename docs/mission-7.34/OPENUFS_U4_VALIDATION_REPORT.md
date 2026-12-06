# Informe de Validación Física OpenUFS `E8-U4` (`6/6` LUNs + `78` Particiones GPT) — Misión 7.34

**Veredictos:** **U3 PASS | U4 PASS | U5 PASS** (lecturas SHA-256 repetidas registradas como `NOT VERIFIED` por restricción del initramfs E6).

---

## 1. Identificación del dispositivo UFS (`SM-A235M`)

- **Controlador:** `4804000.ufs` (`scsi host0: ufshcd`, `iommu group 1`, `hba->ufs_version=0x300`, `core_clk=200 MHz`, `core_clk_unipro=150 MHz`).
- **Dispositivo físico:** **`SAMSUNG KM5P9001DM-B424 rev 0002`** (`ANSI: 6`, `Preferred minimum I/O size 524288 bytes`).
- **Well-Known LUNs detectados:** `0:0:0:49488` (UFS Device), `0:0:0:49476` (RPMB), `0:0:0:49456` (Boot).

## 2. Comparación exacta de los 6 LUNs y GPT: `E8-U4` (`6.6.163`) vs Stock `4.19.157`

| LUN | Bloque | `E8-U4` (`4096 B` bloques) | Equivalente `512 B` | Stock `4.19.157` (`512 B`) | Write Protect | Particiones GPT (`E8-U4`) | Coincidencia |
|---|---|---:|---:|---:|---|---|---|
| LUN 0 | `sda` | `15 479 808` (`63.4 GB / 59.1 GiB`) | `123 838 464` | `123 838 464` | off | `sda1..sda34` (`34`) | **100 % EXACTA** |
| LUN 1 | `sdb` | `2 048` (`8.39 MB / 8.00 MiB`) | `16 384` | `16 384` | on | `sdb1..sdb2` (`2`) | **100 % EXACTA** |
| LUN 2 | `sdc` | `2 048` (`8.39 MB / 8.00 MiB`) | `16 384` | `16 384` | on | `sdc1..sdc2` (`2`) | **100 % EXACTA** |
| LUN 3 | `sdd` | `1 024` (`4.19 MB / 4.00 MiB`) | `8 192` | `8 192` | off | `sdd1..sdd2` (`2`) | **100 % EXACTA** |
| LUN 4 | `sde` | `131 072` (`537 MB / 512 MiB`) | `1 048 576` | `1 048 576` | on | `sde1..sde36` (`36`) | **100 % EXACTA** |
| LUN 5 | `sdf` | `2 048` (`8.39 MB / 8.00 MiB`) | `16 384` | `16 384` | on | `sdf1..sdf2` (`2`) | **100 % EXACTA** |

- **Total GPT reconocidas automáticamente:** **`78` particiones** (`1.20–1.24 s`), **`0` escrituras**, **`SECURITY=READ_ONLY_ALLOWLIST`** intacto.
- **Nota transparente sobre evento UIC no fatal (`t=3.80 s`):** se registró 1 evento `ufshcd_err_handler` (`saved_err=0x4 saved_uic_err=0x42`, `pa_err=2`, `dl_err=2`, `fatal_err=0`, `host_reset=0`) recuperado limpiamente en `184 ms` (`[3.985069] ufshcd_err_handler finished; HBA state operational`), sin repetirse durante los `140 s` restantes (posible ajuste futuro: `limit-hs-gear = <3>;`).
