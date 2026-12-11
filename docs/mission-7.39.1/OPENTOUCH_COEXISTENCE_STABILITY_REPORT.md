# OPENTOUCH_COEXISTENCE_STABILITY_REPORT — Coexistencia Display + UFS RO + SPI0/GPI DMA en `E8-DUT-FT1`

- **Duración de la sesión física controlada:** `uptime = 309.83 s` (`362.51 s` daemon host; prueba interrumpida de forma controlada al aislar FT6 para evitar pruebas prolongadas innecesarias sin eventos táctiles activos).
- **Nota de alcance:** La ventana extendida de `120 s + 600 s` queda pospuesta hasta que `E8-DUT-FT2` supere FT6–FT10 con eventos táctiles activos.

## 1. Indicadores de Coexistencia Medidos

| Subsistema | Medición en `E8-DUT-FT1` (`6.6.163-00055-g68b2673f4f0e`) | Regresión respecto a `E8-DU-STABLE` |
|---|---|---|
| **Dual-ACM USB (`1d6b:0104`)** | Estable `309.83 s`, `34 977 B` ACM0, `194 989 B` ACM1, `0` desconexiones | **Ninguna** |
| **OpenDisplay `1080×2408 @ 90 Hz`** | `drm_pattern` `180/180` vblanks, `dt_us=2000920`, **`89.958 Hz`**, `0` `DSI_ERR_STATE_FIFO`, brillo `127/255` | **Ninguna** |
| **OpenUFS RO (`4804000.ufshc`)** | `ufs_ro_verify` **`6/6` LUNs (`18/18` SHA-256 `MATCH`)**, `ro=1`, `l24` en Hibern8 (`use=0`), `0` errores UIC / `host_reset` | **Ninguna** |
| **Reguladores compartidos** | `l4` (`use=2`, `880 mV`), `l11` (`use=1`, `1704 mV`), `l18` (`use=2`, `1104 mV`), `l24` (`use=0`, `2704 mV`), `lcd_vddi/vsp/vsn` (`use=1`) | **Idéntico** |
| **ARM SMMU (`c600000.iommu`)** | IRQs `17..22` (`global fault` y `context-fault`): **`0`** en todo el arranque, tráfico UFS, Display y `633 + 33` transferencias GPI DMA | **Ninguna** |
| **Dispositivos diferidos** | `/sys/kernel/debug/devices_deferred`: **`0` dispositivos** | **Ninguna** |
| **Térmica TSENS (`16` zonas)** | Rango **`33.2 °C – 35.5 °C`** (final a `309.83 s`: `33.2 °C – 34.7 °C`, muy por debajo del umbral `55.0 °C`) | **Ninguna** |
| **Coordinación panel→touch (`panel_cycle 1`)** | `SETCRTC OFF` (`rc=0`) → `nt36672c_unprepare()` → `SETCRTC ON` (`rc=0`) → `nt36672c_prepare()` → `NT36672C_PANEL_POWERED` → SPI0 re-lee trim ID `0c0000726603` sin cuelgues ni fallos SMMU | **Validada parcialmente (1 ciclo)** |
| **Aislamiento de seguridad** | `i2c0`, `gpu`, `adreno_smmu`, `gpucc`, Bluetooth, MPSS e ICE permanecieron deshabilitados | **Cumplido** |
