# Evaluación de Preparación para Misión 7.31 (`E8-U` — OpenUFS + Interconnect Stage I2)

**Veredicto independiente para Misión 7.31 (`E8-U`):** **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA Y MODO ESTRICTAMENTE SOLO LECTURA)**

---

## 1. Fundamento demostrado tras Misión 7.30

1. **Base común `E8-BASE` validada físicamente (`PASS`):** El kernel `6.6.163-00036-g6583ebc0fce8` arrancó en `+22 s`, completó `120 s` continuos con `0` desconexiones USB, `0` fallos SMMU, `0` deferred probes y `0` errores reales en `dmesg`.
2. **Drivers críticos UFS e Interconnect Stage I2 ya probados en registro (initcalls `= 0` en `E8_BASE_KERNEL_BOOT.log`):**
   - `ufshcd_core_init` → `0` (`58 usecs`)
   - `ufs_qcom_pltform_init` → `0` (`227 usecs`)
   - `qnoc_driver_init` ×4 (incluyendo `qnoc-sm6225`) → `0`
   - `CONFIG_SCSI=y`, `CONFIG_BLK_DEV_SD=y`, `CONFIG_PHY_QCOM_QMP_UFS=y`, `CONFIG_SCSI_UFS_CRYPTO=n`, `CONFIG_BLK_INLINE_ENCRYPTION=n`.
3. **Candidato `E8-U` ya empaquetado y validado offline (`4/4` motores `libufdt` PASS):**
   - [`boot-e8-u-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-u-linux-6.6.img) — SHA256 `66981a0ed9534fec98b002dc59cf5ec98d81d3dc52390c079cf27eda4ce3c824` (`14 966 784 B`, `+3 870 B` slack contra DTBO `E3-G`, `0` diff DTS).
   - Activa exclusivamente: `qcom,sm6225-{snoc,cnoc,bimc,clk-virt,mmrt-virt,mmnrt-virt}` (Stage I2, `ap_owned=false`), `&ufs_mem_phy` (PCS order A235M, `qref` XO, L4A/L18A) y `&ufs_mem_hc` (L24A/L11A, GPIO 113 reset, sin `iommus` no verificado, `interconnect-names = "ufs-ddr", "cpu-ufs"`).
4. **Seguridad de almacenamiento garantizada por el initramfs E6:** Allowlist de solo lectura (`no-block-mount`, sin `mkfs`, `blkdiscard` ni escritura a dispositivos de bloque).

---

## 2. Condiciones obligatorias para Misión 7.31

- Requiere **autorización expresa** del propietario antes de flashear `E8-U` + `dtbo-control-e3-g.img`.
- Mantener ICE deshabilitado y limitar la inspección a telemetría de solo lectura (`dmesg`, link startup UIC/DME, Gear/lanes/Rate, enumeración de LUNs `KM5P9001DM-B424`, errores DMA/SMMU y `qnoc-sm6225` probe).
- Preservar intactos `E7-TI`, `E8-BASE` y los respaldos Stock `4.19.157`.
- **OpenDisplay (`E8-D` / `E8-DU`) sigue `NO-GO`** hasta cerrar sus bloqueadores de hardware registrados en Misión 7.29.
