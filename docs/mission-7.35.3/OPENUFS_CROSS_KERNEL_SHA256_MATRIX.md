# Matriz Cruzada SHA-256 OpenUFS (`4.19.157` vs `E8-U5-RO 6.6.163` vs Post-Restauración `4.19.157`) — Misión 7.35.3

Regiones verificadas: exclusivamente metadatos GPT estáticos (`LBA 0..5`, `off = 0`, `len = 24 576 B`, `lbs = 4096 B`) en las 6 LUNs de `SAMSUNG KM5P9001DM-B424 rev 0002` (`O_RDONLY`, `ro=1`).

| LUN | Bloque | Referencia Samsung `4.19.157` (M7.35) | `E8-U5-RO` `6.6.163-00041` (`14` ciclos × `3` = `42` lecturas/LUN) | Post-Restauración `4.19.157` (S4 KernelSU) | Veredicto |
|---:|---|---|---|---|---|
| 0 | `sda` | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` (`42/42` MATCH) | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` | **EXACT MATCH** |
| 1 | `sdb` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` (`42/42` MATCH) | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **EXACT MATCH** |
| 2 | `sdc` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` (`42/42` MATCH) | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **EXACT MATCH** |
| 3 | `sdd` | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` (`42/42` MATCH) | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` | **EXACT MATCH** |
| 4 | `sde` | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` (`42/42` MATCH) | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` | **EXACT MATCH** |
| 5 | `sdf` | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` (`42/42` MATCH) | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` | **EXACT MATCH** |

- **Total de lecturas verificadas bajo Linux `6.6.163-00041`:** **`252/252` `MATCH`** (`0` `MISMATCH`, `0` lecturas incompletas, `0` errores).
- **Integridad post-restauración:** **`6/6` `EXACT MATCH`** en Android `4.19.157-perf`.
