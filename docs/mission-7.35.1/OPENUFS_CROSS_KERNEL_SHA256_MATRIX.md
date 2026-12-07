# Matriz Cruzada SHA-256 Linux `4.19.157` vs Linux `6.6.163` (`E8-U4-RO`) — Misión 7.35.1

**Región verificada:** `LBA 0..5` (`offset = 0`, `len = 24 576 B` — metadatos GPT estáticos, cero datos personales).  
**Identificación:** por topología SCSI (`0:0:0:0..5`), `SAMSUNG KM5P9001DM-B424 rev 0002`, `lbs = 4096 B`.

| SCSI ID | Bloque | `ro` (`BLKROGET`) | SHA-256 `4.19.157` (pre) | SHA-256 `6.6.163` (`12` ciclos × `3` pasadas) | Resultado |
|---|---|---:|---|---|---|
| `0:0:0:0` | `sda` | `1` | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` | **MATCH (`36/36`)** |
| `0:0:0:1` | `sdb` | `1` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **MATCH (`36/36`)** |
| `0:0:0:2` | `sdc` | `1` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **MATCH (`36/36`)** |
| `0:0:0:3` | `sdd` | `1` | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` | **MATCH (`36/36`)** |
| `0:0:0:4` | `sde` | `1` | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` | **MATCH (`36/36`)** |
| `0:0:0:5` | `sdf` | `1` | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` | **MATCH (`36/36`)** |
