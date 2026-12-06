# Auditoría DMA, Coherencia y SMMU de UFS (`4804000.ufs`) — Misión 7.33.1

**Conclusión:** **Causa raíz confirmada en SMMU/IOMMU: con `CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y` activo en Linux 6.6.163, la supresión de `iommus = <&apps_smmu 0x100 0>;` en `sm6225-samsung-a235m-e8-u.dts` impidió registrar el Stream ID `0x100` en `c600000.iommu`, bloqueando el primer acceso DMA UTRL (`NOP OUT` UPIU).**

---

## 1. Hallazgos técnicos verificados

- **DMA mask:** `ufshcd_set_dma_mask()` ([`ufshcd.c:10526`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/core/ufshcd.c#L10526-L10535)) aplica `DMA_BIT_MASK(64)` sobre `MASK_64_ADDRESSING_SUPPORT`; las listas UTRD/UTMRD se asignan con `dmam_alloc_coherent()`.
- **Coherencia (`dma-coherent`):** ausente en `running.dts`, `sm6115.dtsi` y `aupad-linux` (no se añade).
- **IRQ `356` (`0x164`):** verificada operativa durante `E8-U3` porque `DME_LINKSTARTUP` (que espera interrupción UIC vía `ufshcd_intr`) completó sin error.
- **SMMU (`c600000.iommu`):**
  - En `E8-U3` `.config`: `CONFIG_ARM_SMMU=y`, **`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`**, `CONFIG_IOMMU_DEFAULT_DMA_STRICT=y`.
  - `dwc3 4e00000.usb` mantuvo `iommus` → `[0.782519] dwc3 4e00000.usb: Adding to iommu group 0` → DMA USB funcional.
  - `4804000.ufs` tenía `/delete-property/ iommus;` → nunca fue añadido a ningún grupo IOMMU → primer acceso DMA UTRL bloqueado por `sCR0.USFCFG=1` → 10 timeouts consecutivos (`-EAGAIN = -11`) en `ufshcd_verify_dev_init()`.
- **Solución limpia (sin desactivar SMMU):** restaurar la herencia de `iommus = <&apps_smmu 0x100 0>;` desde `sm6115.dtsi:1005` eliminando `/delete-property/ iommus;` en `sm6225-samsung-a235m-e8-u.dts`.
