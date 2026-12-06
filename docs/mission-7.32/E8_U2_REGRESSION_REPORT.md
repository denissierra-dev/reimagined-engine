# Informe de Regresiones `E8-BASE2` / `E8-U2` vs `E8-BASE` / `E8-U` — Misión 7.32

| Dimensión | `E8-BASE` (M7.30) / `E8-U` (M7.31) | `E8-BASE2` / `E8-U2` (M7.32) | Resultado |
|---|---|---|---|
| **Arranque Dual-ACM / U1** | PASS (`+8 s`, `8/8 CPUs`, `3.53 GB RAM`, `120 s`) | PASS (`+9 s`, `8/8 CPUs`, `3.53 GB RAM`, `160–199 s`) | **`0` regresiones** |
| **Interconnect `qnoc-sm6225`** | FAIL (`-EEXIST`, `0/6` proveedores, `deferred=2`) | **PASS registro (`0` `-EEXIST`, `6/6` proveedores `rc=0`, `deferred=0`)** | **Defecto M7.31 resuelto** |
| **Host UFS `ufs_qcom_setup_clocks()`** | FAIL (Kernel NULL pointer Oops en `E8-U`) | **PASS (`0` Oops; `4804000.ufs` llega a `ufs_qcom_init()`)** | **Defecto M7.31 resuelto** |
| **Voting RPM-SMD UFS (`xm_ufs_mem`/`qhs_ufs_mem_cfg`)** | No alcanzado en M7.31 | FAIL `-ENXIO (-6)` en `mas 167` / `slv 262` (nodos `qcom,ap-owned;`) | **Nuevo hallazgo aislado (2 líneas en `sm6225.c`)** |
| **Estabilidad / SMMU / pstore** | `0` panic/watchdog (`E8-BASE`); Oops en `E8-U` | **`0` Oops, `0` panic, `0` watchdog, `0` fallos SMMU, `pstore=0` en ambos** | **Mejora neta** |
| **Baselines y respaldos Stock** | Intactos | Verificados intactos (incl. hashes en partición vía KernelSU) | **`0` alteración** |
