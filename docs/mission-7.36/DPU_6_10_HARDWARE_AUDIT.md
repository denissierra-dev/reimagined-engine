# Auditoría de Hardware DPU `6.10.0` (`dpu_6_10_sm6225.h`) — Misión 7.36 (D3)

- **Nota de nomenclatura:** `6.10.0` es la revisión hardware del bloque Qualcomm DPU/SDE en SM6225 (Khaje), no una versión del kernel Linux.
- **Archivos auditados:**
  - `drivers/gpu/drm/msm/disp/dpu1/catalog/dpu_6_10_sm6225.h`
  - `drivers/gpu/drm/msm/msm_mdss.c` (`sm6115_data` heredado por `qcom,sm6225-mdss`)
- **Referencia hardware:** `backup-live-2026-12-04/running.dts` (`qcom,mdss_mdp`, `qcom,sde-off = 0x1000`, base DPU en Linux 6.6 = `0x5e01000`)

---

## 1. Verificación 1:1 de offsets y tamaños (`running.dts` - `0x1000` vs `dpu_6_10_sm6225.h`)

| Bloque hardware | `running.dts` (relativo a `0x5e00000`) | Offset esperado en 6.6 (`- 0x1000`) | `dpu_6_10_sm6225.h` | Tamaño (`running.dts` vs 6.6) | Estado |
|---|---|---|---|---|---|
| `MDP TOP` | `0x1000` | `0x0` | `0x0` | `0x494` vs `0x494` | **EXACTO** |
| `CTL_0` | `0x2000` | `0x1000` | `0x1000` | `0x1dc` vs `0x1dc` | **EXACTO** |
| `SSPP_VIG0` | `0x5000` | `0x4000` | `0x4000` (`xin_id=0`, `clk_ctrl=0x2ac:0`) | `0x1f8` vs `0x1f8` | **EXACTO** |
| `SSPP_DMA0` | `0x25000` | `0x24000` | `0x24000` (`xin_id=1`, `clk_ctrl=0x2ac:8`) | `0x1f8` vs `0x1f8` | **EXACTO** |
| `LM_0` | `0x45000` | `0x44000` | `0x44000` (`blendstages=4`, `linewidth=0x800`) | `0x320` vs `0x320` | **EXACTO** |
| `DSPP_0` | `0x55000` | `0x54000` | `0x54000` | `0x1800` vs `0x1800` | **EXACTO** |
| `INTF_1` (DSI0) | `0x6b800` | `0x6a800` | `0x6a800` (`INTF_DSI`, `controller_id=0`) | `0x2c0` vs `0x2c0` | **EXACTO** |
| `PINGPONG_0` | `0x71000` | `0x70000` | `0x70000` | `0xd4` vs `0xd4` | **EXACTO** |
| `DSC_0` | `0x81000` | `0x80000` | `0x80000` | `0x140` vs `0x140` | **EXACTO** |
| `VBIF` | `0x5eb0000` | `0x5eb0000` | `sdm845_vbif` (`reg` `0x5eb0000`, `0x2008`) | `0x2008` vs `0x2008` | **EXACTO** |

---

## 2. Hallazgo y corrección D3 (`qseed_type`)

- En `running.dts`: `qcom,sde-qseed-type = "qseedv3lite";`
- En `dpu_6_10_sm6225.h` (previo): `.qseed_type = DPU_SSPP_SCALER_QSEED3` (incorrecto).
- **Parche `0043` (`71249f8b2`):** Corregido a `.qseed_type = DPU_SSPP_SCALER_QSEED3LITE`.

---

## 3. Verificación UBWC (`msm_mdss.c`) e IRQs / SMMU

- **UBWC:** `qcom,sm6225-mdss` cae en `sm6115_data` (`msm_mdss.c:589`), cuyos parámetros (`UBWC_1_0`, `ubwc_swizzle = 7`, `ubwc_static = 0x11f`, `highest_bank_bit = 1`) coinciden **100 %** con `running.dts` (`qcom,sde-ubwc-version = 0x100`, `swizzle = 0x07`, `static = 0x11f`, `highest-bank-bit = 0x01`).
- **IRQ MDSS:** `GIC_SPI 186` (`0xba`) `IRQ_TYPE_LEVEL_HIGH`, `mdp` IRQ `0`, `dsi0` IRQ `4` — coincidencia exacta con `running.dts`.
- **SMMU MDSS:** `iommus = <&apps_smmu 0x420 0x2>, <&apps_smmu 0x421 0x0>` — coincidencia exacta con `qcom,smmu_sde_unsec_cb` (`0x420 0x02`) y `qcom,smmu_sde_sec_cb` (`0x421 0x00`) en `running.dts`. SMMU permanece **100 % activo** (cero bypass).
