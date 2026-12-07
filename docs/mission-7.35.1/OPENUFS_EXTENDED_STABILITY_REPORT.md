# Informe de Estabilidad Prolongada OpenUFS (`12 min`, `E8-U4-RO`) — Misión 7.35.1

**Veredicto R3:** **PARCIAL (`PASS` integridad `216/216`, estabilidad térmica `32.8–42.0 °C`, SMMU `0` fallos, Dual-ACM `720.54 s` / hallazgo UIC `0x42` recurrente en salida de Hibern8)**

---

## 1. Métricas de la ventana prolongada (`120 s` + `10 min` = `720.54 s` continuos)

- **Duración continua sin reinicios:** `uptime = 720.54 s` (`144` ticks de telemetría en `/dev/ttyACM0`, `101 932 B`; `1 660 070 B` en `/dev/ttyACM1`).
- **Integridad:** `12` ciclos completos de `ufs_ro_verify` (`216/216` lecturas `MATCH`, `0` errores, `0` corrupción).
- **Estabilidad térmica (TSENS, `851` muestras):** **`min = 32.8 °C`, `max = 42.0 °C`** — completamente estable sin deriva ni throttling.
- **Memoria y CPU:** `8/8 CPUs` online, `MemFree ~3.50 GB` estable, `pstore_files: 0`, `0` Oops, `0` panic, `0` watchdog.
- **SMMU / DMA / Interconnect:** `0` fallos SMMU, `0` errores RPM-SMD, `6/6` proveedores `qnoc-sm6225` estables.
- **Hallazgo UIC/Hibern8:** documentado en detalle en [`UFS_HIBERN8_UIC_VALIDATION_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35.1/UFS_HIBERN8_UIC_VALIDATION_REPORT.md).
