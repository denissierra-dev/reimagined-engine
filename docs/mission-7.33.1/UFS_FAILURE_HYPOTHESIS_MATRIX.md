# Matriz de Hipótesis de Fallo `NOP OUT -11` — Misión 7.33.1

| # | Hipótesis | Evidencia obtenida | Clasificación | Acción en `E8-U4` |
|---|---|---|---|---|
| **H1** | **Bloqueo DMA en `apps_smmu` (`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y` + `/delete-property/ iommus;`)** | `.config` confirma `DISABLE_BYPASS_BY_DEFAULT=y`; `E8-U3` eliminó `iommus = <&apps_smmu 0x100 0>;`; `DME_LINKSTARTUP` (MMIO) pasó y el primer DMA UTRL (`NOP OUT`) dio timeout 10/10 veces; `aupad-linux` SM6225 usa `iommus = <&apps_smmu 0x100 0>;` a `542 MB/s`. | **CONFIRMADA (Causa raíz primaria)** | **Corregida:** eliminar `/delete-property/ iommus;` en `sm6225-samsung-a235m-e8-u.dts` (1 línea, SMMU activo). |
| **H2** | Reset UFS incompatible (`reset-gpios = <&tlmm 113 GPIO_ACTIVE_LOW>` vs `pinctrl ufs_reset`) | Ambos apuntan a `0x578000`/`0x578004` con polaridad equivalente; `DME_LINKSTARTUP` pasó; validado en `aupad-linux`. | **DESCARTADA** | Sin cambios. |
| **H3** | Falta `qcom,vddp-ref-clk-supply` o desajuste de reguladores | `qcom,vddp-ref-clk-supply` = `pm6125_l18` (`1.232 V`), ya habilitado como `vdda-pll-supply`; todos los rieles coinciden con KernelSU `4.19.157`. | **DESCARTADA** | Sin cambios. |
| **H4** | Fallo de IRQ `356` o Interconnect `qnoc-sm6225` | `DME_LINKSTARTUP` usó IRQ `356` con éxito; `6/6` proveedores `qnoc-sm6225` en `rc=0`, `0` `-ENXIO`. | **DESCARTADA** | Sin cambios. |
| **H5** | Falta `dma-coherent` o error de DMA mask | Ausente en `running.dts`, `sm6115.dtsi` y `aupad-linux`; `ufshcd_set_dma_mask()` configura 64-bit. | **DESCARTADA** | Sin cambios. |
