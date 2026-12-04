# Khaje Core — Investigación Técnica (Fases 0 y 1)

Fecha: 2026-12-03  
Objetivo: Soporte experimental base de Qualcomm Snapdragon 680 (**SM6225 / Khaje**) sobre Linux 6.6 para Samsung Galaxy A23 4G (**SM-A235M**, revisión de placa `09`).

## 1. Auditoría de árboles locales (Fase 0)

> Nota de rutas reales en el entorno local: los árboles presentes en `$HOME` corresponden a `/home/denissierra/kernel-4.19.157` (referencia, solo lectura) y `/home/denissierra/linux-6.6` (destino experimental).

### 1.1 Árbol de referencia `/home/denissierra/kernel-4.19.157` (solo lectura)
- Versión (`Makefile`): **Linux 4.19.157** (sin repositorio Git).
- Soporte SM6225/Khaje y Samsung A23 identificado:
  - Clocks: `drivers/clk/qcom/gcc-khaje.c`, `dispcc-khaje.c`, `gpucc-khaje.c`, `debugcc-khaje.c`, `gcc-bengal.c`, `dispcc-bengal.c`, `gpucc-bengal.c`.
  - Bindings de clocks: `include/dt-bindings/clock/qcom,gcc-khaje.h`, `qcom,dispcc-khaje.h`, `qcom,gpucc-khaje.h`, `include/dt-bindings/phy/qcom,khaje-qmp-usb3.h`.
  - Pinctrl: `drivers/pinctrl/qcom/pinctrl-khaje.c`, `pinctrl-bengal.c`.
  - MPM: `drivers/irqchip/qcom-mpm-khaje.c` (mapeo exacto de pines MPM a GIC hwirq de Khaje).
  - UFS PHY: `drivers/phy/qualcomm/phy-qcom-ufs-qmp-v4.c` / `.h`.
  - DTS de placa Samsung A23: `arch/arm64/boot/dts/samsung/a23/` (`khaje-sec.a23.09.dtsi`, `khaje-sec-a23-common.dtsi`, `khaje-sec-a23-pm-common.dtsi`, `khaje-sec-a23-pinctrl-r09.dtsi`, `khaje-sec.a23_ltn_open.dtsi`, etc.).
  - Defconfig de referencia: `arch/arm64/configs/a23_eur_open_defconfig`.
- Evidencia de placa efectiva adicional (solo lectura, extraída previamente del SM-A235M por OpenBluetooth):
  - `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dtb` (SHA256 `8b4b36638def280f7ce684f4c6e3229ba6c5e04477b5f7f64f81827a496a8491`) y su decompilación `a23-running.dts`.

### 1.2 Árbol de destino `/home/denissierra/linux-6.6`
- Versión (`Makefile`): **Linux 6.6.163** (`e2bb30811e063ce0db964484357973b855b06572`, tag `v6.6.163`, rama `linux-6.6.y`, remoto `stable/linux.git`).
- Worktrees existentes antes de iniciar Khaje Core:
  - `/home/denissierra/linux-6.6` (`linux-6.6.y`, limpio).
  - `/home/denissierra/OpenBluetooth-A23/worktrees/linux-6.6` (rama `openbluetooth/a23-6.6`, commit `ae6a2b627`).
- Aislamiento de Khaje Core: se creó un worktree independiente en `/home/denissierra/KhajeCore-A23/worktrees/linux-6.6` sobre la rama `khaje-core/sm6225-6.6` a partir de `linux-6.6.y` (`e2bb30811`), sin modificar la rama base, ni el árbol 4.19.157, ni los worktrees de OpenBluetooth/OpenModem.
- Estado previo en Linux 6.6.163:
  - **Cero soporte nativo para SM6225/Khaje** (solo un comentario en `drivers/gpu/drm/msm/adreno/adreno_device.c` indicando que Khaje aún no estaba soportado).
  - **Soporte existente reutilizable**:
    - `arch/arm64/boot/dts/qcom/sm6115.dtsi` y `pm6125.dtsi`.
    - `drivers/pinctrl/qcom/pinctrl-sm6115.c` (geometría de tiles y mux funcionales idénticos a Khaje).
    - `drivers/clk/qcom/clk-smd-rpm.c`, `drivers/pmdomain/qcom/rpmpd.c`, `drivers/soc/qcom/smd-rpm.c`, `drivers/soc/qcom/rpm_master_stats.c`.
    - `drivers/irqchip/irq-qcom-mpm.c`, `drivers/firmware/qcom_scm.c`, `drivers/soc/qcom/smem.c`, `drivers/soc/qcom/smp2p.c`, `drivers/mailbox/qcom-apcs-ipc-mailbox.c`, `drivers/remoteproc/qcom_q6v5_pas.c`.
    - `drivers/phy/qualcomm/phy-qcom-snps-femto-v2.c` (`qcom,usb-snps-hs-7nm-phy` ya presente en 6.6.163).
    - `drivers/gpu/drm/msm/msm_mdss.c` (`sm6115_data` ya incluye la configuración UBWC 1.0/2.0 requerida por SM6225 en 6.6).
  - **Brechas detectadas en 6.6.163 respecto a SM6225**:
    - Faltan `gcc-sm6225.c`, `dispcc-sm6225.c`, `gpucc-sm6225.c` (Khaje usa PLLs Lucid/Zonda, incompatibles con los PLLs de SM6115).
    - `clk-alpha-pll.c` en 6.6.163 no ajusta `L` ni recalcula alfa negativo en PLLs Zonda (bit 15 = signo) y `clk_trion_pll_configure()` ignora `SUPPORTS_FSM_LEGACY_MODE` (impide el enganche de `gpll10`).
    - `clk-smd-rpm.c` vota `INT_MAX` en `clk_smd_rpm_handoff()` para todos los relojes no reclamados.
    - Falta el controlador de interconnect `drivers/interconnect/qcom/sm6115.c` (`qcm2290.c` en 6.6.163 carece de los endpoints UFS/CDSP/TLMM de SM6115/SM6225).
    - `phy-qcom-qmp-ufs.c` no incluye tablas QMP v4 de 2 carriles HS-G3 para SM6225.
    - `net/qrtr/ns.c` sufre una condición de carrera `-EAGAIN` en `announce_servers()` cuando el módem/DSP envía `HELLO` antes que el nodo local.
    - Falta `sm6225.dtsi` y `sm6225-samsung-a235m.dts`.

## 2. Investigación de implementaciones abiertas (Fase 1)

### 2.1 Proyecto `sleeply4cat/aupad-linux`
- Repositorio: `https://github.com/sleeply4cat/aupad-linux`
- Commit fijado: `13a818781fc1c86c54b13c3502e8ef47d96dcda2` (`docs: research theses and a full tool index`)
- Licencia de parches de kernel: **GPL-2.0** (documentado en `README.md`).
- Base original del port: Linux **7.3.1** (CHUWI AuPad, SM6225-PRO `0x24a`, con PM6125 + PM7250B + PM8008).
- Hallazgos clave verificados contra nuestras fuentes locales:
  1. **GCC/DISPCC/GPUCC**: `tools/gcc_port.py` y `tools/cc_port.py` convierten los drivers 4.19 GPL-2.0 de Khaje a mainline preservando todos los registros. Al ejecutar `gcc_port.py` sobre nuestro `~/kernel-4.19.157/drivers/clk/qcom/gcc-khaje.c`, solo difieren 2 detalles frente a `aupad-linux`: el árbol Samsung añade `F(300000, ...)` para SDCC2 y Linux 6.6 no usa el flag post-6.6 `HW_CTRL_TRIGGER` en `gcc_vcodec0_gdsc`.
  2. **Diferencia crítica de SKU GPU (SM6225 vs SM6225-PRO)**: `aupad-linux` añade 1260 MHz en `gpucc` y `gpu_opp_table` (tableta con SM6225-PRO `0x24a`). Tanto `~/kernel-4.19.157/drivers/clk/qcom/gpucc-khaje.c` como `a23-running.dts` confirman que el SM-A235M es **SM6225 estándar (`0x206`) con tope de 1114.8 MHz**. Se mantuvo el tope en **1114.8 MHz** para no sobreacelerar el silicio del A23.
  3. **Diferencias críticas de API entre Linux 7.3.1 y Linux 6.6.163**:
     - `qcom_cc_really_probe()`: toma `struct platform_device *pdev` en 6.6.163 (en 7.3 toma `&pdev->dev`).
     - Etiquetas en `sm6115.dtsi`: en 6.6.163 son `CPU0`, `CPU4`, `CLUSTER_0_PD`, `CLUSTER_1_PD`, `CLUSTER_0_SLEEP_1`, `CLUSTER_1_SLEEP_1` (en 7.3 pasaron a minúsculas).
     - `ufs_mem_phy`: en 6.6.163 `sm6115.dtsi` tiene el subnodo legado `ufs_mem_phy_lanes`; el driver `phy-qcom-qmp-ufs.c` de 6.6.163 ya soporta el binding plano (`qmp_ufs_parse_dt`) si se elimina `&ufs_mem_phy_lanes` y se especifica `reg = <0x0 0x04807000 0x0 0xe00>` + `#phy-cells = <0>`.
     - `struct qmp_phy_cfg` en 6.6.163 requiere `.clk_list` y `.num_clks` explícitos (`sdm845_ufs_phy_clk_l`) y no posee el campo `.max_supported_gear`.
     - UBWC en 6.6.163 vive dentro de `drivers/gpu/drm/msm/msm_mdss.c` (`sm6115_data`), no en `drivers/soc/qcom/ubwc_config.c`.
     - `clk-alpha-pll.c` en 6.6.163 carece de `zonda_pll_adjust_l_val()` (se añadió la versión corregida + `clk_zonda_pll_recalc_rate()`).
  4. **Elementos de CHUWI AuPad NO copiados al A23**:
     - PM7250B y PM8008 (deshabilitados en SM-A235M; el A23 usa PM6125 + S2MU106).
     - Panel FT8201P, táctil I2C FT8201, fuel gauge CW2015, cámaras OV13B10/GC5035, PWM backlight PM6125, stub/EUD.
     - `gpio-reserved-ranges = <0 4>, <14 4>` (en SM-A235M, GPIO 0–3 son usados por HLOS para `qupv3_se0_spi` táctil Novatek NT36672C).
     - Mapa `reserved-memory` de AuPad (en SM-A235M el módem, ADSP, IPA, GPU, `removed_mem` y las regiones Samsung TZ/TIMA/RKP/UH/ramoops/modem_shared tienen bases y tamaños distintos, tomados literalmente de `a23-running.dts`).

### 2.2 Linux upstream (`torvalds/linux`)
- Interconnect SM6115/SM6225: `drivers/interconnect/qcom/sm6115.c` e `include/dt-bindings/interconnect/qcom,sm6115.h` en commit upstream `2adc731188b6123fc44ac01480ac381b41f8d6c6` (**GPL-2.0-only**). Verificado contra el árbol `ad_hoc_bus` de `a23-running.dts`: el 100 % de los RPM master/slave IDs del driver upstream coincide con SM-A235M. Backporteado a 6.6.163 añadiendo soporte para `ab_coeff` en `icc-rpm.h`/`icc-rpm.c`.

## 3. Reglas de trazabilidad y estado de validación
- Todo valor de dirección física, IRQ, clock, regulador y región de memoria reservada proviene de `a23-running.dts`, `~/kernel-4.19.157`, Linux 6.6.163 o commits fijados de upstream/`aupad-linux`.
- Ningún componente ha sido probado físicamente todavía sobre el SM-A235M; todo el trabajo permanece en estado experimental offline.
