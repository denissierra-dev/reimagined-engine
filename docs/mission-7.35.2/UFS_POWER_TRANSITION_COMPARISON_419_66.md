# Comparación de Transiciones de Energía UFS: Samsung 4.19.157 vs Linux 6.6.163

- **Fuente Stock 4.19.157:** Lectura en vivo vía KernelSU (`first-boot/mission-7.35.2/audit/stock_419_ufs_pm_state.txt`, estrictamente solo lectura)
- **Fuente Linux 6.6.163:** `worktrees/linux-6.6-e8` (`drivers/ufs/host/ufs-qcom.c`, `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c`) + telemetría física `E8-U4-RO` (Misión 7.35.1)

---

## 1. Tabla comparativa de parámetros de enlace y energía

| Parámetro | Samsung Android `4.19.157-perf` (Stock en vivo) | Linux `6.6.163` (`E8-U4-RO`, pre-parche `0041`) | Linux `6.6.163` (`E8-U5-RO`, con parche `0041`) |
|---|---|---|---|
| Controlador / PHY | `4804000.ufshc` / QMP UFS PHY v4 | `4804000.ufs` / `4807000.phy` (`qcom,sm6225-qmp-ufs-phy`) | Idéntico a `E8-U4-RO` |
| Dispositivo UFS | `SAMSUNG KM5P9001DM-B424` rev `0002` (6 LUNs, QD=32) | `SAMSUNG KM5P9001DM-B424` rev `0002` (6 LUNs, QD=32) | Idéntico |
| Modo de potencia activo | `[Rx,Tx]: Gear[1,1], Lane[2,2], FAST MODE, Rate-B` (escala dinámicamente con `clkscale_enable=1`) | HS-Gear negociado (2 lanes TX/RX, FAST MODE) | HS-Gear negociado (2 lanes TX/RX, FAST MODE) |
| `clkgate_enable` | `1` (`50 ms` perf / `20 ms` pwr_save) | `1` (`UFSHCD_CAP_CLK_GATING`, `150 ms` por defecto) | `1` (preservado) |
| `HIBERN8_WITH_CLK_GATING` | Activo en conjunto con `auto_hibern8 = 2000` µs | Activo (`UFSHCD_CAP_HIBERN8_WITH_CLK_GATING`) | Activo (preservado) |
| `auto_hibern8` | `2000` µs (`AHIT` activo) | Deshabilitado / `0` (`No record of auto_hibern8_err`) | Sin cambio (`0`) |
| `clkscale_enable` | `1` | `UFSHCD_CAP_CLK_SCALING` habilitado | Preservado |
| `rpm_lvl` / `spm_lvl` | `3` / `3` (`UFS_PM_LVL_3`: dispositivo Sleep + enlace Hibern8) | `UFS_PM_LVL_3` (por defecto `UFSHCD_CAP_RPM_AUTOSUSPEND`) | `UFS_PM_LVL_3` (preservado) |
| **Acción sobre QMP PHY durante clock-gating en Hibern8** | **NO destruye el PHY** (mantiene retención/PLL-ready en Hibern8; solo corta clocks/alimentación completa en `LINK_OFF`) | **Llama `phy_power_off(phy)` → `qmp_ufs_disable()` (`SW_RESET`, corta `vdda-phy`/`vdda-pll`) y al volver `qmp_ufs_init()` (`ufs_reset`)** | **Mantiene PHY alimentado en `UIC_LINK_HIBERN8_STATE`; solo llama `phy_power_off(phy)` en `UIC_LINK_OFF_STATE`** |
| Errores UIC acumulados | `pa_err_cnt_total: 0`, `dl_err_cnt_total: 0`, `dme_err_cnt: 0` | `pa_err: 84`, `dl_err: 70`, `host_reset: 26` en `720.54 s` | Esperado: `0` errores UIC / `0` `host_reset` (pendiente prueba física) |

---

## 2. Diferencia crítica entre Auto-Hibern8, Hibern8 por software y Runtime PM

1. **Auto-Hibern8 (AH8, hardware `AHIT`):**
   - En Stock `4.19.157`, `auto_hibern8 = 2000` µs entra y sale de Hibern8 a nivel hardware del controlador UniPro sin intervención de `ufs_qcom_setup_clocks()` ni apagado del PHY.
   - En Linux `6.6.163` (`E8-U4-RO`), `auto_hibern8_err` fue exactamente `0` (`No record of auto_hibern8_err`). El fallo **no** provino de Auto-Hibern8.

2. **Hibern8 por software con Clock-Gating (`UFSHCD_CAP_HIBERN8_WITH_CLK_GATING`):**
   - Tras `150 ms` sin comandos SCSI en vuelo, `ufshcd_gate_work()` ejecuta `DME_HIBERNATE_ENTER` (dejando el enlace en `UIC_LINK_HIBERN8_STATE`) y luego invoca `ufshcd_setup_clocks(hba, false)`.
   - En `E8-U4-RO`, `ufs_qcom_setup_clocks()` llamaba a `phy_power_off(phy)` sin distinguir `UIC_LINK_HIBERN8_STATE` de `UIC_LINK_OFF_STATE`, corrompiendo el enlace en Hibern8.

3. **Runtime PM (`rpm_lvl = 3`):**
   - En `UFS_PM_LVL_3`, el enlace permanece en `UIC_LINK_HIBERN8_STATE` (no `UIC_LINK_OFF_STATE`).
   - Cuando RPM autosuspend despertaba el controlador (`__ufshcd_wl_resume`), el enlace ya había sido roto por el `phy_power_off()` previo del clock-gating, produciendo el segundo error `hibern8 exit failed -110` a `~2.7 s` del primero.

---

## 3. Verificación de `limit-hs-gear` en Linux 6.6.163

Se buscó explícitamente la propiedad DT `limit-hs-gear` en todo el árbol `worktrees/linux-6.6-e8`:
- **Resultado:** `limit-hs-gear` **no existe** en `drivers/ufs/` ni en `Documentation/devicetree/bindings/ufs/` en Linux `6.6.163`.
- Por lo tanto, no es una causa aplicable ni una palanca válida en `6.6.163`.

---

## 4. Clocks, XO, reguladores e Interconnect

- **Clocks UFS/PHY:** `GCC_UFS_PHY_AXI_CLK`, `GCC_UFS_PHY_AHB_CLK`, `GCC_UFS_PHY_TX_SYMBOL_0_CLK`, `GCC_UFS_PHY_RX_SYMBOL_0_CLK`, `GCC_UFS_PHY_RX_SYMBOL_1_CLK`, `GCC_UFS_PHY_UNIPRO_CORE_CLK`, `GCC_UFS_PHY_PHY_AUX_CLK`, `GCC_UFS_MEM_CLKREF_CLK` (referencia XO `19.2 MHz`).
- **Reguladores PHY:** `vdda-phy` (`L4A`, `0.88 V`), `vdda-pll` (`L18A`, `1.2 V`).
- **Interconnect SM6225:** 6/6 proveedores activos (`qnoc-sm6225`), correcciones `ap-owned` en `xm_ufs_mem` y `qhs_ufs_mem_cfg` intactas.
- **Conclusión:** Los clocks, reguladores e Interconnect funcionan correctamente durante el enlace activo (`Pass 2` y `Pass 3` en `166–281 µs` sin errores). El único punto de ruptura era el apagado y reset destructivo del PHY QMP durante Hibern8.
