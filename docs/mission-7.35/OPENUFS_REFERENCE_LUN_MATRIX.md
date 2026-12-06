# Matriz de Referencia de LUNs OpenUFS (`4.19.157` vía KernelSU) — Misión 7.35

**Dispositivo físico:** `SAMSUNG KM5P9001DM-B424 rev 0002` (SCSI host `0:0:0:0..5`)  
**Región autorizada por LUN:** `offset = 0`, `len = 24 576 B` (`LBA 0..5`, `6 × 4096 B` — Protective MBR + cabecera GPT primaria + tabla de entradas GPT estática).  
**Consistencia en `4.19.157`:** `3/3` lecturas consecutivas idénticas en las 6 LUNs (`CONSISTENT=OK`).

| SCSI ID | Bloque (`4.19.157`) | Sectores (`512 B`) | Bloques (`4096 B`) | `RO` | Offset / Len | SHA-256 de referencia (`3x` consistente) |
|---|---|---:|---:|---:|---|---|
| `0:0:0:0` | `sda` | `123 838 464` | `15 479 808` (`63.4 GB`) | `0` | `0 / 24 576 B` | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` |
| `0:0:0:1` | `sdb` | `16 384` | `2 048` (`8.00 MiB`) | `1` | `0 / 24 576 B` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` |
| `0:0:0:2` | `sdc` | `16 384` | `2 048` (`8.00 MiB`) | `1` | `0 / 24 576 B` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` |
| `0:0:0:3` | `sdd` | `8 192` | `1 024` (`4.00 MiB`) | `0` | `0 / 24 576 B` | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` |
| `0:0:0:4` | `sde` | `1 048 576` | `131 072` (`512 MiB`) | `1` | `0 / 24 576 B` | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` |
| `0:0:0:5` | `sdf` | `16 384` | `2 048` (`8.00 MiB`) | `1` | `0 / 24 576 B` | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` |
