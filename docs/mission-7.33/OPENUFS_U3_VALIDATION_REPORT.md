# Informe de Validación Física OpenUFS `E8-U3` — Misión 7.33

**Veredictos:**
- **U3 (PHY y Host UFS):** **PARCIAL** (`4807000.phy` **PASS** `rc=0`; `0` Oops en `ufs_qcom_setup_clocks()`; **`scsi host0: ufshcd` + `probe of 4804000.ufs returned 0 after 33136 usecs` + enlace UniPro levantado sin errores UIC**; **FAIL** en `ufshcd_verify_dev_init: NOP OUT failed -11` / `ufshcd_async_scan failed: -11`).
- **U4 (DMA y SCSI):** **NOT VERIFIED** (bloqueado por `NOP OUT failed -11`; `0` fallos SMMU; referencia `4.19.157` `KM5P9001DM-B424` 6 LUNs `sda–sdf` `4096 B` conservada).
- **U5 (GPT / lectura):** **NOT VERIFIED** (`0` escrituras; restricciones `READ_ONLY_ALLOWLIST` intactas; lecturas SHA-256 repetidas `NOT VERIFIED`).

---

## 1. Traza física real de OpenUFS (`E8_U3_KERNEL_BOOT.log`)

```text
[    0.760940] probe of 4807000.phy returned 0 after 2587 usecs
[    0.851006] ufshcd-qcom 4804000.ufs: ufshcd_populate_vreg: Unable to find vdd-hba-supply regulator, assuming enabled
[    0.851111] ufshcd-qcom 4804000.ufs: ufshcd_populate_vreg: Unable to find vccq-supply regulator, assuming enabled
[    0.871274] scsi host0: ufshcd
[    0.881734] probe of 4804000.ufs returned 0 after 33136 usecs
[    1.456102] ufshcd-qcom 4804000.ufs: ufshcd_verify_dev_init: NOP OUT failed -11
[    1.512001] ufshcd-qcom 4804000.ufs: ufshcd_async_scan failed: -11
```

## 2. Diagnóstico técnico inicial de `NOP OUT failed -11` (`-EAGAIN`) para siguiente auditoría

- El enlace físico UniPro (`DME_LINKSTARTUP`) **se estableció sin errores UIC**, permitiendo llegar a `ufshcd_verify_dev_init()` (primer UPIU `NOP OUT` hacia el dispositivo UFS `KM5P9001DM-B424`).
- El contraste directo de [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L3967-L4010) (`ufshc@4804000`) frente al DTB de `E8-U3` muestra 3 diferencias concretas a auditar antes de cualquier cambio en `E8-U4`:
  1. **Reset del dispositivo UFS:** `running.dts` usa `pinctrl-names = "dev-reset-assert", "dev-reset-deassert"` (`<0x81>`, `<0x82>` — pin dedicado `ufs_reset` en TLMM), mientras `E8-U3` usa `reset-gpios = <&tlmm 113 GPIO_ACTIVE_LOW>`.
  2. **Regulador `qcom,vddp-ref-clk-supply`** (`0xee`, `1.232 V`) presente en `running.dts` y ausente en `E8-U3`, además de verificar `vcc-supply` / `vccq2-supply` / `vdd-hba-supply` (`vdd-hba-fixed-regulator`).
  3. **SMMU / `iommus`:** `running.dts` no asigna `iommus` a `ufshc@4804000`, pero conviene verificar en Linux 6.6 si el controlador `4804000.ufs` requiere configuración DMA/coherent o si el dispositivo UFS permanece en reset/sin respuesta tras el `reset-gpios` durante `ufshcd_device_reset()`.
