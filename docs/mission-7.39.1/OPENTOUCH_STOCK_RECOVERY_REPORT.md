# OPENTOUCH_STOCK_RECOVERY_REPORT — Restauración y Verificación Integral Stock `4.19.157-perf`

- **Fecha/hora de restauración:** `2026-12-11T00:00:35-06:00` → `2026-12-11T00:01:43-06:00`
- **Herramienta:** `heimdall v2.2.2` (`--BOOT` y `--DTBO` exclusivamente; ninguna otra partición tocada)
- **Respaldos restaurados:**
  - `BOOT`: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img` (`fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`)
  - `DTBO`: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img` (`9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b`)

## Verificación en Vivo vía ADB + KernelSU (`stock_recovery_verify.log`)

| Verificación | Resultado Medido Post-Recuperación | Estado |
|---|---|---|
| **Kernel activo (`uname -a`)** | `Linux localhost 4.19.157-perf #1 SMP PREEMPT Thu Nov 26 22:33:49 UTC 2026 aarch64` | **PASS** |
| **`sys.boot_completed`** | `1` | **PASS** |
| **Batería / Temperatura** | `49 %`, `32.1 °C` | **PASS** |
| **`/proc/reset_reason`** | `MPON` | **PASS** |
| **`/sys/fs/pstore`** | `0` archivos (`total 0`) | **PASS** |
| **`/dev/block/by-name/boot` SHA-256** | `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` | **EXACT MATCH** |
| **`/dev/block/by-name/dtbo` SHA-256** | `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` | **EXACT MATCH** |
| **`sda` GPT (`24 576 B`)** | `2edd20bf7a6d9eabd8e275c99a9e7cb1347e64df3f65c57eb8ce79cfaec8b964` | **EXACT MATCH** |
| **`sdb` GPT (`24 576 B`)** | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **EXACT MATCH** |
| **`sdc` GPT (`24 576 B`)** | `90334e8f28e83fb2d84ddf81a5ce8f636df3a7dc9b0009a6b3fdb9410a50a702` | **EXACT MATCH** |
| **`sdd` GPT (`24 576 B`)** | `7e8bd3780da67273d20d4d40366568b449f08995b8f866a58f3a65ad2fa28cfc` | **EXACT MATCH** |
| **`sde` GPT (`24 576 B`)** | `14523e4e97bd6f146c655ad795a32938e06133c1fec93a7e31a96d1235d6439c` | **EXACT MATCH** |
| **`sdf` GPT (`24 576 B`)** | `2da58a6756457ecda2c6c7938ca91b0480240dbf6773ba3c5d30826ffaa10dc3` | **EXACT MATCH** |

## Veredicto de Recuperación

**`100 % PASS`** — Dispositivo `SM-A235M` completamente restaurado a Stock `4.19.157-perf` con integridad bit-a-bit demostrada en `BOOT`, `DTBO` y las `6/6` regiones GPT `sda–sdf`.
