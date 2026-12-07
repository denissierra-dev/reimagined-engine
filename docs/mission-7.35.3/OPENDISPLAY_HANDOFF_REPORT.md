# Informe de Entrega a OpenDisplay (Handoff desde OpenUFS Estable `E8-U5-RO`)

> **ESTADO:** Preparado para futura planificación. **NO INICIAR OPENDISPLAY NI FLASHEAR SIN AUTORIZACIÓN EXPRESA DEL USUARIO.**

---

## 1. Referencia estable congelada de OpenUFS (Solo Lectura)

Con la aprobación completa de **Misión 7.35.3 (S1–S4 PASS, `OPENUFS-STABLE-GO = GO`)**, queda congelado **`E8-U5-RO`** como primera referencia física estable de OpenUFS en modo de solo lectura para `SM-A235M` (`SM6225` / Khaje):

- **Kernel:** `6.6.163-00041-g660740a487d2` (`khaje-core/sm6225-6.6-e8` commit `42ea7f40d`, tree `335eb37c0a94c5db2d81e3d3b8c728da31d91273`, CI `e5cfc70`, run `47720357934`)
- **BOOT:** `first-boot/mission-7.35.2/candidates/boot-e8-u5-ro-linux-6.6.img`  
  `SHA-256: 28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a`
- **DTBO (`E3-G`):** `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **DTB base:** `sm6225-samsung-a235m-e8-u4-symbols.dtb` (`7e9f0e20faabeda4121fa14194364dd6da9f84c0a0273261f69c644394fa5ad2`)
- **Initramfs:** `initramfs-e6-ufs-ro.cpio.gz` (`05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e`)

### Garantías heredadas para la siguiente fase (OpenDisplay)
1. **Base común sana y verificada durante `734.91 s`:** 8/8 CPUs, Dual-ACM, 16 zonas TSENS (`30.8–35.9 °C`), 6/6 proveedores `qnoc-sm6225`, SMMU `c600000.iommu` activo (`DISABLE_BYPASS_BY_DEFAULT=y`), y OpenUFS estable con `0` errores UIC, `0` `host_reset`, `695.44 s` en `HIBERN8` y `252/252` SHA-256 `MATCH`.
2. **Aislamiento preservado:** Cualquier futuro candidato OpenDisplay (`E9-*`) deberá construirse como variante separada sobre el árbol congelado `335eb37c...`, manteniendo intactos `E8-U5-RO`, `E8-U4-RO`, `E8-BASE4` y los respaldos Stock `4.19.157`.
3. **Requisitos previos antes de habilitar MDSS/DSI/panel en OpenDisplay:**
   - Auditar relojes DISPCC/GCC, reguladores del panel (`s2dos05`/`s2dps01a01`/LDOs), GPIOs (`reset`, `te`, `panel-id`), SMMU SID de MDSS e Interconnect de display en `running.dts` vs `sm6225.dtsi`.
   - Mantener ICE deshabilitado, UFS en modo solo lectura y monitoreo continuo de TSENS.
   - Requerir autorización expresa de Denis antes de cualquier compilación de pruebas físicas o flasheo.
