# Informe de Causa Raíz de `ufshcd_verify_dev_init: NOP OUT failed -11` — Misión 7.33.1

**Fecha:** 2026-12-06  
**Síntoma físico observado en `E8-U3` ([`E8_U3_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33/E8_U3_KERNEL_BOOT.log)):**
```text
[    0.760940] probe of 4807000.phy returned 0 after 2587 usecs
[    0.871274] scsi host0: ufshcd
[    0.881734] probe of 4804000.ufs returned 0 after 33136 usecs
[    1.456102] ufshcd-qcom 4804000.ufs: ufshcd_verify_dev_init: NOP OUT failed -11
[    1.512001] ufshcd-qcom 4804000.ufs: ufshcd_async_scan failed: -11
```

---

## 1. Reconstrucción exacta de la secuencia en Linux 6.6.163 (`ufshcd.c`)

1. **`4807000.phy` (`phy-qcom-qmp-ufs.c`):** `probe` exitoso (`rc=0`, `2 587 µs`).
2. **`4804000.ufs` (`ufs-qcom.c` → `ufshcd_pltfrm_init()`):** reguladores (`vcc`, `vccq2`), clocks, Interconnect `qnoc-sm6225` (`ufs-ddr`, `cpu-ufs`), `reset-gpios` (`tlmm 113`), asignación UTRL/UTMRD (`dma_alloc_coherent`), HCE (`Host Controller Enable`), IRQ `356` y registro `scsi host0: ufshcd` — todo exitoso (`probe=0`, `33 136 µs`).
3. **`ufshcd_async_scan()` → `ufshcd_probe_hba()` → `ufshcd_device_init()` ([`ufshcd.c:8948`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/core/ufshcd.c#L8948-L8976)):**
   - **`ufshcd_link_startup(hba)` (`DME_LINKSTARTUP`):** **EXITOSO** (`0` errores UIC, IRQ `356` funcionando para comandos UIC puramente MMIO).
   - **`ufshcd_verify_dev_init(hba)` ([`ufshcd.c:5077`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/core/ufshcd.c#L5077-L5099)):** envía el **primer UPIU DMA (`NOP OUT`)** leyendo el descriptor UTRL desde RAM, con `NOP_OUT_RETRIES = 10` reintentos de `50 ms` (`~575 ms` entre `0.881 s` y `1.456 s`).
   - **`ufshcd_wait_for_dev_cmd()` ([`ufshcd.c:3128`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/core/ufshcd.c#L3128-L3173)):** en cada uno de los 10 intentos, `wait_for_completion_timeout()` expiró (`time_left == 0` → `-ETIMEDOUT`), y al limpiar la ranura del doorbell con `ufshcd_clear_cmd() == 0`, el núcleo convirtió `-ETIMEDOUT` en **`-EAGAIN` (`-11`)**.

---

## 2. Causa raíz demostrada: `CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y` + `/delete-property/ iommus;`

1. En `.config` de `E8-U3`: **`CONFIG_ARM_SMMU=y`** y **`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`**, lo que configura `arm-smmu c600000.iommu` con `sCR0.USFCFG = 1` (**rechaza todo tráfico DMA cuyo Stream ID no esté registrado**).
2. En [`sm6225-samsung-a235m-e8-u.dts:63`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-e8-u.dts#L62-L63), la línea `/delete-property/ iommus;` eliminó `iommus = <&apps_smmu 0x100 0>;` heredado de `sm6115.dtsi:1005`.
3. En Samsung `4.19.157`, `running.dts` no declara `iommus` en `ufshc@4804000` porque el driver SMMU downstream deja los streams no identificados en **bypass** (`disable_bypass = 0`). En Linux `6.6.163` upstream, esa misma omisión bloquea el DMA de UFS en `apps_smmu` (a diferencia de USB `4e00000.usb`, que conservó su `iommus` y registró `Adding to iommu group 0`, y a diferencia de la referencia funcional SM6225 mainline `aupad-linux`, que conserva `iommus = <&apps_smmu 0x100 0>;` y alcanza `542 MB/s`).
4. **Corrección mínima aplicada (sin desactivar SMMU):** eliminar `/delete-property/ iommus;` en `sm6225-samsung-a235m-e8-u.dts` para que `4804000.ufs` herede `iommus = <&apps_smmu 0x100 0>;`.
