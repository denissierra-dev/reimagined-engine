# Informe de Regresiones `E8-U` vs `E8-BASE` — Misión 7.31

| Métrica | `E8-BASE` (Misión 7.30) | `E8-U` (Misión 7.31) | Evaluación |
|---|---|---|---|
| **Arranque Dual-ACM (`1d6b:0104`)** | `+22 s`, `0` desconexiones | `+8 s`, `0` desconexiones | **Sin regresión** (arranque más rápido) |
| **CPUs / RAM** | `8/8`, `3 435 632 kB` avail | `8/8`, `3 434 372 kB` avail | **Sin regresión** |
| **TSENS (`16/16`)** | `33.6–35.1 °C` | `37.4–39.3 °C` | Normal (tras pruebas consecutivas) |
| **`arm-smmu` faults** | `0 + 0` | `0 + 0` | **Sin regresión** |
| **Interconnect / `glink-rpm`** | `6/6` enlazados / `215` IRQs (`qcom,sm6115-*`) | `0/6` enlazados / `45` IRQs (`qcom,sm6225-*`) | **Regresión aislada en U2:** `.name = "qnoc-sm6115"` duplicado en `sm6225.c:1487` |
| **UFS PHY `4807000.phy`** | `disabled` | **`probe returned 0 (2552 us)`** | **Avance físico positivo** |
| **UFS Host `4804000.ufs`** | `disabled` | **Oops NULL deref `10.979 s`** | **Bug upstream 6.6.163 en `ufs-qcom.c:1069`** (no afectó a USB ni causó panic fatal) |
| **Recuperación Stock `4.19.157`** | `+41 s`, `boot_completed=1`, hashes 100 % | `+40 s`, `boot_completed=1`, hashes 100 % | **Sin regresión** |

**Conclusión:** Las dos anomalías observadas en `E8-U` están 100 % aisladas a los bloques nuevos activados en `E8-U` (`sm6225.c:1487` y `ufs-qcom.c:1069`), sin introducir ninguna regresión en la base `E8-BASE` ni en Android Stock `4.19.157`.
