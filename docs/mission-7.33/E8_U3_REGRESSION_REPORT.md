# Informe de Regresiones `E8-BASE3` / `E8-U3` vs `E8-BASE2` / `E8-U2` — Misión 7.33

| Dimensión | `E8-BASE2` / `E8-U2` (M7.32) | `E8-BASE3` / `E8-U3` (M7.33) | Resultado |
|---|---|---|---|
| **Arranque Dual-ACM / U1** | PASS (`160–199 s`, `8/8 CPUs`, `3.53 GB RAM`) | PASS (`120–172 s`, `8/8 CPUs`, `3.53 GB RAM`) | **`0` regresiones** |
| **Interconnect `qnoc-sm6225` (U2)** | Binding `6/6` PASS; voting UFS FAIL `-ENXIO` | **`PASS 100 %`: `6/6` PASS, `0` `-EEXIST`, `0` `-ENXIO`, voting UFS OK** | **Defecto M7.32 resuelto** |
| **Host UFS `4804000.ufs` (U3)** | Abortó en `ufs_qcom_init()` con `-ENXIO` | **`scsi host0: ufshcd` + `probe=0` (`33.1 ms`) + enlace UniPro OK**; falla en `NOP OUT -11` | **Avance histórico** |
| **Estabilidad / SMMU / pstore** | `0` Oops, `0` panic, `0` SMMU, `pstore=0` | `0` Oops, `0` panic, `0` SMMU, `pstore=0` | **`0` regresiones** |
| **Respaldos Stock `4.19.157`** | Verificados vía KernelSU | Verificados vía KernelSU tras ambas pruebas | **`0` alteración** |
