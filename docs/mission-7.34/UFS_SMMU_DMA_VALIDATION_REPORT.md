# Informe de Validación Física SMMU y DMA de UFS (`E8-U4`) — Misión 7.34

**Veredicto SMMU/DMA (`4804000.ufs`, SID `0x100`):** **`PASS` EN SILICIO REAL (`SM-A235M`)**

---

## 1. Evidencia directa en `SM-A235M` ([`E8_U4_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.34/E8_U4_KERNEL_BOOT.log))

- `CONFIG_ARM_SMMU=y`, `CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`, `CONFIG_IOMMU_DEFAULT_DMA_STRICT=y` activos durante toda la prueba.
- `[0.795899] dwc3 4e00000.usb: Adding to iommu group 0` (SID `0x120`).
- **`[0.865148] ufshcd-qcom 4804000.ufs: Adding to iommu group 1`** (SID `0x100`, exclusivo y sin conflictos).
- **Mapeos DMA UTRL/UTMRD operativos:** `NOP OUT` / `NOP IN` completó sin ningún `-EAGAIN` (`-11`), permitiendo la inicialización completa de `SAMSUNG KM5P9001DM-B424 rev 0002`, la lectura de los 6 LUNs y la lectura automática de las 78 particiones GPT.
- **Fallos SMMU / DMA:** **`0`** en toda la ventana de `120 s` (`uptime 144.30 s`).
