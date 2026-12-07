# Matriz de Hipótesis Hibern8/UIC (H1–H8) — Misión 7.35.2

Clasificación estricta basada en los logs físicos de Misión 7.35.1 (`E8-U4-RO`), la captura en vivo de Samsung `4.19.157` y el código fuente de Linux `6.6.163` (`worktrees/linux-6.6-e8`).

| ID | Hipótesis | Estado | Evidencia objetiva |
|---|---|---|---|
| **H1** | Error de Auto-Hibern8 (`AHIT`) en hardware | **DESCARTADA (REJECTED)** | En los logs de M7.35.1: `No record of auto_hibern8_err`. Auto-Hibern8 no está habilitado en `E8-U4-RO` (`auto_hibern8 = 0`) y no registró ningún error. |
| **H2** | Apagado/reset destructivo del PHY QMP durante `UFSHCD_CAP_HIBERN8_WITH_CLK_GATING` (`ufs_qcom_setup_clocks` llama `phy_power_off` en `UIC_LINK_HIBERN8_STATE`) | **CONFIRMADA (CONFIRMED)** | `ufs-qcom.c:1092` (pre-parche) llamaba incondicionalmente a `phy_power_off(phy)` durante clock-gating en Hibern8. `phy-qcom-qmp-ufs.c:1438-1503` hace `SW_RESET`, apaga `vdda-phy`/`vdda-pll` y afirma `qmp->ufs_reset` al volver. Resultado exacto en M7.35.1: `hibern8_exit_cnt=1` (0 salidas limpias), `hibern8 exit failed -110`, `pa_err=84` (`0x80000010`), `dl_err=70`, `host_reset=26`. |
| **H3** | Temporización insuficiente en tabla PCS `sm6225_ufsphy_pcs` (ej. `RX_MIN_HIBERN8_TIME`) | **DESCARTADA como causa primaria (REJECTED)** | `QPHY_V4_PCS_UFS_RX_MIN_HIBERN8_TIME` ya está al valor máximo `0xff` y la tabla PCS sigue el orden exacto de SM-A235M 4.19 (`phy-qcom-qmp-ufs.c:542-558`). Ninguna temporización PCS puede sobrevivir a `SW_RESET` + corte de `vdda-phy`/`vdda-pll` + `ufs_reset`. |
| **H4** | Gear excesivo o ausencia de `limit-hs-gear` en DTB | **DESCARTADA (REJECTED)** | Verificado en `worktrees/linux-6.6-e8`: la propiedad DT `limit-hs-gear` **no existe** en Linux `6.6.163`. Además, las lecturas consecutivas en enlace activo (`Pass 2` y `Pass 3`) funcionaron en `166–281 µs` con `216/216` SHA-256 `MATCH` y `0` errores. |
| **H5** | Inestabilidad de SMMU (`SID 0x100`), DMA o Interconnect SM6225 | **DESCARTADA (REJECTED)** | `0` fallos SMMU, `0` errores DMA, `0` errores RPM-SMD, `6/6` proveedores `qnoc-sm6225` activos y `216/216` lecturas verificadas bit a bit en `720.54 s`. |
| **H6** | Quirk faltante específico del dispositivo `SAMSUNG KM5P9001DM-B424` | **NO VERIFICADA / IMPROBABLE (NOT VERIFIED)** | En Samsung `4.19.157` el mismo dispositivo opera con `clkgate_enable=1`, `auto_hibern8=2000`, `rpm_lvl=3` y `pa_err:0 dl_err:0`. Si tras `E8-U5-RO` (parche `0041`) persistiera algún evento residual, se re-evaluaría H6; por ahora no hay evidencia que la requiera. |
| **H7** | Doble transición defectuosa entre `ufshcd_gate_work` (clock-gating) y `ufshcd_ungate_work` / `__ufshcd_wl_resume` (RPM autosuspend) | **CONFIRMADA como amplificador directo de H2 (CONFIRMED)** | Explica el patrón emparejado exacto de `26` `host_reset` (`2` por ciclo × `13` ciclos, separados `~2.5–3.1 s`): el primer fallo ocurre al despertar para I/O y el segundo al despertar RPM tras el siguiente `ufshcd_gate_work` (`150 ms`). Ambos desaparecen al corregir H2. |
| **H8** | Inestabilidad térmica (TSENS) o caída de voltaje de batería | **DESCARTADA (REJECTED)** | En M7.35.1 todas las zonas TSENS se mantuvieron estables entre `32.8 °C` y `42.0 °C` durante 12 minutos, y el primer error apareció a los `3.80 s` del arranque en frío. |

---

## Decisión derivada de la matriz

- **Única intervención justificada:** Parche `0041` (`drivers/ufs/host/ufs-qcom.c`) para resolver **H2** (y por consecuencia **H7**), manteniendo intactos DTB, DTBO, `phy-qcom-qmp-ufs.c`, SMMU, Interconnect y todas las capacidades de energía (`CLK_GATING`, `HIBERN8_WITH_CLK_GATING`, `RPM_AUTOSUSPEND`).
