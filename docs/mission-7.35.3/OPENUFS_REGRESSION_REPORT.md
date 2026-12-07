# OpenUFS Regression Report (`E8-U5-RO` vs `E8-U4-RO`) — Misión 7.35.3

- **Alcance del parche `0041` (`42ea7f40d`):** 1 único archivo (`drivers/ufs/host/ufs-qcom.c`, `+36 / -22` líneas). Cero cambios en DTBs, DTBO `E3-G`, `phy-qcom-qmp-ufs.c`, SMMU, Interconnect, USB DWC3, TSENS o initramfs `E6-UFS-RO`.

---

## Matriz de no-regresión verificada en hardware (`734.91 s`)

| Área verificada | Estado en `E8-U4-RO` | Estado en `E8-U5-RO` | Regresión |
|---|---|---|---|
| Arranque Dual-ACM (`/dev/ttyACM0` + `/dev/ttyACM1`) | PASS | PASS (`+11.72 s`, `734.91 s` sin cortes) | **Ninguna** |
| CPUs (`8/8` SMP PREEMPT) | PASS | PASS (`uptime 734.91 5844.17`) | **Ninguna** |
| Interconnect SM6225 (`qnoc-sm6225`, `6/6`) | PASS | PASS (`0` deferred, `0` errores RPM) | **Ninguna** |
| SMMU (`c600000.iommu`, `dwc3` grp 0, `ufs` grp 1 SID `0x100`) | PASS (`0` faults) | PASS (`0` faults) | **Ninguna** |
| Enumeración SCSI (`6/6` LUNs + `3` WLUNs + `78` GPT) | PASS | PASS (`6/6` LUNs + `78` GPT exactos) | **Ninguna** |
| Integridad SHA-256 (`O_RDONLY`, `ro=1`) | `216/216` MATCH | **`252/252` MATCH** | **Ninguna** |
| Latencia enlace activo (Pass 2/3) | `191–310 µs` (prom. `260 µs`) | `151–454 µs` (prom. `233–270 µs`) | **Ninguna** |
| Latencia despertar Hibern8 (LUN 0 Pass 1) | `113.8–726.9 ms` (`26` resets) | **`51.6–85.9 ms` (`0` resets)** | **Mejora mayor (-88.2 % pico)** |
| Errores UIC (`saved_uic_err=0x42`) | `13` ciclos (`pa_err=84`, `dl_err=70`) | **`0`** | **Resuelto al 100 %** |
| Perfil térmico TSENS (16 zonas) | `32.8–42.0 °C` | **`30.8–35.9 °C`** | **Mejora (-6.1 °C pico)** |
| Restauración Stock `4.19.157-perf` | PASS (`6/6` GPT) | PASS (`18 s`, `MPON`, `pstore=0`, `6/6` GPT) | **Ninguna** |

**Conclusión:** **Cero regresiones** dentro o fuera de UFS; mejora sustancial en estabilidad UIC, latencia de despertar y perfil térmico.
