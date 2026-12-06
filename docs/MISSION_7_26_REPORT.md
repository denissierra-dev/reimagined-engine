# MISIÓN 7.26 — E5: SM6225 Hardware Bring-up — Informe Técnico Completo

**Fecha:** 2026-12-05  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`, ADB `R58T43LK9LJ`)  
**Estado de la misión:** **Fases A, B, C, D, E y F (preparación, auditoría, adaptación nativa, empaquetado E5 y validación offline) COMPLETADAS — A LA ESPERA DE AUTORIZACIÓN EXPLÍCITA PARA PRUEBA FÍSICA DE E5**

---

## 1. Fase A — Preservación e independencia de desarrollo

- **Referencia inmutable E4:** Todos los artefactos de [`first-boot/mission-7.25/`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.25/) superaron `sha256sum -c MISSION_7_25_SHA256SUMS.txt` (**14/14 PASS**). No han sido modificados.
- **Respaldos originales 4.19.157:** [`backup-live-2026-12-04/boot.img`](file:///home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img) (`fdf58351...`) y [`dtbo.img`](file:///home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img) (`9d490f7e...`) verificados intactos e idénticos a las particiones activas del dispositivo.
- **Árbol base `worktrees/linux-6.6`:** Intacto en `f2b0b8d31` (`khaje-core/sm6225-6.6`). Kernel funcional Samsung `4.19.157` intacto.
- **Nuevo worktree independiente para E5:** [`/home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5) en rama `khaje-core/sm6225-6.6-e5`.
- **Reutilización binaria verificada:** Se conservan **sin recompilar** el `Image.gz` (`6.6.163-00026-gd9399bbfbb82`), `initramfs-khaje-diag-v2.cpio.gz` y `dtbo-control-e3-g.img` de E4.

---

## 2. Fase B y Fase C — Hallazgos confirmados sobre H1–H4

### Hechos confirmados con evidencia de código fuente y hardware vivo

1. **H1 — TLMM / Pinctrl (CAUSA RAÍZ PRIMARIA DEL FALLO XPU/NOC EN E4):**
   - **Traducción de direcciones verificada (NO era error):** La base única `0x400000` de Samsung 4.19 con offsets `WEST=+0x100000`, `SOUTH=+0x500000`, `EAST=+0x900000` traduce exactamente a las tres regiones de `sm6115.dtsi` (`0x500000`, `0x900000`, `0xd00000`). Los 113 GPIOs (`0..112`) tienen **0 discrepancias de tile** y los pines especiales (`sdc1_*=0x575000`, `sdc2_*=0x973000`, `ufs_reset=0x578000`) coinciden en dirección física exacta ([`audit_pinctrl.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/audit_pinctrl.py)).
   - **Causa real del crash en E4:** El dispositivo físico SM-A235M ejecuta `CONFIG_FINGERPRINT_SECURE=y` (`CONFIG_SEC_FACTORY=n`, `CONFIG_MST_LDO=n`, confirmado en `/proc/config.gz` vivo) y [`pinctrl-khaje.c:1539-1547`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c#L1539-L1547) declara `khaje_reserved_gpios = {14, 15, 16, 17, -1}` (QUPv3 SE5 SPI, propiedad de TrustZone/XPU). Por el contrario, QUPv3 SE0 SPI (`GPIO 0–3`, `4a80000.spi` touchscreen) es HLOS activo en SM-A235M.
   - En Linux 6.6, `sm6115_tlmm_init` se registra en `arch_initcall` (`0xffff800081e6af14`) y prueba sincrónicamente `pinctrl@500000` durante `of_platform_default_populate_init` (`arch_initcall_sync`). [`drivers/gpio/gpiolib.c:876-882`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/gpio/gpiolib.c#L876-L882) invoca `msm_gpio_get_direction(gc, i)` para todo `i` válido (`0..113`). Al faltar `gpio-reserved-ranges` en E4, la lectura de `GPIO_14` (`readl(0x0050E000)`) violó la protección XPU de TrustZone inmediatamente tras SMP, antes de que `gcc_sm6225`, `qcom_scm`, `rpm`, `arm_smmu`, `dwc3` o `/init` llegaran siquiera a ejecutarse.
   - **Solución nativa:** `gpio-reserved-ranges = <14 4>;` en `&tlmm` (soportado nativamente por `gpiolib.c:481-544` en `Image` E4 sin recompilar ni duplicar `pinctrl-sm6115.c`).

2. **H2 — Interconnect / NoC (`qnoc-sm6115.c`):**
   - Los 15 IDs RPM master/slave presentes en `sm6115.c` coinciden 100 % con `running.dts`, y todos sus nodos tienen `ap_owned = false`, por lo que `qnoc_probe()` **no realiza escrituras MMIO QoS** ([`icc-rpm.c:550`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/icc-rpm.c#L550)).
   - Sin embargo, `sm6115.c` carece de nodos exclusivos de SM6225 (`MASTER_UFS_MEM=167`, `SLAVE_QHS_UFS_MEM_CFG=262`, `fab_gpu_vert=165/266`), manipula `RPM_SMD_IPA_CLK` y clocks AXI en probe y registra `.sync_state = icc_sync_state`.
   - **Acción:** Deshabilitado en E5 Stage 0 (sin dependencias rotas) y diferido a Stage 4.

3. **H3 — SMMU, Crypto BAM y XPU:**
   - **`cryptobam@1b04000` (`bam_dma.ko`, built-in):** Riesgo real XPU/NoC porque [`bam_dma.c:1204-1207`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/dma/qcom/bam_dma.c#L1204-L1207) lee `0x01b05000`/`0x01b05008` sin voto NoC en CE0 compartido con TZ (`qcom,ce-hw-shared`), mientras `qcrypto.ko` ni siquiera está built-in. **Deshabilitado** junto a `crypto@1b3a000` y `rng@1b53000`.
   - **`apps_smmu@c600000`:** MMIO (`0xc600000+0x80000`), 65 IRQs (`SPI 81, 88..151`) y Stream ID USB (`0x120`) 100 % idénticos a Stock; `arm-smmu-qcom.c` soporta `qcom,sm6115-smmu-500` con `bypass_quirk`. Se mantiene habilitado para DMA de `usb_dwc3`.
   - **`adreno_smmu@59a0000`:** Diferido en E4 (sin `gpucc` built-in); deshabilitado explícitamente en E5 Stage 0.

4. **H4 — Clocks, USB HS PHY, PM6125 y otros periféricos:**
   - **GCC (`gcc-sm6225.c`):** 164/164 clocks y 13/13 resets coinciden con `gcc-khaje.c` (0 diferencias de offset).
   - **Bug real detectado en `&usb_hsphy` (`sm6225.dtsi:245`):** Faltaba el clock `"cfg_ahb"` (`<&gcc GCC_AHB2PHY_USB_CLK>`, `0x1d008`) presente en Stock `running.dts:7145` y soportado por `phy-qcom-snps-femto-v2.c:154`. **Corregido en `sm6225.dtsi`.**
   - **Voltajes mínimos PM6125 USB PHY:** En el dispositivo vivo `l4=0.880 V`, `l12=1.704 V`, `l15=3.050 V`. Elevados los mínimos de `vreg_l12a` (`1704000 uV`) y `vreg_l15a` (`3050000 uV`) en `sm6225-samsung-a235m.dts`.
   - **Discrepancia `rpm-stats` (`0x4690000` vs Stock `0x4600000` + `0x4690014`):** Sin impacto en E4 (`qcom_stats` no built-in), deshabilitado en E5 Stage 0 y documentado para Stage 6.
   - **Descartados como ejecutables en E4 por prueba binaria ([`e4-driver-matches.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-driver-matches.txt)):** `gpucc`, `dispcc`, `gmu_wrapper`, `crypto`, `rng`, `rpm-stats`, `master-stats`, `pm8998-pon` no tienen driver built-in en `Image` E4.

---

## 3. Fases D, E y F — Entregables, commits y verificación

### Documentación generada
1. [`MISSION_7_26_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/MISSION_7_26_REPORT.md) (este informe)
2. [`SM6225_HARDWARE_COMPATIBILITY_MATRIX.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_HARDWARE_COMPATIBILITY_MATRIX.md)
3. [`SM6225_MMIO_AUDIT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_MMIO_AUDIT.md)
4. [`SM6225_DRIVER_DEPENDENCY_GRAPH.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_DRIVER_DEPENDENCY_GRAPH.md)
5. [`E5_MINIMAL_BOOT_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/E5_MINIMAL_BOOT_REPORT.md)
6. [`MISSION_7_26_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/MISSION_7_26_SHA256SUMS.txt)

### Commits reproducibles en `worktrees/linux-6.6-e5` (`khaje-core/sm6225-6.6-e5`)
- `03e47f31b` — `arm64: dts: qcom: sm6225: fix TLMM TZ-reserved GPIOs and SM-A235M USB/CE0 wiring`
- `ddd50f15e` — `arm64: dts: qcom: sm6225: add E5 minimal hardware bring-up DTS for SM-A235M`

### Candidato E5 listo para autorización física
- **BOOT:** [`boot-e5-minimal-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/boot-e5-minimal-linux-6.6.img) — `14 712 832` B — SHA256 `661474773b824714b1891ffe24f3b4a4c283655a77283d0e119d3770a9161b50`
- **DTBO:** [`dtbo-control-e3-g.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/dtbo-control-e3-g.img) — `4 096` B — SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Validación offline ABL / `libufdt 780c3b0f`:** `PASS` (`out_fdt_size = 76 467`, `used = 72 597`, `slack = +3 870 B`, `0-line` DTS diff en los 4 motores).

---

## 4. Separación explícita: Hechos vs Hipótesis vs Pendiente

- **Hechos confirmados:** Causa raíz de H1 (GPIOs 14–17 TZ-owned + `gpiolib.c:876` + ausencia de `gpio-reserved-ranges`), equivalencia física de tiles TLMM, ausencia de `GCC_AHB2PHY_USB_CLK` en `&usb_hsphy`, voltajes reales PM6125 `L4/L12/L15`, ausencia de escrituras QoS MMIO en `qnoc-sm6115.c`, riesgo de `cryptobam@1b04000`, 0 diferencias de offset en 164 clocks de `gcc-sm6225.c`, 0 initcalls DT-independientes peligrosos en `Image` E4, y PASS offline en 4 motores (`+3 870 B` slack).
- **Hipótesis pendiente de confirmación física:** Que al corregir H1 (`gpio-reserved-ranges = <14 4>`), `usb_hsphy` (`cfg_ahb` + rails) y aislar los 36 nodos no esenciales, Linux 6.6 supere completamente los errores `TZBSP_ERR_FATAL_{NOC_ERROR,XPU_VIOLATION}`, permanezca estable durante la ventana de observación y enumere el gadget USB ACM (`1d6b:0104`, `"KhajeCore6.6"`) desde `initramfs-khaje-diag-v2`.
- **Pendiente:** Autorización explícita del propietario para ejecutar la prueba física controlada de E5 (`BOOT` + `DTBO` exclusivamente).
