# Informe de Regresiones `E8-BASE4` / `E8-U4` vs `E8-BASE3` / `E8-U3` — Misión 7.34

| Dimensión | `E8-BASE3` / `E8-U3` (M7.33) | `E8-BASE4` / `E8-U4` (M7.34) | Resultado |
|---|---|---|---|
| **Arranque Dual-ACM / U1** | PASS (`120–172 s`, `8/8 CPUs`, `3.53 GB RAM`) | PASS (`120–144 s`, `8/8 CPUs`, `3.53 GB RAM`) | **`0` regresiones** |
| **Interconnect SM6225 (U2)** | PASS (`6/6` `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`) | PASS (`6/6` `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`) | **`0` regresiones** |
| **SMMU + `NOP OUT` (U3)** | FAIL (`NOP OUT failed -11` por falta de `iommus`) | **PASS (`iommu group 1`, SID `0x100`, `NOP IN` OK, `0` `-EAGAIN`)** | **Defecto M7.33 resuelto** |
| **Enumeración LUNs (U4)** | NOT VERIFIED | **PASS (`6/6` LUNs + `3` WLUNs, `100 %` exacto vs `4.19.157`)** | **Hito completado** |
| **Reconocimiento GPT (U5)** | NOT VERIFIED | **PASS (`78` particiones GPT, `0` escrituras, `READ_ONLY_ALLOWLIST`)** | **Hito completado** |
| **Estabilidad / Oops / SMMU / pstore** | `0` Oops, `0` panic, `0` SMMU, `pstore=0` | `0` Oops, `0` panic, `0` SMMU, `pstore=0` | **`0` regresiones** |
