# MISIÓN 7.34 — Validación física de DMA/SMMU y OpenUFS `E8-U4` — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `R58T43LK9LJ`, Qualcomm SM6225 / Khaje)  
**Kernel validado:** `Linux 6.6.163-00040-g63ab7e50eab6` (Run GitHub Actions [`47711774512`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47711774512))

---

## 1. Veredictos finales (**HITO OPENUFS U1–U5 PASS COMPLETO**)

| Fase / Etapa | Veredicto | Evidencia física directa (`SM-A235M`) |
|---|---|---|
| **Preflight** | **PASS** | `19/19` sumas SHA-256 M7.33.1; único diff `+ iommus = <0x2e 0x100 0x00>;` (`0` conflictos SID); `CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`; revalidación fresca `libufdt` (`fdtoverlay` + A12 + A15 + slack) PASS; respaldos/particiones verificados vía KernelSU. |
| **Fase 1 — `E8-BASE4`** | **PASS** | `120 s` Dual-ACM (`uptime 130.20 s`), `8/8 CPUs`, `3.53 GB RAM`, `16` zonas TSENS `38.2–39.7 °C`, `6/6` `qnoc-sm6225` `rc=0`, `0` regresiones; restauración Stock `4.19.157` verificada vía KernelSU (`MPON`, `pstore=0`). |
| **Fase 2 — `E8-U4` / U1** | **PASS** | `6.6.163-00040-g63ab7e50eab6`, `8/8 CPUs`, `3.53 GB RAM`, Dual-ACM `120 s` (`uptime 144.30 s`), TSENS `36.3–37.8 °C`, `0` Oops/panic/watchdog. |
| **Fase 2 — `E8-U4` / U2** | **PASS** | `6/6` proveedores `qnoc-sm6225` `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `deferred=0`, voting RPM-SMD exitoso. |
| **Fase 2 — `E8-U4` / U3** | **PASS** | `4807000.phy` `rc=0` (`2 820 µs`), **`4804000.ufs: Adding to iommu group 1`** (SID `0x100`, `0` fallos SMMU), `scsi host0: ufshcd` (`probe=0`), **`NOP OUT`/`NOP IN` PASS (`0` `-EAGAIN`)**, `SAMSUNG KM5P9001DM-B424 rev 0002` inicializado. *(1 evento UIC no fatal a `t=3.80 s` recuperado limpiamente en `184 ms` a `operational`.)* |
| **Fase 2 — `E8-U4` / U4** | **PASS** | **`6/6` LUNs (`sda–sdf`) + `3` WLUNs**, capacidades y tamaño lógico `4096 B` **100 % idénticos** a Samsung `4.19.157`. |
| **Fase 2 — `E8-U4` / U5** | **PASS** | **`78` particiones GPT reconocidas automáticamente** (`sda1..34`, `sdb1..2`, `sdc1..2`, `sdd1..2`, `sde1..36`, `sdf1..2`), `0` escrituras, `READ_ONLY_ALLOWLIST` intacto; lecturas SHA-256 repetidas `NOT VERIFIED`. |
| **Recuperación post `E8-U4`** | **PASS** | Stock `4.19.157-perf`, `sys.boot_completed=1`, `/dev/block/by-name/boot` (`fdf58351...`) y `dtbo` (`9d490f7e...`) verificados bit-a-bit vía KernelSU, `MPON`, `pstore=0`. |
