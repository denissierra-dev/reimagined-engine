# Validación Física del Interconnect Nativo SM6225 y RPM-SMD (`E8-BASE3` / `E8-U3`) — Misión 7.33

**Veredicto U2:** **`PASS` COMPLETO EN SILICIO REAL**

---

## 1. Evidencia física directa ([`E8_U3_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33/E8_U3_KERNEL_BOOT.log))

1. **Coexistencia y binding de los 6 proveedores SM6225 (`0` `-EEXIST`):**
   - `[0.711968]` `probe of 4480000.interconnect returned 0 after 13275 usecs` (`bimc`)
   - `[0.833071]` `probe of 1880000.interconnect:interconnect-clk returned 0 after 2590 usecs` (`clk-virt`)
   - `[0.835642]` `probe of 1880000.interconnect:interconnect-mmrt returned 0 after 1831 usecs` (`mmrt-virt`)
   - `[0.839050]` `probe of 1880000.interconnect:interconnect-mmnrt returned 0 after 2716 usecs` (`mmnrt-virt`)
   - `[0.839160]` `probe of 1880000.interconnect returned 0 after 34693 usecs` (`system-noc`)
   - `1900000.interconnect` (`config-noc`) enlazado con éxito (`deferred: 0`).
2. **Desaparición total de `-ENXIO` y prueba funcional real de voting RPM-SMD:**
   - **`0` líneas `qcom_icc_rpm_smd_send ... error -6`** (vs `8` errores `-ENXIO` en `E8-U2`).
   - **`0` advertencias `sync_state() pending due to 4804000.ufs`** (`of_platform_sync_state_init` completó en `114 516 µs` limpiamente).
   - **Prueba funcional (no mera ausencia de error):** `4804000.ufs` resolvió sus dos rutas `interconnect-names = "ufs-ddr", "cpu-ufs"`, invocó `ufs_qcom_set_bus_vote()` agregando y votando los saltos gestionados por RPM (`slv_anoc_snoc` → `mas_snoc_bimc` → `ebi` y `mas_snoc_cnoc`) sobre RPM-SMD con `rc = 0`, superando `ufshcd_variant_hba_init()` y registrando **`scsi host0: ufshcd`** (`probe of 4804000.ufs returned 0 after 33136 usecs`).
