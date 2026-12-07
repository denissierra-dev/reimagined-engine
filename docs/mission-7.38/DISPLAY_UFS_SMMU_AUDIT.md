# DISPLAY_UFS_SMMU_AUDIT — SMMU, Interconnect SM6225 y `reserved-memory` (`E8-DU-STABLE`)

- **Fecha:** 2026-12-06
- **DTB auditado:** `sm6225-samsung-a235m-e8-du-stable-symbols.dtb` (derivado exclusivamente de `DIAG7` + `ufs_mem_hc`/`ufs_mem_phy` de `E8-U5-RO`)
- **SMMU hardware verificado en `DIAG7` y `E8-U5-RO`:** `arm-smmu c600000.iommu` (`SMMUv2`, Stage-1 `36-bit VA → 36-bit IPA`, `50` Stream Match Registers [SMRs], `48` Context Banks [CBs])

---

## 1. Auditoría de Stream IDs (`apps_smmu`, `c600000.iommu`)

| Dispositivo activo en `E8-DU-STABLE` | Dirección base | `iommus` en DTB | SID(s) cubiertos (incl. máscara) | Estado físico previo |
|---|---|---|---|---|
| **`ufs_mem_hc`** (`4804000.ufs`) | `0x04804000` | `<&apps_smmu 0x100 0x00>` | `{ 0x100 }` | Validado en `E8-U5-RO` (`252/252` SHA-256, `0` faults) |
| **`mdss`** (`5e00000.display-subsystem`) | `0x05e00000` | `<&apps_smmu 0x420 0x02>, <&apps_smmu 0x421 0x00>` | `{ 0x420, 0x421, 0x422 }` | Validado en `DIAG7` (`90.000 Hz`, `0` faults) |
| **`gpi_dma0`** (`4a00000.dma-controller`) | `0x04a00000` | `<&apps_smmu 0xf6 0x00>` | `{ 0xf6 }` | Validado en `DIAG7` (DMA de `&i2c2` / `S2DPS01A01`, `0` faults) |
| **`qupv3_id_0`** (`4ac0000.geniqup`) | `0x04ac0000` | `<&apps_smmu 0xe3 0x00>` | `{ 0xe3 }` | Validado en `DIAG7` (`&i2c2` `4a88000.i2c`, `0` faults) |
| **`usb_dwc3`** (`4e00000.usb`) | `0x04e00000` | `<&apps_smmu 0x120 0x00>` | `{ 0x120 }` | Validado en `DIAG7` y `E8-U5-RO` (Dual-ACM, `0` faults) |

- **Verificación de colisión SMR:** Los conjuntos `{0x100}`, `{0x420, 0x421, 0x422}`, `{0xf6}`, `{0xe3}` y `{0x120}` son **100 % disjuntos** (`intersección = ∅`).
- **Capacidad de hardware:** Se consumen `6` SMRs de `50` disponibles (`12 %`) y `<= 6` Context Banks de `48` disponibles (`<= 12.5 %`).
- **Dispositivos SMMU deliberadamente deshabilitados:** `gpu@5900000` (`adreno_smmu@59a0000`), `cryptobam`/`crypto` (ICE/QCE), `sdhc_2`, `wifi@c800000`, `remoteproc_mpss`.
- **Protección SMMU preservada:** Stage-1 translation permanece 100 % activa para UFS, MDSS, GPI DMA, QUPv3 y USB; **no** se deshabilita SMMU ni se añade bypass.

---

## 2. Auditoría de Interconnect SM6225 (`qnoc-sm6225`)

Los 6 proveedores de interconnect (`bimc`, `config_noc`, `system_noc`, `clk_virt`, `mmrt_virt`, `mmnrt_virt`) permanecen activos con los parches `0037` (`qnoc-sm6225`) y `0039` (`-1` RPM IDs para nodos AP-owned de UFS):

| Consumidor | Ruta (`interconnect-names`) | Origen → Destino | Tipo de tráfico |
|---|---|---|---|
| **`ufs_mem_hc`** | `"ufs-ddr"` | `system_noc:MASTER_UFS_MEM (0x17)` → `bimc:SLAVE_EBI1 (0x06)` | DMA de lectura UFS hacia DDR |
| **`ufs_mem_hc`** | `"cpu-ufs"` | `bimc:MASTER_APPSS_PROC (0x00)` → `config_noc:SLAVE_UFS_MEM_CFG (0x31)` | Acceso CPU a registros UFSHC |
| **`mdss`** | `"mdp0-mem"` | `mmrt_virt:MASTER_MDP_PORT0 (0x01)` → `bimc:SLAVE_EBI1 (0x06)` | Scanout DPU `1080×2408 @ 90 Hz` desde DDR |
| **`mdss`** | `"cpu-cfg"` | `bimc:MASTER_APPSS_PROC (0x00)` → `config_noc:SLAVE_DISPLAY_CFG (0x10)` | Acceso CPU a registros MDSS/DPU |

- **Coexistencia en `bimc:SLAVE_EBI1` (DDR) y `bimc:MASTER_APPSS_PROC`:**
  - En Linux `6.6.163` (`drivers/interconnect/core.c`), `icc_set_bw()` agrega los votos independientes de cada `icc_path` (`avg_bw` se suma; `peak_bw` toma el máximo) antes de enviar el voto consolidado al proveedor RPM SMD (`qcom_icc_set()`).
  - Cuando UFS entra en Hibern8 y reduce su voto `"ufs-ddr"` a `0`, el voto `"mdp0-mem"` de `mdss` permanece intacto, evitando cualquier caída de frecuencia DDR/BIMC que pudiera causar underrun en DPU `6.10.0` (`DSI_ERR_STATE_FIFO`).
  - Recíprocamente, las ráfagas de lectura `O_RDONLY` de UFS suman ancho de banda sobre `bimc:SLAVE_EBI1` sin interferir con el puerto dedicado `mmrt_virt:MASTER_MDP_PORT0`.

---

## 3. Auditoría de `reserved-memory` y recursos MMIO/IRQ

- **Regiones `reserved-memory` auditadas en `E8-DU-STABLE`:** **`25` regiones**, **`0` solapamientos** (`0x45700000` hasta `0xd6000000`, incluyendo `cont_splash_memory@5c000000` [`15 360 KiB`] y `ramoops@78c00000` [`1 024 KiB`]).
- **Regiones MMIO e interrupciones disjuntas:**
  - UFS: `0x04804000` (`0x3000`) + `0x04807000` (`0xe00`), GIC SPI `0x164`.
  - GPI DMA / QUPv3 / I2C2: `0x04a00000`, `0x04ac0000`, `0x04a88000`, GIC SPI `0x149`.
  - MDSS / DPU / DSI0 / PHY / DISPCC: `0x05e00000`, `0x05e01000`, `0x05e94000`, `0x05e94400`, `0x05f00000`, GIC SPI `0xba`.
  - **Cero solapamientos MMIO y cero conflictos de IRQ o GPIO.** (UFS `reset-gpios = <tlmm 0x71>`, Display `lcd_vddi/vsp/vsn = <tlmm 0x2f/0x30/0x31>`, `panel reset = <tlmm 0x52>`, `i2c2 = gpio6/7`).

**Veredicto de auditoría SMMU/Interconnect/Recursos:** **`DISPLAY-UFS-SMMU-AUDIT = PASS (OFFLINE)`**
