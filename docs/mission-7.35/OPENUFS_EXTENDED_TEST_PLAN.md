# Plan de Validación Física Prolongada OpenUFS (`E8-U4-RO`) — Misión 7.35 (NO EJECUTADO)

**Prerrequisito:** Autorización expresa del usuario para flasheo único de `boot-e8-u4-ro-linux-6.6.img` (`67acb25f...`) + `dtbo-control-e3-g.img` (`2758b258...`).

---

## Fases planificadas (R1–R4)

1. **R1 — Arranque:** confirmar `6.6.163-00040-g63ab7e50eab6`, `8/8 CPUs`, RAM, Dual-ACM, `6/6` proveedores `qnoc-sm6225`, `4804000.ufs: Adding to iommu group 1`, `6/6` LUNs (`sda–sdf`) y `78` particiones GPT.
2. **R2 — Integridad de lectura (`ufs_ro_info` + `ufs_ro_verify`):**
   - Ejecutar `ufs_ro_verify` por `/dev/ttyACM1` (3 lecturas consecutivas `O_RDONLY` de `24 576 B` en cada una de las 6 LUNs).
   - Criterio de aceptación: **`passed=6/6`**, `consistent=YES`, `ref_match=MATCH` frente a `OPENUFS_REFERENCE_419_SHA256SUMS.txt`, `0` errores DMA/SMMU/SCSI.
3. **R3 — Estabilidad prolongada escalonada:**
   - **Ventana 1 (`120 s`):** 1 ciclo `ufs_ro_verify` cada `30 s` + telemetría Dual-ACM continua (UIC, SCSI, DMA, SMMU, RPM, TSENS, USB).
   - **Ventana 2 (`10 min`, solo si Ventana 1 = PASS total):** 1 ciclo `ufs_ro_verify` cada `60 s` (10 ciclos = `180` lecturas SHA-256 verificadas), monitorizando si reaparece el evento UIC `0x42` bajo actividad periódica.
4. **R4 — Recuperación obligatoria:** restaurar exclusivamente `boot.img` (`fdf58351...`) y `dtbo.img` (`9d490f7e...`) originales, verificar hashes de partición, `4.19.157-perf`, `sys.boot_completed=1`, `/proc/reset_reason` y `/sys/fs/pstore` vía KernelSU.

**Criterios de parada inmediata:** cualquier `MISMATCH` de SHA-256, error de lectura, fallo DMA/SMMU, error UIC fatal, Oops/panic/watchdog, indicio de escritura o anomalía térmica.
