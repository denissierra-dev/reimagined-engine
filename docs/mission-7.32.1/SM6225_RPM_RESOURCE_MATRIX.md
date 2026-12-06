# Matriz de Recursos AP/RPM — Interconnect SM6225 (`sm6225.c` vs `running.dts`) — Misión 7.32.1

Total de nodos auditados en `drivers/interconnect/qcom/sm6225.c`: **93** (cruzados contra `running.dts` del dispositivo `SM-A235M`, `Linux 4.19.157`).

| Nodo (`sm6225.c`) | ID interno | Propiedad `running.dts` | `mas_rpm_id` (`sm6225.c`) | `slv_rpm_id` (`sm6225.c`) | Evidencia `running.dts` | Estado / Discrepancia |
|---|---|---|---:|---:|---|---|
| `apps_proc` | `SM6225_MASTER_AMPSS_M0` | AP-owned (`qcom,ap-owned`) | `0` | `-1` | `mas_apps_proc` (dts mas=0, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `mas_snoc_bimc_rt` | `SM6225_MASTER_SNOC_BIMC_RT` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `mas_snoc_bimc_nrt` | `SM6225_MASTER_SNOC_BIMC_NRT` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `mas_snoc_bimc` | `SM6225_MASTER_SNOC_BIMC` | Virtual / `sm6115` heredado | `3` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qnm_gpu` | `SM6225_MASTER_GRAPHICS_3D` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qnm_gpu` (dts mas=6, slv=-1) | OK |
| `tcu_0` | `SM6225_MASTER_TCU_0` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_tcu_0` (dts mas=102, slv=-1) | OK |
| `qup0_core_master` | `SM6225_MASTER_QUP_CORE_0` | RPM-managed | `170` | `-1` | `mas_qup_core_master_0` (dts mas=170, slv=-1) | OK |
| `crypto_c0` | `SM6225_MASTER_CRYPTO_CORE0` | AP-owned (`qcom,ap-owned`) | `23` | `-1` | `mas_crypto_c0` (dts mas=23, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `mas_snoc_cnoc` | `SM6225_MASTER_SNOC_CNOC` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `xm_dap` | `SM6225_MASTER_QDSS_DAP` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_xm_dap` (dts mas=49, slv=-1) | OK |
| `qnm_camera_nrt` | `SM6225_MASTER_CAMNOC_SF` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qnm_camera_nrt` (dts mas=172, slv=-1) | OK |
| `qxm_venus0` | `SM6225_MASTER_VIDEO_P0` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qxm_venus0` (dts mas=9, slv=-1) | OK |
| `qxm_venus_cpu` | `SM6225_MASTER_VIDEO_PROC` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qxm_venus_cpu` (dts mas=168, slv=-1) | OK |
| `qnm_camera_rt` | `SM6225_MASTER_CAMNOC_HF` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qnm_camera_rt` (dts mas=173, slv=-1) | OK |
| `qxm_mdp0` | `SM6225_MASTER_MDP_PORT0` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qxm_mdp0` (dts mas=8, slv=-1) | OK |
| `qhm_snoc_cfg` | `SM6225_MASTER_SNOC_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhm_tic` | `SM6225_MASTER_TIC` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qhm_tic` (dts mas=51, slv=-1) | OK |
| `mas_anoc_snoc` | `SM6225_MASTER_ANOC_SNOC` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `mas_bimc_snoc` | `SM6225_MASTER_BIMC_SNOC` | Virtual / `sm6115` heredado | `21` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qxm_pimem` | `SM6225_MASTER_PIMEM` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qxm_pimem` (dts mas=113, slv=-1) | OK |
| `qhm_qdss_bam` | `SM6225_MASTER_QDSS_BAM` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_qhm_qdss_bam` (dts mas=19, slv=-1) | OK |
| `qhm_qpic` | `SM6225_MASTER_QPIC` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhm_qup0` | `SM6225_MASTER_QUP_0` | AP-owned (`qcom,ap-owned`) | `166` | `-1` | `mas_qhm_qup0` (dts mas=166, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `qxm_ipa` | `SM6225_MASTER_IPA` | AP-owned (`qcom,ap-owned`) | `59` | `-1` | `mas_qxm_ipa` (dts mas=59, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `xm_qdss_etr` | `SM6225_MASTER_QDSS_ETR` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_xm_qdss_etr` (dts mas=31, slv=-1) | OK |
| `xm_sdc1` | `SM6225_MASTER_SDCC_1` | AP-owned (`qcom,ap-owned`) | `33` | `-1` | `mas_xm_sdc1` (dts mas=33, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `xm_sdc2` | `SM6225_MASTER_SDCC_2` | AP-owned (`qcom,ap-owned`) | `35` | `-1` | `mas_xm_sdc2` (dts mas=35, slv=-1) | **DISCREPANCIA PENDIENTE (documentada, no modificada)** |
| `xm_usb3_0` | `SM6225_MASTER_USB3` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `mas_xm_usb3_0` (dts mas=32, slv=-1) | OK |
| `ebi` | `SM6225_SLAVE_EBI_CH0` | RPM-managed | `-1` | `0` | `slv_ebi` (dts mas=-1, slv=0) | OK |
| `slv_bimc_snoc` | `SM6225_SLAVE_BIMC_SNOC` | RPM-managed | `-1` | `2` | `slv_bimc_snoc` (dts mas=-1, slv=2) | OK |
| `qup0_core_slave` | `SM6225_SLAVE_QUP_CORE_0` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_ahb2phy_usb` | `SM6225_SLAVE_AHB2PHY_USB` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_apss_throttle_cfg` | `SM6225_SLAVE_APSS_THROTTLE_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_bimc_cfg` | `SM6225_SLAVE_BIMC_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_bimc_cfg` (dts mas=-1, slv=56) | OK |
| `qhs_boot_rom` | `SM6225_SLAVE_BOOT_ROM` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_camera_nrt_throttle_cfg` | `SM6225_SLAVE_CAMERA_NRT_THROTTLE_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_camera_nrt_throttle_cfg` (dts mas=-1, slv=271) | OK |
| `qhs_camera_rt_throttle_cfg` | `SM6225_SLAVE_CAMERA_RT_THROTTLE_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_camera_rt_throttle_cfg` (dts mas=-1, slv=279) | OK |
| `qhs_camera_ss_cfg` | `SM6225_SLAVE_CAMERA_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_camera_ss_cfg` (dts mas=-1, slv=3) | OK |
| `qhs_clk_ctl` | `SM6225_SLAVE_CLK_CTL` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_clk_ctl` (dts mas=-1, slv=47) | OK |
| `qhs_cpr_cx` | `SM6225_SLAVE_RBCPR_CX_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_cpr_mx` | `SM6225_SLAVE_RBCPR_MX_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_crypto0_cfg` | `SM6225_SLAVE_CRYPTO_0_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_crypto0_cfg` (dts mas=-1, slv=52) | OK |
| `qhs_dcc_cfg` | `SM6225_SLAVE_DCC_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_ddr_phy_cfg` | `SM6225_SLAVE_DDR_PHY_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_ddr_ss_cfg` | `SM6225_SLAVE_DDR_SS_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_disp_ss_cfg` | `SM6225_SLAVE_DISPLAY_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_disp_ss_cfg` (dts mas=-1, slv=4) | OK |
| `qhs_display_throttle_cfg` | `SM6225_SLAVE_DISPLAY_THROTTLE_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_display_throttle_cfg` (dts mas=-1, slv=156) | OK |
| `qhs_gpu_cfg` | `SM6225_SLAVE_GPU_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_gpu_cfg` (dts mas=-1, slv=275) | OK |
| `qhs_gpu_throttle_cfg` | `SM6225_SLAVE_GPU_THROTTLE_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_hwkm` | `SM6225_SLAVE_HWKM_CORE` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_imem_cfg` | `SM6225_SLAVE_IMEM_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_imem_cfg` (dts mas=-1, slv=54) | OK |
| `qhs_ipa_cfg` | `SM6225_SLAVE_IPA_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_ipa_cfg` (dts mas=-1, slv=183) | OK |
| `qhs_lpass` | `SM6225_SLAVE_LPASS` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_lpass` (dts mas=-1, slv=21) | OK |
| `qhs_mapss` | `SM6225_SLAVE_MAPSS` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_mdsp_mpu_cfg` | `SM6225_SLAVE_MDSP_MPU_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_mesg_ram` | `SM6225_SLAVE_MESSAGE_RAM` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_mesg_ram` (dts mas=-1, slv=55) | OK |
| `qhs_mss` | `SM6225_SLAVE_CNOC_MSS` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_pdm` | `SM6225_SLAVE_PDM` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_pdm` (dts mas=-1, slv=41) | OK |
| `qhs_pimem_cfg` | `SM6225_SLAVE_PIMEM_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_pimem_cfg` (dts mas=-1, slv=167) | OK |
| `qhs_pka_wrapper` | `SM6225_SLAVE_PKA_CORE` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_pmic_arb` | `SM6225_SLAVE_PMIC_ARB` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_pmic_arb` (dts mas=-1, slv=59) | OK |
| `qhs_qdss_cfg` | `SM6225_SLAVE_QDSS_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_qdss_cfg` (dts mas=-1, slv=63) | OK |
| `qhs_qm_cfg` | `SM6225_SLAVE_QM_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_qm_cfg` (dts mas=-1, slv=212) | OK |
| `qhs_qm_mpu_cfg` | `SM6225_SLAVE_QM_MPU_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_qm_mpu_cfg` (dts mas=-1, slv=231) | OK |
| `qhs_qpic` | `SM6225_SLAVE_QPIC` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_qup0` | `SM6225_SLAVE_QUP_0` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_qup0` (dts mas=-1, slv=261) | OK |
| `qhs_rpm` | `SM6225_SLAVE_RPM` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_sdc1` | `SM6225_SLAVE_SDCC_1` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_sdc1` (dts mas=-1, slv=31) | OK |
| `qhs_sdc2` | `SM6225_SLAVE_SDCC_2` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_sdc2` (dts mas=-1, slv=33) | OK |
| `qhs_security` | `SM6225_SLAVE_SECURITY` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_snoc_cfg` | `SM6225_SLAVE_SNOC_CFG` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_tcsr` | `SM6225_SLAVE_TCSR` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_tcsr` (dts mas=-1, slv=50) | OK |
| `qhs_tlmm` | `SM6225_SLAVE_TLMM` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_usb3` | `SM6225_SLAVE_USB3` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_usb3` (dts mas=-1, slv=22) | OK |
| `qhs_venus_cfg` | `SM6225_SLAVE_VENUS_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_venus_cfg` (dts mas=-1, slv=10) | OK |
| `qhs_venus_throttle_cfg` | `SM6225_SLAVE_VENUS_THROTTLE_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_venus_throttle_cfg` (dts mas=-1, slv=178) | OK |
| `qhs_vsense_ctrl_cfg` | `SM6225_SLAVE_VSENSE_CTRL_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_vsense_ctrl_cfg` (dts mas=-1, slv=263) | OK |
| `srvc_cnoc` | `SM6225_SLAVE_SERVICE_CNOC` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_srvc_cnoc` (dts mas=-1, slv=76) | OK |
| `slv_snoc_bimc_nrt` | `SM6225_SLAVE_SNOC_BIMC_NRT` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `slv_snoc_bimc_rt` | `SM6225_SLAVE_SNOC_BIMC_RT` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `qhs_apss` | `SM6225_SLAVE_APPSS` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qhs_apss` (dts mas=-1, slv=20) | OK |
| `slv_snoc_cnoc` | `SM6225_SLAVE_SNOC_CNOC` | RPM-managed | `-1` | `25` | `slv_snoc_cnoc` (dts mas=-1, slv=25) | OK |
| `qxs_imem` | `SM6225_SLAVE_OCIMEM` | RPM-managed | `-1` | `26` | `slv_qxs_imem` (dts mas=-1, slv=26) | OK |
| `qxs_pimem` | `SM6225_SLAVE_PIMEM` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_qxs_pimem` (dts mas=-1, slv=166) | OK |
| `slv_snoc_bimc` | `SM6225_SLAVE_SNOC_BIMC` | RPM-managed | `-1` | `24` | `slv_snoc_bimc` (dts mas=-1, slv=24) | OK |
| `srvc_snoc` | `SM6225_SLAVE_SERVICE_SNOC` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_srvc_snoc` (dts mas=-1, slv=29) | OK |
| `xs_qdss_stm` | `SM6225_SLAVE_QDSS_STM` | RPM-managed | `-1` | `30` | `slv_xs_qdss_stm` (dts mas=-1, slv=30) | OK |
| `xs_sys_tcu_cfg` | `SM6225_SLAVE_TCU` | AP-owned (`qcom,ap-owned`) | `-1` | `-1` | `slv_xs_sys_tcu_cfg` (dts mas=-1, slv=133) | OK |
| `slv_anoc_snoc` | `SM6225_SLAVE_ANOC_SNOC` | Virtual / `sm6115` heredado | `-1` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `xm_ufs_mem` | `SM6225_MASTER_UFS_MEM` | AP-owned (`qcom,ap-owned`) | `167` | `-1` | `mas_xm_ufs_mem` (dts mas=167, slv=-1) | **CORREGIDO EN M7.32.1 (`-> -1`)** |
| `qhs_ufs_mem_cfg` | `SM6225_SLAVE_UFS_MEM_CFG` | AP-owned (`qcom,ap-owned`) | `-1` | `262` | `slv_qhs_ufs_mem_cfg` (dts mas=-1, slv=262) | **CORREGIDO EN M7.32.1 (`-> -1`)** |
| `mas_gpu_cdsp_bimc` | `SM6225_MASTER_GPU_CDSP_BIMC` | Virtual / `sm6115` heredado | `165` | `-1` | Sin nodo directo en `running.dts` | OK (virtual/heredado) |
| `slv_gpu_cdsp_bimc` | `SM6225_SLAVE_GPU_CDSP_BIMC` | RPM-managed | `-1` | `266` | `slv_gpu_cdsp_bimc` (dts mas=-1, slv=266) | OK |
