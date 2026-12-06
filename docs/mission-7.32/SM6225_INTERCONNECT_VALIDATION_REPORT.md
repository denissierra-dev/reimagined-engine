# Informe de Validación de Interconnect Nativo SM6225 (`E8-BASE2` / `E8-U2`) — Misión 7.32

**Veredicto U2:** **PARCIAL — `PASS` en registro y binding `6/6` proveedores (`qnoc-sm6225`, `0` `-EEXIST`), `FAIL` en voting RPM-SMD de dos nodos UFS (`mas 167`, `slv 262` → `-ENXIO`)**

---

## 1. Validación física lograda (`E8-BASE2` y `E8-U2`)

1. **Coexistencia `qnoc-sm6115` + `qnoc-sm6225`:** `4/4` `qnoc_driver_init` = `0`, **`0` errores `-EEXIST`**, `drivers=977` (+1 frente a M7.30/M7.31).
2. **Binding efectivo de los 6 proveedores SM6225 (`E8_U2_KERNEL_BOOT.log`):**
   - `[0.713515]` `probe of 4480000.interconnect returned 0 after 13005 usecs` (`bimc`)
   - `[0.830832]` `probe of 1880000.interconnect:interconnect-clk returned 0 after 4271 usecs` (`clk-virt`)
   - `[0.833522]` `probe of 1880000.interconnect:interconnect-mmrt returned 0 after 1901 usecs` (`mmrt-virt`)
   - `[0.836526]` `probe of 1880000.interconnect:interconnect-mmnrt returned 0 after 2521 usecs` (`mmnrt-virt`)
   - `[0.836634]` `probe of 1880000.interconnect returned 0 after 34959 usecs` (`system-noc`)
   - `[0.839851]` `probe of 1900000.interconnect returned 0 after 2794 usecs` (`config-noc`)
3. **Comunicación RPM-SMD:** `qcom_interconnect_rpm_smd_driver_init` = `0` (`583 µs`); todos los demás nodos gestionados por RPM votaron sin error. `deferred: 0`.

---

## 2. Causa raíz exacta del `-ENXIO (-6)` en las rutas UFS

En [`E8_U2_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32/E8_U2_KERNEL_BOOT.log):
```text
<3>[    0.824015] qcom_icc_rpm_smd_send mas 167 error -6
<3>[    0.839747] qcom_icc_rpm_smd_send slv 262 error -6
<3>[    0.853644] qcom_icc_rpm_smd_send mas 167 error -6
<3>[    0.854555] qcom_icc_rpm_smd_send mas 167 error -6
<3>[    0.854635] ufshcd-qcom 4804000.ufs: failed to set bandwidth request: -6
```

**Evidencia primaria contrastada con `running.dts` (Samsung `4.19.157`) y upstream Linux `6.6.163` (`sm6115.c`):**
1. En [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7714-L7729) (`mas_xm_ufs_mem`) y [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L8113-L8122) (`slv_qhs_ufs_mem_cfg`), **ambos nodos tienen la propiedad `qcom,ap-owned;`**, exactamente igual que `mas_xm_usb3_0` y `slv_qhs_usb3`.
2. En upstream Linux `6.6.163` [`drivers/interconnect/qcom/sm6115.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6115.c#L591-L602) (`xm_usb3_0`) y [`sm6115.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6115.c#L1022-L1029) (`qhs_usb3`), **todos los nodos `qcom,ap-owned` llevan `.mas_rpm_id = -1` y `.slv_rpm_id = -1`** porque no existen como recursos RPM-SMD en el firmware RPM (solo los saltos intermedios gestionados por RPM como `slv_anoc_snoc`, `mas_snoc_bimc`, `ebi`, `mas_snoc_cnoc` reciben votos RPM-SMD).
3. En [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1206-L1225), `xm_ufs_mem` tenía `.mas_rpm_id = 167` y `qhs_ufs_mem_cfg` tenía `.slv_rpm_id = 262`, provocando que `qcom_icc_rpm_smd_send()` enviara peticiones RPM-SMD inexistentes al firmware RPM, que respondió `-ENXIO (-6)`.

**Corrección requerida para siguiente iteración (`E8-U3`):** establecer `.mas_rpm_id = -1` en `xm_ufs_mem` y `.slv_rpm_id = -1` en `qhs_ufs_mem_cfg` (y auditar `gpu_vert` `165`/`266` respecto a `qcom,ap-owned;` en `running.dts`), preservando intacta la topología de enlaces `xm_ufs_mem -> slv_anoc_snoc -> bimc/ebi` y `mas_snoc_cnoc -> qhs_ufs_mem_cfg`.
