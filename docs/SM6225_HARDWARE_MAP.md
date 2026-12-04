# Mapa de Recursos Físicos — SM6225 (Khaje) en Samsung Galaxy A23 4G (SM-A235M)

Convención de evidencia:
- **[CONFIRMADO]**: respaldado directamente por `a23-running.dts` (SHA256 DTB `8b4b36638def280f7ce684f4c6e3229ba6c5e04477b5f7f64f81827a496a8491`), `~/kernel-4.19.157`, o `~/linux-6.6` (6.6.163).
- **[INFERIDO]**: derivado de la coincidencia arquitectónica verificada con SM6115/QCM2290 o `aupad-linux`, sin lectura en tiempo de ejecución sobre SM-A235M con Linux 6.6.
- **[PENDIENTE]**: requiere validación física en el primer arranque autorizado.

## 1. Identidad del SoC y placa

| Parámetro | Valor | Estado | Fuente |
|---|---|---|---|
| SoC | Qualcomm Snapdragon 680 (`SM6225`, codename `khaje`) | [CONFIRMADO] | `a23-running.dts`, `kernel-4.19.157` |
| `qcom,msm-id` | `<0x206 0x10000>` (518, rev 1.0) | [CONFIRMADO] | `a23-running.dts`, `khaje-sec.a23.09.dtsi` |
| `qcom,board-id` | `<0x10022 0x09>` (rev 09) | [CONFIRMADO] | `a23-running.dts`, `khaje-sec.a23.09.dtsi` |
| `qcom,pmic-id` | `<0x2D 0x0 0x0 0x0>` (PM6125 único) | [CONFIRMADO] | `khaje-sec.a23.09.dtsi`, `a23-running.dts` |
| Modelo | `SM-A235M` (`Samsung A23 PROJECT (board-id,09)`) | [CONFIRMADO] | `a23-running.dts` (`chosen.bootargs`) |
| RAM física | 4 GiB (`01,08,00,4G`) | [CONFIRMADO] | `a23-running.dts` (`memory`, `bootargs`) |
| Almacenamiento principal | UFS (`4804000.ufshc`, 2 carriles QMP v4 HS-G3) | [CONFIRMADO] | `a23-running.dts` (`bootargs`, `ufshc@4804000`) |

## 2. Mapa MMIO, IRQ, Clocks, Resets, SMMU y Controladores Linux 6.6

| Componente | MMIO Base | Tamaño | IRQ (GIC SPI/PPI o MPM) | Clocks / Resets / Power | SMMU Stream ID / DMA | Compatible DT 6.6 | Driver Linux 6.6 | Estado |
|---|---|---|---|---|---|---|---|---|
| GICv3 (`intc`) | `0x0f200000` (GICD), `0x0f300000` (GICR) | `0x10000`, `0x100000` | PPI 9 (maintenance) | — | — | `arm,gic-v3` | `irq-gic-v3.c` | [CONFIRMADO] |
| ARM Arch Timer | — (sysreg) / `0x0f120000` (mem) | `0x1000` | PPI 13,14,11,10 (hyp/virt/phys) | 19.2 MHz (`0x124f800`) | — | `arm,armv8-timer` | `arm_arch_timer.c` | [CONFIRMADO] |
| Watchdog (`qcom_wdt`) | `0x0f017000` | `0x1000` | SPI 3 (bark), SPI 4 (bite) | `sleep_clk` (32764 Hz) | — | `qcom,apss-wdt-sm6115`, `qcom,kpss-wdt` | `qcom-wdt.c` | [CONFIRMADO] |
| CPUFreq HW (`cpufreq_hw`) | `0x0f521000`, `0x0f523000` | `0x1000`, `0x1000` | — | `xo_board`, `GPLL0` | — | `qcom,cpufreq-hw` | `qcom-cpufreq-hw.c` | [CONFIRMADO] |
| TCSR Mutex (`tcsr_mutex`) | `0x00340000` | `0x20000` | — | — | — | `qcom,tcsr-mutex` | `qcom_hwspinlock.c` | [CONFIRMADO] |
| TCSR Regs (`tcsr_regs`) | `0x003c0000` (`BOOT_MISC_DETECT` `+0x13000` = `0x003d3000`) | `0x40000` | — | — | — | `qcom,sm6115-tcsr`, `syscon` | `syscon` / `qcom_scm.c` | [CONFIRMADO] |
| TLMM (`tlmm`) | `0x00500000` (W), `0x00900000` (S), `0x00d00000` (E) | `0x400000` c/u | SPI 227 (`0xe3`) | — | — | `qcom,sm6115-tlmm` | `pinctrl-sm6115.c` | [CONFIRMADO] (mux funcionales 100 % idénticos) |
| GCC (`gcc`) | `0x01400000` | `0x1f0000` | — | `xo_board`, `sleep_clk` / 13 resets, 9 GDSCs | — | `qcom,sm6225-gcc` | `gcc-sm6225.c` | [CONFIRMADO] (registros de 4.19 `gcc-khaje.c`) |
| USB HS PHY (`usb_hsphy`) | `0x01613000` | `0x110` | — | `RPM_SMD_XO_CLK_SRC` / `GCC_QUSB2PHY_PRIM_BCR` / L4A, L12A, L15A | — | `qcom,sm6225-usb-hs-phy`, `qcom,usb-snps-hs-7nm-phy` | `phy-qcom-snps-femto-v2.c` | [CONFIRMADO] (`disabled` en board DTS) |
| USB QMP SS PHY (`usb_qmpphy`) | `0x01615000` | `0x3000` (4.19) | — | `GCC_USB3_PRIM_*` / `GCC_USB3_DP_PHY_PRIM_BCR` | — | — | [PENDIENTE] (solo HS en fase inicial) | [PENDIENTE] |
| System NoC (`system_noc`) | `0x01880000` | `0x60200` | — | `GCC_SYS_NOC_{CPUSS,UFS_PHY,USB3_PRIM}_*`, `RPM_SMD_IPA_CLK` | — | `qcom,sm6115-snoc` (+ `clk-virt`, `mmrt-virt`, `mmnrt-virt`) | `interconnect/qcom/sm6115.c` | [CONFIRMADO] (IDs RPM verificados vs `a23-running.dts`) |
| Config NoC (`config_noc`) | `0x01900000` | `0x8200` | — | `GCC_CFG_NOC_USB3_PRIM_AXI_CLK` | — | `qcom,sm6115-cnoc` | `interconnect/qcom/sm6115.c` | [CONFIRMADO] |
| BIMC (`bimc`) | `0x04480000` | `0x80000` | — | `bimc_clk` (RPM) | — | `qcom,sm6115-bimc` | `interconnect/qcom/sm6115.c` | [CONFIRMADO] |
| SPMI Arbiter (`spmi_bus`) | `0x01c40000` (+ chnls `0x1e00000`, obsrvr `0x3e00000`, intr `0x3f00000`, cnfg `0x1c0a000`) | `0x1100`..`0x2000000` | MPM 86 -> SPI 183 (`0xb7`) | — | — | `qcom,spmi-pmic-arb` | `spmi-pmic-arb.c` | [CONFIRMADO] |
| TSENS0 (`tsens0`) | `0x04411000` (TM), `0x04410000` (SROT) | `0x1ff`, `0x8` | MPM 2 -> SPI 275 (`0x113`), GIC SPI 190 (`0xbe`) | — | — | `qcom,sm6115-tsens`, `qcom,tsens-v2` | `tsens.c` | [CONFIRMADO] |
| RPM MSG RAM (`rpm_msg_ram`) | `0x045f0000` (master-stats `+0x150`..`+0x4150`, vMPM `+0x1b8`) | `0x7000` | — | — | — | `qcom,rpm-msg-ram` | `glink_rpm`, `rpm_master_stats.c`, `irq-qcom-mpm.c` | [CONFIRMADO] |
| RPM Stats | `0x04690000` | `0x10000` | — | — | — | `qcom,rpm-stats` | `qcom_stats.c` | [CONFIRMADO] |
| SDHC1 (`sdhc_1`, eMMC) | `0x04744000` | `0x1000` | SPI 348, 352 | `GCC_SDCC1_*` | — | `qcom,sm6115-sdhci`, `qcom,sdhci-msm-v5` | `sdhci-msm.c` | [CONFIRMADO] (`disabled`: no poblado en A23) |
| SDHC2 (`sdhc_2`, microSD) | `0x04784000` | `0x1000` | SPI 350 (`0x15e`), SPI 353 (`0x161`) | `GCC_SDCC2_{AHB,APPS}_CLK` / L22A, L5A, L7A / GPIO 88 CD | — | `qcom,sm6115-sdhci`, `qcom,sdhci-msm-v5` | `sdhci-msm.c` | [CONFIRMADO] (`disabled` hasta prueba física) |
| UFS HC (`ufs_mem_hc`) | `0x04804000` (std), `0x04810000` (ICE) | `0x3000`, `0x8000` | SPI 356 (`0x164`) | 9 relojes `GCC_UFS_PHY_*` + XO / `GCC_UFS_PHY_BCR` / `GCC_UFS_PHY_GDSC` / L24A, L11A / GPIO 113 (`ufs_reset`) | `apps_smmu` SID `0x100` | `qcom,sm6225-ufshc`, `qcom,ufshc`, `jedec,ufs-2.0` | `ufs-qcom.c` | [CONFIRMADO] (`disabled` hasta prueba física) |
| UFS PHY (`ufs_mem_phy`) | `0x04807000` | `0xe00` | — | `GCC_UFS_CLKREF_CLK`, `GCC_UFS_PHY_PHY_AUX_CLK` / L4A, L18A | — | `qcom,sm6225-qmp-ufs-phy` | `phy-qcom-qmp-ufs.c` | [CONFIRMADO] (`disabled` hasta prueba física) |
| GPI DMA (`gpi_dma0`) | `0x04a00000` | `0x60000` | SPI 335..344 (`0x14f..0x158`) | — | `apps_smmu` SID `0xf6` | `qcom,sm6115-gpi-dma`, `qcom,sm6350-gpi-dma` | `qcom/gpi.c` | [CONFIRMADO] (`disabled` en board DTS) |
| QUPv3 Wrapper (`qupv3_id_0`) | `0x04ac0000` | `0x2000` | — | `GCC_QUPV3_WRAP_0_{M,S}_AHB_CLK` | `apps_smmu` SID `0xe3` | `qcom,geni-se-qup` | `qcom-geni-se.c` | [CONFIRMADO] (`okay`) |
| QUPv3 SE0 (`spi0`/`i2c0`) | `0x04a80000` | `0x4000` | SPI 327 (`0x147`) | `GCC_QUPV3_WRAP0_S0_CLK` / GPIO 0–3 (`qup0`) | GPI DMA ch 0 | `qcom,geni-spi` / `qcom,geni-i2c` | `spi-geni-qcom.c` | [CONFIRMADO] (táctil Novatek SPI en stock; `disabled` en base) |
| QUPv3 SE1 (`i2c1`) | `0x04a84000` | `0x4000` | SPI 328 (`0x148`) | `GCC_QUPV3_WRAP0_S1_CLK` / GPIO 4–5 (`qup1`) | GPI DMA ch 1 | `qcom,geni-i2c` | `i2c-qcom-geni.c` | [CONFIRMADO] (`fsa4480@42` en stock; `disabled` en base) |
| QUPv3 SE2 (`i2c2`) | `0x04a88000` | `0x4000` | SPI 329 (`0x149`) | `GCC_QUPV3_WRAP0_S2_CLK` / GPIO 6–7 (`qup2`) | GPI DMA ch 2 | `qcom,geni-i2c` | `i2c-qcom-geni.c` | [CONFIRMADO] (`disabled` en base) |
| QUPv3 SE3 (`uart3`) | `0x04a8c000` | `0x4000` | SPI 330 (`0x14a`) | `GCC_QUPV3_WRAP0_S3_CLK` / GPIO 8–11 (`qup3`) | — | `qcom,geni-uart` | `qcom_geni_serial.c` | [CONFIRMADO] (recurso OpenBluetooth; `disabled`) |
| QUPv3 SE4 (`uart4`) | `0x04a90000` | `0x4000` | SPI 331 (`0x14b`) | `GCC_QUPV3_WRAP0_S4_CLK` / GPIO 12–13 (`qup4`) | — | `qcom,geni-debug-uart` | `qcom_geni_serial.c` | [CONFIRMADO] (`okay`, consola `serial0`) |
| QUPv3 SE5 (`spi5`/`i2c5`) | `0x04a94000` | `0x4000` | SPI 332 (`0x14c`) | `GCC_QUPV3_WRAP0_S5_CLK` / GPIO 14–17 (`qup5`) | GPI DMA ch 5 | `qcom,geni-spi` / `qcom,geni-i2c` | `spi-geni-qcom.c` | [CONFIRMADO] (`disabled` en stock; revisar propiedad TZ) |
| USB DWC3 (`usb`/`usb_dwc3`) | `0x04ef8800` (qscratch), `0x04e00000` (core) | `0x400`, `0xe000` | SPI 255 (`0xff`), 302 (`0x12e`), 422 (`0x1a6`), 184 (`0xb8`), 188 (`0xbc`) | `GCC_USB30_PRIM_*` / `GCC_USB30_PRIM_BCR` / `GCC_USB30_PRIM_GDSC` | `apps_smmu` SID `0x120` | `qcom,sm6115-dwc3`, `snps,dwc3` | `dwc3-qcom.c`, `dwc3` | [CONFIRMADO] (`disabled` hasta prueba física) |
| GPU (`gpu`, Adreno 610 v2) | `0x05900000`, `0x0599e000`, `0x05961000` | `0x40000`, `0x1000`, `0x800` | SPI 177 (`0xb1`) | `gpucc` + `gcc` / `SM6115_VDDCX` / BIMC DDR | `adreno_smmu` SID `0` | `qcom,adreno-610.0`, `qcom,adreno` | `drm/msm/adreno` | [CONFIRMADO] (320–1114.8 MHz; `disabled`) |
| GPUCC (`gpucc`) | `0x05990000` | `0x9000` | — | `xo_board`, `GCC_GPU_GPLL0_*` / 2 GDSCs, 1 reset | — | `qcom,sm6225-gpucc` | `gpucc-sm6225.c` | [CONFIRMADO] |
| Adreno SMMU (`adreno_smmu`) | `0x059a0000` | `0x10000` | SPI 179 | `gpucc`/`gcc` | — | `qcom,sm6115-smmu-500`, `qcom,adreno-smmu` | `arm-smmu-qcom.c` | [CONFIRMADO] |
| MDSS / DPU (`mdss`/`mdp`) | `0x05e00000` / `0x05e01000` | `0x1000` / `0x8f000` | SPI 186 (`0xba`) | `GCC_DISP_{AHB,HF_AXI}_CLK`, `DISP_CC_MDSS_{AHB,MDP}_CLK` / `MDSS_GDSC` | `apps_smmu` SID `0x420`, `0x421` | `qcom,sm6115-mdss`, `qcom,sm6115-dpu` | `drm/msm` | [CONFIRMADO] (`disabled`) |
| DSI0 PHY (`mdss_dsi0_phy`) | `0x05e94400`, `0x05e94600`, `0x05e94900` | `0x200`, `0x280`, `0x260` | — | `DISP_CC_MDSS_AHB_CLK` / L4A | — | `qcom,sm6375-dsi-phy-7nm` | `dsi_phy_7nm.c` | [CONFIRMADO] (`disabled`) |
| DISPCC (`dispcc`) | `0x05f00000` | `0x20000` | — | `xo_board`, `sleep_clk`, DSI0 PLLs, `GCC_DISP_GPLL0_DIV_CLK_SRC` / `MDSS_GDSC` (`0x1004`), BCR (`0x1000`) | — | `qcom,sm6225-dispcc` | `dispcc-sm6225.c` | [CONFIRMADO] |
| MPSS Remoteproc (`remoteproc_mpss`) | `0x06080000` | `0x100` | SPI 307 (`0x133`) + SMP2P | `xo_board` / `pil_modem_mem` (`0x49f00000`) / PAS 4 | — | `qcom,sm6115-mpss-pas` | `qcom_q6v5_pas.c` | [CONFIRMADO] (`disabled`, interfaz OpenModem) |
| ADSP Remoteproc (`remoteproc_adsp`) | `0x0ab00000` (4.19) / `0x0a400000` (6.6 `sm6115.dtsi`) | `0x100` | SPI 282 (`0x11a`) + SMP2P | `xo_board` / `pil_adsp_mem` (`0x53800000`) / PAS 1 | — | `qcom,sm6115-adsp-pas` | `qcom_q6v5_pas.c` | [INFERIDO] (verificar `reg` `0xa400000` vs `0xab00000` al habilitar ADSP) |
| CDSP Remoteproc (`remoteproc_cdsp`) | `0x0b300000` | `0x100` | SPI 266 + SMP2P | `xo_board` / `pil_cdsp_mem` (`0x51a00000`) / PAS 18 | — | `qcom,sm6115-cdsp-pas` | `qcom_q6v5_pas.c` | [CONFIRMADO] (`disabled`) |
| APPS SMMU (`apps_smmu`) | `0x0c600000` | `0x80000` | SPI 81 (`0x51`) + 64 CB IRQs SPI 88..151 (`0x58..0x97`) | — | 64 bancos de contexto | `qcom,sm6115-smmu-500`, `arm,mmu-500` | `arm-smmu-qcom.c` | [CONFIRMADO] |
| APCS Mailbox (`apcs_glb`) | `0x0f111000` | `0x1000` | — | — | — | `qcom,sm6115-apcs-hmss-global`, `qcom,qcs404-apcs-apps-global` | `qcom-apcs-ipc-mailbox.c` | [CONFIRMADO] |
| IPA (`ipa_hw`) | `0x05800000` (IPA), `0x05804000` (GSI) | `0x34000`, `0x28000` | SPI 257 (`0x101`), SPI 259 (`0x103`) | `RPM_SMD_IPA_CLK` / `pil_ipa_fw_mem` (`0x57300000`), PAS 15 | SID `0x140` (ver `aupad-linux`) | `qcom,sc7180-ipa` (v4.2, `ipa-hw-ver = 0x10`) | `drivers/net/ipa/` | [PENDIENTE] (interfaz futura OpenModem) |

## 3. Discrepancias y puntos pendientes registrados
1. **`gpio-reserved-ranges` en TLMM**: en SM-A235M los pines GPIO 0–3 **NO** están reservados para TZ (SE0 SPI controla el panel táctil Novatek en HLOS). Los pines GPIO 14–17 (SE5) están deshabilitados en el DT stock y requieren confirmación de propiedad TZ en el primer arranque.
2. **Base MMIO de ADSP (`0x0a400000` en `sm6115.dtsi` vs `0x0ab00000` en `a23-running.dts`)**: en `aupad-linux` el nodo `sm6115.dtsi` arrancó ADSP mediante PAS sin cambios porque el driver `qcom_q6v5_pas.c` no usa `reg` para el arranque PAS; sin embargo, conviene verificarlo antes de habilitar `&remoteproc_adsp` en el A23.
3. **Cargador y USB-C Samsung S2MU106**: el A23 deshabilita PM7250B y PM8008 y utiliza un IC cargador/MUIC Samsung S2MU106 en bus I2C bit-banged/GENI; queda documentado como componente específico de placa pendiente (fuera del núcleo base del SoC).
