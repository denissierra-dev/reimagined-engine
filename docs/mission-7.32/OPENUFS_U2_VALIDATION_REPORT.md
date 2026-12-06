# Informe de Validación OpenUFS `E8-U2` — Misión 7.32

**Veredictos:**
- **U3 (Controlador y PHY UFS):** **PARCIAL** (`4807000.phy` **PASS** `rc=0`; corrección Oops `ufs_qcom_setup_clocks()` **PASS**; init HCI `4804000.ufs` **FAIL** por `-ENXIO` en voting ICC UFS)
- **U4 (DMA y SCSI):** **NOT VERIFIED** (bloqueado por aborto temprano en U3; `0` fallos DMA/SMMU)
- **U5 (GPT / lectura):** **NOT VERIFIED** (bloqueado por aborto temprano en U3; `0` escrituras; lecturas SHA-256 repetidas `NOT VERIFIED`)

---

## 1. Traza física completa de UFS (`E8_U2_KERNEL_BOOT.log`)

1. `[0.521709]` `ufshcd_core_init` = `0` (`62 µs`); `ufs_qcom_pltform_init` = `0` (`279 µs`), `4804000.ufs` diferido (`-517`) a espera de PHY + Interconnect.
2. `[0.763859]` **`probe of 4807000.phy returned 0 after 2745 usecs`** (`qcom,sm6225-qmp-ufs-phy` — **PASS**).
3. `[0.849088]` `4804000.ufs` reintenta tras completar `6/6` proveedores `qnoc-sm6225`:
   - **Ausencia total del Oops de M7.31 en `ufs_qcom_setup_clocks()`** (parche `be28eaf12` verificado en silicio).
   - `ufshcd_populate_vreg`: `vdd-hba-supply` y `vccq-supply` asumidos habilitados; `vcc`/`vccq2` resueltos.
   - `[0.854635]` `ufshcd-qcom 4804000.ufs: failed to set bandwidth request: -6 (-ENXIO)` → `ufshcd_variant_hba_init` falla con `-6` → `ufshcd_pltfrm_init() failed` → `probe of 4804000.ufs returned 6 after 46258 usecs`.
   - Salida limpia sin corrupción, sin Oops, sin fallos SMMU y sin escrituras.

---

## 2. Referencia UFS Stock `4.19.157` capturada vía KernelSU (para comparación en `E8-U3`)

Capturada desde el dispositivo en vivo ([`stock_419_ufs_ref.txt`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32/preflight/stock_419_ufs_ref.txt), dispositivo `KM5P9001DM-B424`, `190` entradas en `/proc/partitions`):

| LUN | Bloque | Sectores (`512 B`) | Tamaño lógico (`lbs`) | Tamaño físico (`pbs`) |
|---|---|---:|---:|---:|
| LUN 0 | `sda` | `123 838 464` (`63.4 GB`) | `4096 B` | `4096 B` |
| LUN 1 | `sdb` | `16 384` (`8 MB`) | `4096 B` | `4096 B` |
| LUN 2 | `sdc` | `16 384` (`8 MB`) | `4096 B` | `4096 B` |
| LUN 3 | `sdd` | `8 192` (`4 MB`) | `4096 B` | `4096 B` |
| LUN 4 | `sde` | `1 048 576` (`512 MB`) | `4096 B` | `4096 B` |
| LUN 5 | `sdf` | `16 384` (`8 MB`) | `4096 B` | `4096 B` |
