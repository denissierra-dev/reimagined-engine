# Informe de Regresiones `E8-U2` vs `E8` — Misión 7.31.1

| Elemento comparado | E8 (Run `47694863284`) | E8-U2 (Run `47703172899`) | Resultado |
|---|---|---|---|
| **Archivos modificados** | 36 parches sobre `v6.6.163` | +2 parches (`sm6225.c:1487`, `ufs-qcom.c:1069`) | Alcance estrictamente acotado (`+4/-2` líneas) |
| **`.config` resuelta** | `545e9c9d...` | `545e9c9d...` | **Idéntica (`0` cambio)** |
| **`Module.symvers` (`19 398`)** | `69a87c07...` | `69a87c07...` | **Idéntico (`0` cambio ABI)** |
| **`modules.order` / `modules.builtin`** | `a322e784...` / `be4f6952...` | `a322e784...` / `be4f6952...` | **Idénticos (`0` cambio)** |
| **5 DTBs + 2 `-symbols.dtb`** | `7f7ee046...` / `c74ec99d...` | `7f7ee046...` / `c74ec99d...` | **Idénticos byte-a-byte** |
| **Módulos `.ko` (`1 141`)** | `6.6.163-00036-g6583ebc0fce8` | `6.6.163-00038-ga3d3f55a2373` | Todos actualizados con `vermagic` exacto |
| **Drivers Interconnect en `Image`** | Solo `"qnoc-sm6115"` (duplicado) | `"qnoc-sm6115"` + `"qnoc-sm6225"` | **Defecto U2 corregido** |
| **`ufs_qcom_setup_clocks()`** | Deref `host->generic_phy` antes de `if (!host)` | `if (!host) return 0;` antes de `host->generic_phy` | **Defecto U3 corregido** |
| **Baselines `E7-TI`, `E8-BASE`, `E8-U`** | `60ebdb89...`, `c9308021...`, `66981a0e...` | Hashes verificados intactos | **`0` alteración** |

**Conclusión:** **`0` regresiones** respecto a E8; ambos defectos físicos de Misión 7.31 resueltos limpiamente.
