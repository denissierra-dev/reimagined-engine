# Informe del Initramfs `E6-UFS-RO` (`initramfs-e6-ufs-ro.cpio.gz`) — Misión 7.35

**Archivo:** [`initramfs-e6-ufs-ro.cpio.gz`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/initramfs-e6-ufs-ro.cpio.gz) (`18 444 B`, SHA-256 `05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e`)  
**Binario PID 1:** ELF 64-bit AArch64 freestanding estático (`-nostdlib -static -Os -Wall -Wextra -Werror`, `66 216 B` stripped, `0` dependencias libc).

---

## 1. Cambios respecto al initramfs E6 original (preservado intacto)

- Nuevo módulo autocontenido [`ufs_ro.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/src/ufs_ro.c) / [`ufs_ro.h`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/src/ufs_ro.h) integrado en [`diag_core.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/src/diag_core.c):
  - **`ufs_ro_info`:** inventario sysfs de solo lectura de las 6 LUNs resueltas dinámicamente desde `/sys/bus/scsi/devices/0:0:0:0..5/block/`.
  - **`ufs_ro_verify`:** verificación `O_RDONLY` en 3 pasadas consecutivas (`k_pread`) con cálculo SHA-256 FIPS 180-4 propio en C, verificación `BLKROSET`/`BLKROGET`/`BLKSSZGET`/`BLKGETSIZE64`, medición de latencia (`µs`) y comparación directa contra la tabla inmutable de hashes `4.19.157`.
- **Verificación unitaria y criptográfica:**
  - Suite `test_host`: **`49 PASS, 0 FAIL`** (incluyendo todos los bloqueos de seguridad de E6).
  - Vectores FIPS 180-4 (`""`, `"abc"`, y buffer secuencial de `24 576 B` `0bdd6a02...`): **coincidencia 100 % exacta con Python `hashlib.sha256`**.
