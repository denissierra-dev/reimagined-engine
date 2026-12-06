# Matriz de Compatibilidad de Hardware: Qualcomm SM6115 (Bengal) vs SM6225 (Khaje / SM-A235M)

**Misión:** 7.26 — E5: SM6225 Hardware Bring-up  
**Dispositivo físico:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `qcom,msm-id = <0x206 0x10000>`, `qcom,board-id = <0x10022 0x09>`, ADB `R58T43LK9LJ`)  
**Fuentes primarias contrastadas:**
- Código fuente oficial Samsung 4.19.157: [`/mnt/khaje-linux/home/kernel-4.19.157/`](file:///mnt/khaje-linux/home/kernel-4.19.157/)
- Device Tree efectivo extraído del dispositivo funcional: [`running.dts`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts) (21 277 líneas, 2 711 nodos)
- Captura en vivo mediante ADB/KernelSU (solo lectura): [`live-hw-snapshot.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/live-device/live-hw-snapshot.txt) y [`live-config-and-dmesg.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/live-device/live-config-and-dmesg.txt)
- Árbol Linux 6.6.163 E5 independiente: [`worktrees/linux-6.6-e5`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5) (`khaje-core/sm6225-6.6-e5`)
- Evidencia forense física E4 (Misión 7.25): [`MISSION_7_25_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.25/MISSION_7_25_REPORT.md)

---

## 1. Resumen ejecutivo de incompatibilidades verificadas

| ID | Subsistema | SM6115 (`sm6115.dtsi` / drivers 6.6) | SM6225 real en SM-A235M (4.19 + live) | Impacto en E4 (`6.6.163`) | Acción en E5 |
|---|---|---|---|---|---|
| **C1** | **TLMM GPIO XPU (H1)** | Sin `gpio-reserved-ranges`; `pinctrl-sm6115.c` `ngpios=114` | `CONFIG_FINGERPRINT_SECURE=y` + [`pinctrl-khaje.c:1539-1547`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c#L1539-L1547) reserva **GPIOs 14–17** (QUPv3 SE5 SPI, propiedad TZ/XPU). GPIOs 0–3 son HLOS (`4a80000.spi`). | **CRÍTICO (causa raíz primaria de E4):** `gpiolib.c:876-882` lee `0x0050E000` (GPIO 14 CTL) en `arch_initcall_sync` → `TZBSP_ERR_FATAL_XPU_VIOLATION` / `NOC_ERROR`. | **Corregido (nativo):** `gpio-reserved-ranges = <14 4>;` en [`sm6225-samsung-a235m.dts`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m.dts). |
| **C2** | **USB HS PHY clk (H4)** | `sm6225.dtsi:245` solo pasa `"ref"` (`RPM_SMD_XO_CLK_SRC`); omite `"cfg_ahb"` | [`running.dts:7145`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7145) requiere `ref_clk_src` + `cfg_ahb_clk` (`GCC_AHB2PHY_USB_CLK`, offset `0x1d008`). | **ALTO:** [`phy-qcom-snps-femto-v2.c:154`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/phy/qualcomm/phy-qcom-snps-femto-v2.c#L154) soporta `"cfg_ahb"` opcional; sin él, `GCC_AHB2PHY_USB_CLK` puede quedar apagado → fallo de PHY o `NOC_ERROR`. | **Corregido (nativo):** añadir `<&gcc GCC_AHB2PHY_USB_CLK>` como `"cfg_ahb"` en [`sm6225.dtsi`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/arch/arm64/boot/dts/qcom/sm6225.dtsi). |
| **C3** | **PM6125 rails USB PHY (H4)** | `vreg_l12a` mín. `1.620 V`, `vreg_l15a` mín. `2.700 V` | En vivo ([`live-hw-snapshot.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/live-device/live-hw-snapshot.txt)): `pm6125_l4=0.880 V`, `pm6125_l12=1.704 V`, `pm6125_l15=3.050 V`. | **MEDIO-ALTO:** RPM puede fijar el mínimo del rango provocando subvoltaje en PHY 7 nm. | **Corregido (nativo):** `vreg_l12a` mín. `1704000 uV`, `vreg_l15a` mín. `3050000 uV`. |
| **C4** | **Crypto BAM / CE0 (H3)** | `cryptobam@1b04000` habilitado (`status` omitido → `"okay"`); `bam_dma.ko` built-in | CE0 compartido con TZ (`qcom,ce-hw-shared`, [`running.dts:2747-2813`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L2747-L2813)), requiere voto NoC `393.6 MB/s`; `qcrypto.ko` no está built-in en E4. | **ALTO:** [`bam_dma.c:1204-1207`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/dma/qcom/bam_dma.c#L1204-L1207) lee `0x01b05000`/`0x01b05008` sin voto NoC → riesgo `NOC_ERROR` / `XPU_VIOLATION`. | **Deshabilitado** en `sm6225-samsung-a235m.dts` y E5 minimal (`cryptobam`, `crypto`, `rng`). |
| **C5** | **Interconnect / NoC (H2)** | `qnoc-sm6115.c` (15 IDs RPM coinciden; `ap_owned=false` en los 21 nodos) | Falta `MASTER_UFS_MEM` (`mas_rpm_id=167`), `SLAVE_QHS_UFS_MEM_CFG` (`slv_rpm_id=262`) y `fab_gpu_vert` (`165`/`266`). Activa/desactiva `RPM_SMD_IPA_CLK` en probe y registra `icc_sync_state`. | **MEDIO:** No toca registros QoS MMIO (`ap_owned=false`), pero `snoc_intf_clocks` + `icc_sync_state` alteran clocks NoC antes de que existan consumidores. | **Aislado** (`disabled`) en E5 Stage 0; reintroducción controlada en Stage 4 + futura extensión SM6225 para UFS/GPU. |
| **C6** | **RPM Stats (`4690000` vs `4600000`)** | `sram@4690000` (`reg = <0x4690000 0x10000>`) | [`running.dts:8734`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L8734): `reg = <0x4600000 0x1000 0x4690014 0x04>` (`phys_addr_base`, `offset_addr`). | **NULO en E4** (`qcom_stats` no built-in en `Image`), pero dirección base divergente para futuro `CONFIG_QCOM_STATS`. | **Deshabilitado** en E5 Stage 0; documentado para Stage 6. |
| **C7** | **TLMM mux debug & `ngpios`** | `pinctrl-sm6115.c`: `ngpios=114` (pin 113=`UFS_RESET`, `oe_bit=-1`); 25 diferencias menores en funciones debug/test | [`pinctrl-khaje.c`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c): `ngpios=113`, `ufs_reset` en índice 120 (mismo registro `0x578000`). **0 diferencias de tiles en GPIOs 0–112.** | **BAJO:** Lectura de `0x578000` (no seguro) y shift UB `BIT(-1)` en `gpiolib`; funcionalmente compatible con `pinctrl-sm6115.c`. | Reutilizar `pinctrl-sm6115.c` upstream sin duplicar driver; evaluar `pinctrl-sm6225.c` solo si se requiere mux `usb2phy_ac`/`pll_clk` o `ngpios=113` estricto. |

---

## 2. Matriz detallada por dominio de hardware

### 2.1 TLMM / Pinctrl (H1)

Comprobación completa generada por [`audit_pinctrl.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/audit_pinctrl.py) comparando los 121 pines de [`pinctrl-khaje.c`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c) frente a [`pinctrl-sm6115.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/pinctrl/qcom/pinctrl-sm6115.c):

| Aspecto | SM6115 (Linux 6.6) | SM6225 (Samsung 4.19 / Live SM-A235M) | Veredicto |
|---|---|---|---|
| Base MMIO y traducción de tiles | `reg = <0x500000 0x400000>, <0x900000 0x400000>, <0xd00000 0x400000>`; `reg-names = "west", "south", "east"` | Base única `0x400000` (`size 0xc00000`) con offsets `WEST=+0x100000 (0x500000)`, `SOUTH=+0x500000 (0x900000)`, `EAST=+0x900000 (0xd00000)` | **EQUIVALENTE FÍSICAMENTE** (no es error: la diferencia de representación DT traduce a las mismas direcciones físicas exactas). |
| Distribución de tiles (GPIOs 0–112) | 113 `PINGROUP` | 113 `PINGROUP` | **0 discrepancias de tile** en los 113 GPIOs. |
| Pines especiales (`sdc1_*`, `sdc2_*`, `ufs_reset`) | `sdc1`: `WEST+0x75000=0x575000`; `sdc2`: `SOUTH+0x73000=0x973000`; `ufs_reset`: `WEST+0x78000=0x578000` (pin 113) | `sdc1`: `0x400000+0x175000=0x575000`; `sdc2`: `0x400000+0x573000=0x973000`; `ufs_reset`: `0x400000+0x178000=0x578000` (pin 120) | **EQUIVALENTE FÍSICAMENTE** (mismos registros físicos y bits de pull/drive). |
| Registros internos por GPIO (`ctl`, `io`, `intr_cfg`, `intr_status`, `intr_target`) | `+0x0`, `+0x4`, `+0x8`, `+0xc`, `+0x8`; stride `0x1000`; `mux_bit=2`, `pull_bit=0`, `drv_bit=6`, `oe_bit=9`, `intr_target_kpss_val=3` | Idénticos en [`pinctrl-khaje.c:43-63`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c#L43-L63) | **IDÉNTICO**. |
| Interrupción resumen TLMM | `GIC_SPI 227 (0xe3) LEVEL_HIGH` | `GIC_SPI 227 (0xe3) LEVEL_HIGH` | **IDÉNTICO**. |
| Funciones de multiplexación | QUP0..5, CCI, CAM_MCLK, UIM1/2, MDP_VSYNC, USB_PHY, MSS_LTE idénticas | 25 diferencias menores en slots debug/test (`gpio0: usb2phy_ac`, `gpio61: pll_clk`, `phase_flag`/`qdss_gpio`/`dac_calib`/`atest`/`pbs`/`ddr_pxi`) | **COMPATIBLE** para todos los periféricos funcionales. |
| **GPIOs protegidos por TZ/XPU** | **Ninguno declarado en E4** | **GPIOs 14, 15, 16, 17** (`BTP_SPI_*`, QUPv3 SE5) confirmados por `CONFIG_FINGERPRINT_SECURE=y`, `CONFIG_SEC_FACTORY=n`, `CONFIG_MST_LDO=n` en `/proc/config.gz` vivo y `khaje_reserved_gpios` en `pinctrl-khaje.c:1539-1547`. GPIOs 0–3 (`4a80000.spi` touchscreen) son HLOS activos (`spi0.0/0.1/0.3`). | **INCOMPATIBILIDAD CRÍTICA EN E4** — resuelta de forma nativa con `gpio-reserved-ranges = <14 4>;` (procesado por [`drivers/gpio/gpiolib.c:481-544,868-882`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/gpio/gpiolib.c#L481-L544)). |

**Conclusión H1 sobre driver dedicado:** No es necesario duplicar `pinctrl-sm6115.c` en un `pinctrl-sm6225.c` para el bring-up ni para corregir el fallo XPU. Reutilizar el driver upstream `pinctrl-sm6115.c` junto con la propiedad estándar `gpio-reserved-ranges = <14 4>;` (en el DTS de placa Samsung) sigue las mejores prácticas upstream y mantiene compatibilidad binaria con el `Image` E4 sin recompilar.

---

### 2.2 Interconnect / NoC (H2)

Contraste generado por [`audit_interconnect.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/audit_interconnect.py) y [`audit_rpm_icc_ids.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/audit_rpm_icc_ids.py) frente a [`running.dts:7244-8325`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7244-L8325) y [`drivers/interconnect/qcom/sm6115.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/sm6115.c):

| Aspecto | SM6115 (`qnoc-sm6115.c` + `icc-rpm.c`) | SM6225 (`running.dts` `ad-hoc-bus`) | Veredicto |
|---|---|---|---|
| Regiones MMIO NoC | SNOC `0x1880000+0x60200`, CNOC `0x1900000+0x8200`, BIMC `0x4480000+0x80000` | SNOC `0x1880000+0x60200`, CNOC `0x1900000+0x8200`, BIMC `0x4480000+0x80000` | **IDÉNTICO**. |
| `qos_offset` y `ab_coeff` | SNOC/MMRT/MMNRT `0x15000`; BIMC `0x8000`, `ab_coeff=153` (`0x99`); MMNRT `142` (`0x8e`); MMRT `139` (`0x8b`) | `fab_sys_noc`/`fab_mmnrt_virt`/`fab_mmrt_virt`: `base-offset=0x15000`, `util-fact=0x99/0x8e/0x8b` | **IDÉNTICO**. |
| Escrituras MMIO QoS en `qnoc_probe()` | **`ap_owned = false` en los 21 nodos** → [`icc-rpm.c:550`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/icc-rpm.c#L550) **NO ejecuta `qcom_icc_qos_set()`** | Stock programa QoS con `qcom,ap-owned` en 69 nodos (`msm_bus_adhoc`) | **Sin escritura MMIO QoS directa en 6.6** (descarta escritura QoS directa como causa en E4). |
| IDs RPM Master/Slave existentes | 9 masters (`0,3,21,23,33,35,59,166,170`) + 6 slaves (`0,2,24,25,26,30`) | **15/15 coinciden exactamente** con `running.dts` | **COINCIDENCIA EXACTA** en subconjunto SM6115. |
| Nodos exclusivos de SM6225 ausentes en `sm6115.c` | Ausentes | `mas_xm_ufs_mem` (`mas_rpm_id=167`), `slv_qhs_ufs_mem_cfg` (`slv_rpm_id=262`), `fab_gpu_vert` (`mas_gpu_cdsp_bimc=165`, `slv_gpu_cdsp_bimc=266`) | **BRECHA SM6225:** requerida cuando se integren votos ICC de UFS y GPU. |
| Clocks de interfaz y `sync_state` | SNOC habilita/deshabilita `cpu_axi` (`CLK_IS_CRITICAL`), `ufs_axi`, `usb_axi`, `ipa` (`RPM_SMD_IPA_CLK`); CNOC `usb_axi`; registra `.sync_state = icc_sync_state` | `bus_clk`/`bus_a_clk` votados por `msm_bus_rpm_smd` (`bimc_clk`, `bus_1_clk`, `bus_2_clk`, `qup_clk`, `mmaxi_0_clk`, `mmaxi_1_clk`) | **Riesgo de interacción temprana en Stage 0** → deshabilitado en E5 Stage 0 y programado para Stage 4. |

---

### 2.3 SMMU, DMA y XPU (H3)

| Periférico | SM6115 (E4 DTB) | SM6225 (Stock `running.dts` + live) | Análisis de seguridad / XPU |
|---|---|---|---|
| `apps_smmu@c600000` | `0xc600000+0x80000`, 65 IRQs (`SPI 81, 88..151`), `qcom,sm6115-smmu-500` | `0xc600000+0x80000`, 65 IRQs (`SPI 81, 88..151`), `qcom,qsmmu-v500` + `qcom,skip-init` | MMIO e IRQs **100 % idénticos**. [`arm-smmu-qcom.c:274-357`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/iommu/arm/arm-smmu/arm-smmu-qcom.c#L274-L357) incluye `qcom_smmu_500_impl0_data` con detección automática de `bypass_quirk` y preservación de SMRs activos. Necesario para Stream ID `0x120` de USB DWC3 (`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`). |
| `adreno_smmu@59a0000` | `0x59a0000+0x10000`, 9 IRQs (`SPI 163, 167..174`), `power-domains = <&gpucc GPU_CX_GDSC>` | `0x59a0000+0x10000`, 9 IRQs (`SPI 163, 167..174`), `vdd = gpu_cc_cx_gdsc` | En E4 no probó porque `gpucc` no es built-in (`-EPROBE_DEFER`). **Deshabilitado** en E5 Stage 0 hasta Stage 6 (GPU). |
| Stream IDs clave | `usb_dwc3`: `0x120 0x0`; `qupv3_id_0`: `0xe3 0x0`; `cryptobam`: `0x92, 0x94, 0x96, 0x98, 0x9f` | `usb0`: `0x120 0x0`; `qupv3_0`: `0xe3 0x0`; `qcedev`/`qcrypto`: `0x84, 0x86, 0x92, 0x94, 0x96, 0x98, 0x9f` (NS) y `0x93, 0x9c, 0x9e` (Secure VMID 9) | Stream IDs de USB (`0x120`) y QUPv3 (`0xe3`) **verificados 100 % idénticos**. |
| `cryptobam@1b04000` + `crypto@1b3a000` + `rng@1b53000` | `cryptobam` (`bam_dma.ko` built-in) con `qcom,controlled-remotely`, `RPM_SMD_CE1_CLK`; `crypto`/`rng` sin driver built-in | `qcedev`/`qcrypto` (`0x1b20000+0x20000`, `0x1b04000+0x24000`) con `qcom,ce-hw-shared`, voto NoC `393.6 MB/s`; `qrng@1b53000` con `qcom,no-qrng-config` | [`bam_dma.c:1204-1207`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/dma/qcom/bam_dma.c#L1204-L1207) lee `0x01b05000`/`0x01b05008` sin voto NoC en un CE0 compartido con TZ. **Deshabilitados** en `sm6225-samsung-a235m.dts` y E5. |

---

### 2.4 Clocks, Resets, Power Domains, Reguladores, USB y Otros Periféricos (H4)

| Subsistema | SM6115 / E4 | SM6225 / SM-A235M (4.19 + live) | Veredicto |
|---|---|---|---|
| **GCC (`1400000`)** | [`gcc-sm6225.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/clk/qcom/gcc-sm6225.c) (164 clocks, 13 resets, 9 GDSCs, Lucid/Zonda PLLs) | [`gcc-khaje.c`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/clk/qcom/gcc-khaje.c) (`1400000+0x1f0000`) | **0 discrepancias de offset** en los 164 clocks, 13 resets y 4 escrituras de probe (`0x17028`, `0x2b004`, `0x1702c`, `0x36004`) y GDSCs (`gcc_usb30_prim_gdsc=0x1a004` == live `141a004.qcom,gdsc`). |
| **RPMCC / RPMPD** | `qcom,rpmcc-sm6225` (`skip_clks_handoff=true`), `qcom,sm6115-rpmpd` (`VDDCX`/`VDDMX`/`LPI`) | `qcom,rpmcc-bengal` + `pm6125_s3_level`/`s5_level`/`l2_level`/`l3_level` | Compatible; `skip_clks_handoff=true` evita retener votos innecesarios. |
| **PM6125 Reguladores RPM** | `vreg_l4a` (880–1050 mV), `vreg_l12a` (1620–1980 mV), `vreg_l15a` (2700–3544 mV) | Live: `l4=880 mV`, **`l12=1704 mV`**, **`l15=3050 mV`** | **Corregido** en `sm6225-samsung-a235m.dts` (`l12 >= 1704 mV`, `l15 >= 3050 mV`). |
| **USB HS PHY (`1613000`)** | `qcom,usb-snps-hs-7nm-phy`, `0x1613000+0x110`, reset `0` (`0x1c000`), solo clock `"ref"` | `qcom,usb-hsphy-snps-femto`, `0x1613000+0x110`, reset `0`, clocks `"ref_clk_src"` + **`"cfg_ahb_clk"` (`GCC_AHB2PHY_USB_CLK`, `0x1d008`)** | **Corregido** en `sm6225.dtsi`: añadido `<&gcc GCC_AHB2PHY_USB_CLK>` como `"cfg_ahb"`. |
| **USB DWC3 (`4ef8800`/`4e00000`)** | `qcom,dwc3` + `snps,dwc3`, 6 clocks GCC, `GCC_USB30_PRIM_BCR` (`0x1a000`), `GCC_USB30_PRIM_GDSC` (`0x1a004`), IRQs `302,422,184,188,255`, `iommus=<&apps_smmu 0x120 0>`, `dr_mode="peripheral"`, `high-speed` | `running.dts:7060-7106`: exactos 6 clocks, BCR, GDSC, IRQs `0x12e/0x1a6/0xb8/0xbc/0xff`, `iommus=0x120`, `high-speed` | **100 % verificado.** `dwc3_qcom_vbus_override_enable()` habilita VBUS override en modo `peripheral` sin requerir extcon/S2MU106. |
| **DISPCC (`5f00000`) / GPUCC (`5990000`) / GMU (`596a000`)** | Presentes en E4 DTB, **sin driver built-in** en `Image` E4 | `dispcc-khaje`, `gpucc-khaje`, `kgsl-3d0` | **Deshabilitados** en E5 Stage 0 (diferidos a Stage 6). |
| **QFPROM (`1b40000`)** | `0x1b40000+0x7000`, `nvmem_qfprom.ko` built-in | `0x1b40000+0x7000`, fuses en `0x20f0`, `0x6006..0x6030` | Compatible, pero no esencial → **deshabilitado** en E5 Stage 0 (Stage 3). |
| **SPMI (`1c40000`) + PM6125 + MPM (`45f01b8`) + TSENS (`4411000`)** | `spmi` (5 regiones exactas), `mpm` (`0x45f01b8+0x48`, `apcs_glb 1`), `tsens` (`0x4411000+0x1ff`, `0x4410000+0x8`) | `spmi` exacto; `wake-gic` usa `0x45f01b8` + IPC `0xf011008`; `tsens` exacto (16 sensores) | No necesarios para USB ACM ni initramfs → **deshabilitados** en E5 Stage 0 (reintroducción en Stages 1–2). |
| **CPUFreq HW (`f521000`/`f523000`) + WDT (`f017000`)** | Direcciones exactas; `qcom_wdt` (`SPI 3`) y `cpufreq-hw` built-in | Direcciones exactas (`freq-domain0/1`, `msm-watchdog`) | **Deshabilitados** en E5 Stage 0 (Stage 1) para aislar bring-up mínimo. |
| **PSCI & CPU Idle States** | CPU `0x40000003`, Cluster `0x41000043`, CCI `0x42000343`; `/pmu` eliminado | [`running.dts:8558-8732`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L8558-L8732): CPU mode `0x3`, L2 PC `0x4`, System/CCI PC `0x3` | **100 % verificado.** |
| **QUPv3 SE4 UART (`4a90000`)** | `0x4a90000+0x4000`, `SPI 331`, `gpio12/13` (`qup4`), `iommus=0xe3` | Exacto en `running.dts:11382`, pero ABL reescribe `console=null` y no hay cable UART físico | **Deshabilitado** en E5 Stage 0 (Stage 2). |
