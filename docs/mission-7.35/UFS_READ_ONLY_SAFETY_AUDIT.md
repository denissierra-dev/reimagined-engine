# Auditoría de Seguridad de Almacenamiento de Solo Lectura (`E6-UFS-RO`) — Misión 7.35

**Veredicto de seguridad:** **`PASS` — Cero rutas de escritura en espacio de usuario y protecciones kernel preservadas.**

---

## 1. Controles verificados en espacio de usuario ([`ufs_ro.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/src/ufs_ro.c) + [`security.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/src/security.c))

1. **Apertura exclusiva `O_RDONLY | O_NOFOLLOW`:** ningún `k_open()` sobre `/dev/sd*` utiliza `O_WRONLY`, `O_RDWR`, `O_CREAT` ni `O_TRUNC`.
2. **Validación de tipo y solo lectura a nivel de bloque:** antes de cualquier lectura se verifica `S_ISBLK(st.st_mode)`, se aplica `ioctl(BLKROSET, &1)` y se audita `BLKROGET`, `BLKSSZGET` (`4096 B`) y `BLKGETSIZE64` (coincidencia exacta con la capacidad esperada).
3. **Manifiesto inmutable compilado:** `ufs_ro_verify` **rechaza cualquier argumento** (`argc > 1 -> DENIED`); únicamente lee `offset = 0`, `len = 24 576 B` (`LBA 0..5`) en SCSI `0:0:0:0..5`.
4. **Prohibición por construcción (ausencia total de syscalls/ioctls mutantes):**
   - **Cero** `write()`/`pwrite()` a dispositivos de bloques.
   - **Cero** `BLKDISCARD` / `BLKSECDISCARD` / `BLKZEROOUT` (`UNMAP/DISCARD`).
   - **Cero** `SG_IO` (sin `FORMAT UNIT`, sin comandos SCSI arbitrarios, sin RPMB, sin modificación de descriptores UFS).
   - **Cero** `mount()` de particiones internas (únicamente `devtmpfs`/`proc`/`sysfs`/`debugfs`/`configfs`/`pstore`).
   - **Cero** `socket()`, `/dev/mem`, `/dev/kmem` ni shell privilegiada (`49/49` tests de seguridad en `test_host` PASS).
5. **Controles del kernel `6.6.163-00040-g63ab7e50eab6`:** ICE/cifrado inline deshabilitado (`CONFIG_SCSI_UFS_CRYPTO` sin definir), SMMU estrictamente activo (`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`, SID `0x100`), sin auto-montaje de rootfs.
