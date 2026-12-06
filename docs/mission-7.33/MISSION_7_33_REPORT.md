# MISIÓN 7.33 — Validación física de `E8-BASE3` y `E8-U3` — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `R58T43LK9LJ`, Qualcomm SM6225 / Khaje)  
**Kernel validado:** `Linux 6.6.163-00039-g64cc3374f0ba` (Run GitHub Actions [`47707565329`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47707565329))

---

## 1. Veredictos finales

| Fase / Etapa | Veredicto | Evidencia física |
|---|---|---|
| **Preflight** | **PASS** | `18/18` sumas SHA-256 M7.32.1 verificadas; 3 correcciones verificadas en `Image`/`vmlinux`; respaldos y particiones Stock verificados vía KernelSU. |
| **Fase 1 — `E8-BASE3`** | **PASS** | `120 s` Dual-ACM (`uptime 172.57 s`), `8/8 CPUs`, `3.53 GB RAM`, TSENS `37.0–38.6 °C`, `6/6` `qnoc-sm6225` `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `deferred=0`, `0` regresiones; restauración Stock `4.19.157` verificada vía KernelSU (`MPON`, `pstore=0`). |
| **Fase 2 — `E8-U3` / U1** | **PASS** | `6.6.163-00039-g64cc3374f0ba`, `8/8 CPUs`, `3.53 GB RAM`, Dual-ACM `120 s` (`uptime 120.32 s`), TSENS `37.4–38.6 °C`, `0` Oops/panic/watchdog. |
| **Fase 2 — `E8-U3` / U2** | **PASS** | **`6/6` proveedores `qnoc-sm6225` en `rc=0`**, `0` `-EEXIST`, `0` `-ENXIO`, `deferred=0`, `sync_state()` completado, y **voting UFS exitoso en silicio**. |
| **Fase 2 — `E8-U3` / U3** | **PARCIAL** | **`4807000.phy` PASS (`2 587 µs`)**, **`0` Oops**, **`scsi host0: ufshcd`**, **`probe of 4804000.ufs returned 0 after 33136 usecs`**, enlace UniPro levantado (`0` errores UIC); falla en primer UPIU **`ufshcd_verify_dev_init: NOP OUT failed -11`**. |
| **Fase 2 — `E8-U3` / U4** | **NOT VERIFIED** | `0` fallos SMMU; bloqueado por `NOP OUT failed -11` antes de enumerar los 6 LUNs. |
| **Fase 2 — `E8-U3` / U5** | **NOT VERIFIED** | `0` escrituras, `READ_ONLY_ALLOWLIST` intacto, lecturas SHA-256 repetidas `NOT VERIFIED`. |
| **Recuperación post `E8-U3`** | **PASS** | Stock `4.19.157-perf`, `sys.boot_completed=1`, `/dev/block/by-name/boot` (`fdf58351...`) y `dtbo` (`9d490f7e...`) verificados vía KernelSU, `MPON`, `pstore=0`. |
