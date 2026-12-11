# Matriz de Controladores de Código Abierto — Khaje Core (SM6225 / Linux 6.6.163)

Cada componente registra fuente original, licencia, commit fijado, compatibilidad, modificaciones realizadas, estado de integración, estado de compilación, estado de validación física y dependencias pendientes.

| Componente / Archivo | Fuente original | Licencia | Commit fijado | Compatibilidad SM6225 | Modificaciones realizadas | Integración | Compilación 6.6 | Validación física | Dependencias pendientes |
|---|---|---|---|---|---|---|---|---|---|
| `drivers/clk/qcom/clk-alpha-pll.c` | Linux 6.6.163 + `aupad-linux` (`0001`, `0019`) + local `4.19` | GPL-2.0 | `e2bb30811` / `42e83532372f` / `f1c8f5af9b4e` | Requerido para Lucid (`gpll10`) y Zonda (`gpll9`, `gpu_cc_pll0`) | Añadidos `zonda_pll_adjust_l_val()`, `clk_zonda_pll_recalc_rate()` y `SUPPORTS_FSM_LEGACY_MODE` en `clk_trion_pll_configure()` | Integrado (`a6fa9d1eb`) | OK (`clk-alpha-pll.o`) | Pendiente | Pruebas de arranque y lock de `gpll9`/`gpll10`/`gpu_cc_pll0` |
| `include/dt-bindings/clock/qcom,{gcc,sm6115-dispcc,sm6115-gpucc}.h` | Linux 6.6.163 + `aupad-linux` (`0002`) + local `4.19` | GPL-2.0-only OR BSD-2-Clause | `e2bb30811` / `dc25e57fdd87` | Compatible (extiende IDs SM6115 sin romperlos) | Añadidos IDs GCC 167..175, reset 12, DISPCC 22..23 + `DISP_CC_MDSS_CORE_BCR`, GPUCC 17 | Integrado (`0604b1a18`) | OK (DTS + drivers) | Pendiente | Bindings YAML propios si se envía a upstream |
| `drivers/clk/qcom/gcc-sm6225.c` | Local `kernel-4.19.157/drivers/clk/qcom/gcc-khaje.c` + `gcc_port.py` (`aupad-linux`) | GPL-2.0-only | `13a818781fc1` + árbol 4.19 local | Nativo SM6225 (Lucid/Zonda PLLs) | Generado de Samsung 4.19 `gcc-khaje.c` (incluye `F(300000)` SDCC2), adaptado a `qcom_cc_really_probe(pdev, ...)` | Integrado (`24be0af55`) | OK (`gcc-sm6225.o`, built-in) | Pendiente | Comparar `/sys/kernel/debug/clk/clk_summary` en primer arranque |
| `drivers/clk/qcom/dispcc-sm6225.c` | `aupad-linux` (`0003`) verificado 1:1 vs `4.19 dispcc-khaje.c` | GPL-2.0-only | `eb372c255e42` | Nativo SM6225 (`mdss_gdsc = 0x1004`, BCR `0x1000`) | Adaptado a `qcom_cc_really_probe(pdev, ...)` | Integrado (`24be0af55`) | OK (`dispcc-sm6225.o` / `.ko`) | Pendiente | Bring-up display panel NT36672C (Nivel 4) |
| `drivers/clk/qcom/gpucc-sm6225.c` | `aupad-linux` (`0003`) verificado 1:1 vs `4.19 gpucc-khaje.c` | GPL-2.0-only | `eb372c255e42` | Nativo SM6225 (Zonda PLL0 + Lucid PLL1) | Adaptado a `qcom_cc_really_probe(pdev, ...)`; tope ajustado a 1114.8 MHz (SM6225 estándar A23) | Integrado (`24be0af55`) | OK (`gpucc-sm6225.o` / `.ko`) | Pendiente | Firmware `a630_sqe.fw` / `a610_zap.*` y voto MX |
| `drivers/clk/qcom/clk-smd-rpm.c` | Linux 6.6.163 + `aupad-linux` (`0045`) | GPL-2.0 | `e2bb30811` / `1afad790b912` | Compatible con `qcom,rpmcc-sm6225` | Añadido `skip_clks_handoff` y descriptor dedicado `rpm_clk_sm6225` | Integrado (`dd28f29d5`) | OK (`clk-smd-rpm.o`, built-in) | Pendiente | Medir votos XO/vlow en suspensión |
| `drivers/interconnect/qcom/sm6115.c` + `icc-rpm.{c,h}` + `qcom,sm6115.h` | Linux upstream (`torvalds/linux`) | GPL-2.0-only | `2adc731188b6` | Verificado 100 % contra IDs RPM de `a23-running.dts` | Backport `ab_coeff` a `icc-rpm.{c,h}` y `.remove = qnoc_remove` para API 6.6 | Integrado (`998261a2f`, `77a4281db`) | OK (`icc-rpm.o`, `sm6115.o`, built-in) | Pendiente | Rutas `interconnects` de UFS y periféricos adicionales |
| `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` | Linux 6.6.163 + `aupad-linux` (`0004`) | GPL-2.0 | `e2bb30811` / `3ce0c4f30eb4` | Nativo SM6225 (2 carriles QMP v4 HS-G3) | Añadidas tablas `sm6225_ufsphy_{tx,rx,pcs}` y `sm6225_ufsphy_cfg` adaptadas a 6.6 `struct qmp_phy_cfg` | Integrado (`64534d5e0`) | OK (`phy-qcom-qmp-ufs.o`, built-in) | Pendiente | Habilitar `&ufs_mem_hc`/`&ufs_mem_phy` tras prueba segura solo-lectura |
| `net/qrtr/ns.c` | Linux 6.6.163 + `aupad-linux` (`0010`) | GPL-2.0 OR BSD-3-Clause | `e2bb30811` / `97191b0f1579` | Necesario para arranque de módem/DSP en SM6225 | Reintento en `-EAGAIN` hasta 1 s en `announce_servers()` | Integrado (`0f88c8dd1`) | OK (`ns.o`, built-in) | Pendiente | Coordinación con OpenModem / `rmtfs` / `pd-mapper` |
| `drivers/pinctrl/qcom/pinctrl-sm6115.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Confirmado: 0 diferencias de tiles/direcciones/mux funcionales vs `pinctrl-khaje.c` | Ninguna (reutilizado íntegro) | Ya presente | OK (`pinctrl-sm6115.o`, built-in) | Pendiente | Confirmar propiedad TZ de GPIO 14–17 (SE5) |
| `drivers/phy/qualcomm/phy-qcom-snps-femto-v2.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible vía `qcom,usb-snps-hs-7nm-phy` | Ninguna | Ya presente | OK (`phy-qcom-snps-femto-v2.o`, built-in) | Pendiente | Habilitar `&usb`/`&usb_hsphy` en pruebas físicas |
| `drivers/irqchip/irq-qcom-mpm.c` | Linux 6.6.163 (upstream) | GPL-2.0-only | `e2bb30811` | Compatible con vMPM en `0x045f01b8` | Ninguna | Ya presente | OK (`irq-qcom-mpm.o`, built-in) | Pendiente | Verificar despertar SPMI/TSENS0 en `s2idle` |
| `drivers/soc/qcom/rpm_master_stats.c` | Linux 6.6.163 (upstream) | GPL-2.0-only | `e2bb30811` | Compatible con 5 masters v2 en `0x045f0150` | Ninguna | Ya presente | OK (`rpm_master_stats.o`, módulo) | Pendiente | Lectura en `debugfs` durante pruebas |
| `drivers/firmware/qcom_scm.c` | Linux 6.6.163 (upstream) | GPL-2.0-only | `e2bb30811` | Compatible (incluye `qcom,dload-mode` en `0x3d3000`) | Ninguna | Ya presente | OK (`qcom_scm.o`, built-in) | Pendiente | Validar llamadas SCM/PAS reales |
| `drivers/soc/qcom/{smem,smp2p,smd-rpm}.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible (`smem@46000000`, `tcsr_mutex 3`, GLINK RPM) | Ninguna | Ya presente | OK (built-in) | Pendiente | Arranque físico y prueba con RPM/DSP |
| `drivers/pmdomain/qcom/rpmpd.c` & `drivers/regulator/qcom_smd-regulator.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible con PM6125 + esquinas RPM | Ninguna | Ya presente | OK (built-in) | Pendiente | Verificar voltajes reales de rieles PM6125 |
| `drivers/tty/serial/qcom_geni_serial.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible con `uart4` (SE4) y `uart3` (SE3) | Ninguna | Ya presente | OK (`qcom_geni_serial.o`, built-in) | Pendiente | Consola `ttyMSM0` y handoff Bluetooth |
| `drivers/watchdog/qcom-wdt.c` & `drivers/thermal/qcom/tsens.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible (`wdt@f017000`, `tsens0@4411000`, 16 sensores) | Ninguna | Ya presente | OK (built-in) | Pendiente | Confirmar lecturas térmicas y pet de WDT |
| `drivers/remoteproc/qcom_q6v5_pas.c` | Linux 6.6.163 (upstream) | GPL-2.0 | `e2bb30811` | Compatible para PAS MPSS/ADSP/CDSP | Ninguna | Ya presente | OK (`qcom_q6v5_pas.o`, módulo) | Pendiente | Firmware propietario del silicio + `rmtfs`/`pd-mapper` |
| `arch/arm64/boot/dts/qcom/{sm6225.dtsi,sm6225-samsung-a235m.dts}` | Khaje Core (basado en `sm6115.dtsi`, `pm6125.dtsi`, `a23-running.dts`, `aupad-linux`) | BSD-3-Clause | `87f56ad70` | Nativo SM6225 + SM-A235M rev 09 | Archivos nuevos; `sm6115.dtsi` intacto | Integrado (`87f56ad70`) | OK (`W=1`, 0 warnings propios) | Pendiente | Validación `dt-schema` + primer arranque autorizado |

## Estado Integración E8 — Misiones 7.29 y 7.30 (2026-12-06)
- **Validado físicamente en `E8-BASE`:** Khaje Core (CPU/GCC/RPM/PM6125/TLMM `<14 4>`/SMMU/pstore), TSENS (`16/16`), Interconnect (`6/6`, `qnoc-sm6225` built-in sin conflictos), USB Dual-ACM (`dwc3` + `phy-qcom-snps-femto-v2`).
- **Compilado in-tree y listo para prueba de solo lectura (`E8-U`):** OpenUFS U0–U4 (`ufs-qcom`, `phy-qcom-qmp-ufs` PCS A235M + `qref`) + Interconnect nativo SM6225 Stage I2 (`qnoc-sm6225`).
- **Integrado y compilado (`disabled` en DT):** OpenDisplay (`dispcc-sm6225`, `msm.ko` DPU 6.10, `panel-novatek-nt36672c-pm6585jb3` 90 Hz / 396 registros, `s2dps01a01`), OpenPower P3 (`qcom-spmi-pmic` dual-USID + boundaries `=m`), OpenModem (`qrtr`/`rmnet`/`ipa`/`pas`), OpenBluetooth (`hci_qca`/`btqca`).

## Actualización Misión 7.31 (`E8-U`, 2026-12-06)
- **QMP v4 UFS PHY (`phy-qcom-qmp-ufs`, `4807000.phy`):** `probe() = 0` validado físicamente en SM-A235M.
- **`qnoc-sm6225` y `ufs-qcom`:** Bloqueados por 2 bugs exactos de 1 línea (`sm6225.c:1487` `.name` duplicado y upstream `ufs-qcom.c:1069` NULL deref en `ufs_qcom_setup_clocks`); listos para corrección en `E8-U2`.


---

## Actualización Misión 7.31.1 (2026-12-06)

| Subsistema / Driver | Archivo | Estado tras Misión 7.31.1 |
|---|---|---|
| **Interconnect SM6225 Stage I2** | `drivers/interconnect/qcom/sm6225.c` | **CORREGIDO EN CÓDIGO Y COMPILADO (`990290ab0`)** — `.driver.name = "qnoc-sm6225"` coexiste con `qnoc-sm6115` en `Image`; pendiente validación física `E8-U2`. |
| **Host UFS Qualcomm (`4804000.ufshc`)** | `drivers/ufs/host/ufs-qcom.c` | **CORREGIDO EN CÓDIGO Y COMPILADO (`be28eaf12`)** — `if (!host) return 0;` movido antes de `host->generic_phy` en `ufs_qcom_setup_clocks()`; pendiente validación física `E8-U2`. |
| **PHY UFS QMP (`4807000.phy`)** | `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` | **VALIDADO FÍSICAMENTE (`M7.31`, `rc=0`, `2 552 µs`)** — intacto en `E8-U2`. |


---

## Actualización Misión 7.32 (2026-12-06)

| Subsistema / Driver | Archivo | Estado físico tras Misión 7.32 |
|---|---|---|
| **Interconnect SM6225 Stage I2** | `drivers/interconnect/qcom/sm6225.c` | **BINDING `6/6` VALIDADO FÍSICAMENTE (`rc=0`, `deferred=0`)** — pendiente poner `mas_rpm_id=-1` en `xm_ufs_mem` y `slv_rpm_id=-1` en `qhs_ufs_mem_cfg` (`qcom,ap-owned;`) para eliminar `-ENXIO` en voting UFS. |
| **Host UFS Qualcomm (`4804000.ufshc`)** | `drivers/ufs/host/ufs-qcom.c` | **FIX OOPS VALIDADO FÍSICAMENTE (`0` Oops)** — bloqueado temporalmente en `ufs_qcom_init()` por `-ENXIO` de U2. |
| **PHY UFS QMP (`4807000.phy`)** | `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` | **VALIDADO FÍSICAMENTE (`rc=0`, `2 745 µs`)**. |


---

## Actualización Misión 7.32.1 (2026-12-06)

| Subsistema / Driver | Archivo | Estado tras Misión 7.32.1 |
|---|---|---|
| **Interconnect SM6225 Stage I2** | `drivers/interconnect/qcom/sm6225.c` | **CORREGIDO Y COMPILADO (`1203d7cf6`)** — `xm_ufs_mem.mas_rpm_id = -1`, `qhs_ufs_mem_cfg.slv_rpm_id = -1` verificado en `.data` de `vmlinux` (`ffffffff ffffffff`); pendiente validación física `E8-U3`. |


---

## Actualización Misión 7.33 (2026-12-06)

| Subsistema / Driver | Archivo | Estado físico tras Misión 7.33 |
|---|---|---|
| **Interconnect SM6225 Stage I2** | `drivers/interconnect/qcom/sm6225.c` | **VALIDADO FÍSICAMENTE (`U2 PASS 100 %`)** — `6/6` proveedores `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, voting UFS exitoso. |
| **Host UFS Qualcomm (`4804000.ufshc`)** | `drivers/ufs/host/ufs-qcom.c` | **PROBE + UNIPRO VALIDADO (`scsi host0: ufshcd`, `probe=0`, `0` Oops, `0` errores UIC)** — pendiente resolver `NOP OUT failed -11` (`ufs_reset` / `vddp-ref-clk` / DMA). |
| **PHY UFS QMP (`4807000.phy`)** | `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` | **VALIDADO FÍSICAMENTE (`rc=0`, `2 587 µs`)**. |


---

## Actualización Misión 7.33.1 (2026-12-06)

| Subsistema / Driver | Archivo | Estado tras Misión 7.33.1 |
|---|---|---|
| **Host UFS + SMMU SID `0x100`** | `arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-e8-u.dts` | **CORREGIDO Y COMPILADO (`b7b02c68a`)** — `iommus = <&apps_smmu 0x100 0>` restaurado en `E8-U4` con SMMU activo (`DISABLE_BYPASS_BY_DEFAULT=y`); pendiente validación física `E8-U4`. |


---

## Actualización Misión 7.34 (2026-12-06)

| Subsistema / Driver | Archivo | Estado físico tras Misión 7.34 |
|---|---|---|
| **Interconnect SM6225 Stage I2** | `drivers/interconnect/qcom/sm6225.c` | **VALIDADO FÍSICAMENTE (`U2 PASS`)** — `6/6` proveedores + voting RPM-SMD UFS. |
| **Host UFS Qualcomm + SMMU SID `0x100`** | `drivers/ufs/host/ufs-qcom.c` + `sm6225-samsung-a235m-e8-u.dts` | **VALIDADO FÍSICAMENTE (`U3–U5 PASS`)** — `iommu group 1`, `NOP OUT`/`NOP IN` OK, `6/6` LUNs `SAMSUNG KM5P9001DM-B424`, `78` particiones GPT en solo lectura. |
| **PHY UFS QMP (`4807000.phy`)** | `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` | **VALIDADO FÍSICAMENTE (`rc=0`, `2 820 µs`)**. |


---

## Actualización Misión 7.35 (2026-12-06)

| Componente | Estado tras Misión 7.35 |
|---|---|
| **Initramfs `E6-UFS-RO` (`ufs_ro.c`)** | **COMPILADO Y AUDITADO (`49/49` host tests PASS, SHA-256 FIPS 180-4 verificado)** — `O_RDONLY`, `BLKROSET`/`BLKROGET`, manifiesto inmutable de 6 regiones GPT `4.19.157`. |
| **Evento UIC `0x42` (`E8-U4` `t=3.80 s`)** | **DECODIFICADO** — evento PA/DL transitorio no fatal en primera transición `Clk gate`/`Hibern8`; a monitorizar en ventana prolongada R3 (10 min). |


---

## Actualización Misión 7.35.1 (2026-12-06)

| Subsistema | Estado físico tras Misión 7.35.1 |
|---|---|
| **OpenUFS Solo Lectura (`E8-U4-RO`)** | **INTEGRIDAD BIT-A-BIT VALIDADA (`216/216` SHA-256 `MATCH` en `12 min`, `0` escrituras, `32.8–42.0 °C`)** — pendiente optimizar evento UIC `0x42` en salida de Hibern8 (`limit-hs-gear = <3>;`). |


---

## Actualización Misión 7.35.2 (2026-12-06)

| Subsistema | Estado tras Misión 7.35.2 |
|---|---|
| **`ufs-qcom` Hibern8 / Clock-Gating (Parche `0041`)** | **CAUSA RAÍZ DEMOSTRADA Y CORREGIDA EN CI (`6.6.163-00041-g660740a487d2`)** — `ufs_qcom_setup_clocks()` ya no invoca `phy_power_off(phy)` en `UIC_LINK_HIBERN8_STATE`; candidato `E8-U5-RO` (`28c450c2...`) empaquetado y validado en host (`OPENUFS-STABLE-GO: NOT VERIFIED` hasta prueba física autorizada). |
| **`phy-qcom-qmp-ufs` (`sm6225_ufsphy_cfg`)** | **AUDITADO SIN CAMBIOS** — tablas TX/RX/PCS QMP v4 sanas (`QPHY_V4_PCS_UFS_RX_MIN_HIBERN8_TIME = 0xff`); el defecto residía en la llamada impropia a `.power_off = qmp_ufs_disable` desde `ufs-qcom.c` durante Hibern8. |


---

## Actualización Misión 7.35.3 (2026-12-06)

| Subsistema | Estado físico tras Misión 7.35.3 |
|---|---|
| **OpenUFS Solo Lectura (`E8-U5-RO`, parche `0041`)** | **ESTABLE Y CONGELADO (`OPENUFS-STABLE-GO = GO`)** — `734.91 s`, `252/252` SHA-256 `MATCH`, `695.44 s` en `HIBERN8` (`runtime_status=suspended`), `0` errores UIC, `0` `host_reset`, `51.6–85.9 ms` despertar (-88.2 % pico), `30.8–35.9 °C`, `0` regresiones. |
| **OpenDisplay (MDSS/DSI/Panel)** | **HANDOFF PREPARADO (`OPENDISPLAY_HANDOFF_REPORT.md`)** — no iniciado; pendiente autorización expresa. |


---

## Actualización Misión 7.36 (2026-12-06)

| Subsistema | Estado tras Misión 7.36 |
|---|---|
| **`dispcc-sm6225` + `MDSS_GDSC` (`0x1004`)** | **INTEGRADO Y COMPILADO BUILT-IN (`=y`, CI `47727170811`)** — `mdss_gdsc` en offset `0x1004` verificado en `running.dts`; validación física pendiente en `E8-D`. |
| **DPU `6.10.0` + DSI0 + PHY 7nm v4.1 + `NT36672C` 90 Hz** | **INTEGRADO Y COMPILADO BUILT-IN (`=y`)** — `QSEED3LITE`, reguladores `vddi/vsp/vsn` + `vreg_l18a`/`vreg_l4a`, trim de `W 0x11`, SMMU `0x420/0x421`, GPU deshabilitada; validación física pendiente en `E8-D`. |
| **Backlight `S2DPS01A01` (`0x66` en `&i2c2`)** | **BUS DEMOSTRADO EN VIVO (`i2c-35 == 4a88000.i2c == &i2c2`) Y COMPILADO BUILT-IN (`=y`)** — validación física en 6.6 pendiente en `E8-D`. |


---

## Actualización Misión 7.37 (2026-12-06)

| Subsistema | Estado físico tras Misión 7.37 (`E8-D-DRM-DIAG7`) |
|---|---|
| **`dispcc-sm6225` + `MDSS_GDSC` (`0x1004`)** | **VALIDADO FÍSICAMENTE Y CONGELADO (`10/10 PASS`)** — encendido limpio de dominio y relojes de vídeo `90.000 Hz` (`pclk0 = 187.488 MHz`). |
| **DPU `6.10.0` + DSI0 + PHY 7nm v4.1 (Parches `0046`, `0047`)** | **VALIDADO FÍSICAMENTE Y CONGELADO (`10/10 PASS`)** — topología 1-LM/1-DSC/1-INTF, compresión horizontal DSI DSC (`timing->width=360`, `hsync_period=840`), `90.000 Hz` exactos (`dt_us=1999982 / 180`), `0` `DSI_ERR_STATE_FIFO`, `0` fallos SMMU (`0x420`/`0x421`). |
| **Panel `NT36672C` (`CSO_4bf240`, Parches `0048`–`0050`)** | **VALIDADO FÍSICAMENTE Y CONGELADO (`10/10 PASS`)** — `prepare_prev_first = true`, secuencia `396` líneas / `395` cmds / `Delay 105ms` / `PPS` / `DCS 0x11` / `DCS 0x29`, First Light (`8` Tux `fbcon`), `drm_pattern`, `drm_penguin` (`335` frames, `14.115 fps`), TSENS `35.5–37.8 °C` (`120 s`). |
| **Backlight `nt36672c-backlight` (`DCS 0x51`) + `S2DPS01A01` (`0x66` en `&i2c2`)** | **VALIDADO FÍSICAMENTE Y CONGELADO (`10/10 PASS`)** — barrido `32→64→127→192→255→127` confirmado visualmente en pantalla física por Denis (`0` errores). |


---

## Actualización Misión 7.38 (2026-12-06)

| Subsistema | Estado físico tras Misión 7.38 (`E8-DU-STABLE`) |
|---|---|
| **Coexistencia OpenDisplay-A23 90 Hz + OpenUFS-A23 RO (`E8-DU-STABLE`)** | **VALIDADA FÍSICAMENTE Y CONGELADA (`C1`–`C11` `100 % PASS`)** — `907.44 s` continuos (`723.50 s` bucle estabilidad), **`342/342` SHA-256 `MATCH`**, `869.21 s` (`94.4 %`) en Hibern8, `90.001 / 89.960 / 89.999 Hz`, `drm_penguin` `14.992 / 15.000 fps`, brillo `DCS 0x51 + S2DPS01A01`, reguladores compartidos `L4A` (`use=2`, `880 mV`) y `L18A` (`use=2`, `1104 mV`), SMMU (`0x100`, `0x420/0x421`, `0xf6`, `0xe3`, `0x120`), TSENS `32.4–35.1 °C`, `0` errores UIC/FIFO/SMMU/`host_reset`. |


---

## Actualización Misión 7.39 (2026-12-10)

| Subsistema | Fuente / Commits | Estado CI y validación física tras Misión 7.39 (`E8-DUT-FT1`) |
|---|---|---|
| **Notificador panel→touch `nt36672c-panel-touch.h` (`panel-novatek-nt36672c-pm6585jb3.c`, Parche `0051`)** | OpenTouch-A23 (`b57fa0e94` / `09e583c77`), auditado y reconciliado en `e4f1fac44` (GPL-2.0) | **COMPILADO CI `48714636088` (`W=1` `0` warnings) — VALIDACIÓN FÍSICA PENDIENTE (`FT1`–`FT12`)**; replay dirigido a único `nb` para evitar re-invocar clientes previos. |
| **Controlador táctil `novatek-nt36672c-spi.c` + binding `novatek,nt36672c-spi.yaml` (Parches `0052`–`0055`)** | OpenTouch-A23 (`b57fa0e94` / `09e583c77`), corregido con 7 fixes T5 en `5ee078ded`–`ce4e22f82` (GPL-2.0) | **COMPILADO CI `48714636088` (`W=1` `0` warnings, `dt_binding_check` `9/9`, `dtbs_check` `7/7`, `nt36672c-core-test` `PASS` contra `nt36672_a23_csot.bin` real) — VALIDACIÓN FÍSICA PENDIENTE (`FT1`–`FT12`)**; descarga exclusiva a SRAM (sin operaciones flash/NVM). |
| **OpenGPU G4 (`2339640b6`, `adreno_smmu` / `gpucc` / Adreno 610)** | Auditoría de solo lectura de `integration/a23-6.6-opengpu-g4` (`48aee3683^..2339640b6`) | **DESHABILITADO DELIBERADAMENTE** — adoptado únicamente `&adreno_smmu { status = "disabled"; };` (`53d699ce4`) como medida defensiva; GPU y `gpucc` inactivos. |


---

## Actualización Misión 7.39.1 (2026-12-11)

| Subsistema | Resultado físico en `E8-DUT-FT1` (`6.6.163-00055-g68b2673f4f0e`) |
|---|---|
| **`spi-geni-qcom` (`4a80000.spi`, QUPv3 SE0) + `gpi-dma` (`4a00000.dma-controller`, `SID 0xf6`)** | **VALIDADO FÍSICAMENTE (`FT3–FT5 PASS`)** — `633` transferencias GPI DMA (GPII0) sin errores SPI ni fallos SMMU, lectura real de trim ID `0c0000726603` y transferencia SRAM de `128 KiB` (`18` particiones). |
| **Notificador panel→touch `nt36672c-panel-touch.h` (`0051`)** | **VALIDADO FÍSICAMENTE PARCIAL (`FT11` 1 ciclo `PASS`)** — `panel_cycle 1` disparó `NT36672C_PANEL_POWERING_OFF` y `NT36672C_PANEL_POWERED` ordenadamente sin deadlocks ni fallos SMMU. |
| **`novatek-nt36672c-spi.c` (`0053`)** | **VALIDACIÓN PARCIAL (`FT4`/`FT5`/`FT7 PASS`, `FT6 FAIL` — NO FUNCIONAL TODAVÍA)** — Trim ID `0c0000726603` + descarga SRAM + `nvt_check_reset_state()==0` (`6/6`) confirmados en silicio; bloqueado en `FT6` por lectura post-boot de registros solo-bootloader `0x3F1xx` (`0xFF`). Pendiente parche `0056` (`E8-DUT-FT2`) para habilitar `FT8–FT12`. |


---

## Actualización Misión 7.39.2 (2026-12-11)

| Subsistema | Cambio / Evidencia (`0056`, CI `48726546593`) | Estado físico |
|---|---|---|
| **`novatek-nt36672c-spi.c` + `novatek-nt36672c-core.h` (Parche `0056`, `d73a31cd4`)** | Máquina de estados `nvt_run_hw_crc_boot()` alineada con Samsung `nt36xxx_fw_update.c:954-972` (HW-CRC bootloader + validación obligatoria `FWINFO` `0x22D78` + `nvt_dump_bld_hw_crc()` en fallo + ESD `0x77×6` + `nvt_spi_ids`), `0` warnings `W=1`, 4 suites de regresión host `PASS` | **COMPILADO CI `48726546593` — VALIDACIÓN FÍSICA `E8-DUT-FT2` PENDIENTE** (NO declarado funcional hasta capturar eventos reales y confirmar multitáctil + 0 contactos fantasma). |


---

## Actualización Misión 7.39.3 (2026-12-11)

| Subsistema | Evidencia física en `E8-DUT-FT2` (`6.6.163-00056-gbeac3603fd40`) |
|---|---|
| **`novatek-nt36672c-spi.c` (Parche `0056`)** | **FIRMWARE EN SRAM CONFIRMADO EN VIVO — PENDIENTE AJUSTE 1 LÍNEA (`0057`) PARA HABILITAR IRQ 89:** `FWINFO` leído desde `0x22D78` = `ver=0xa0 ~ver=0x5f x=1080 y=2520` (100 % idéntico a Stock `4.19.157`); solo requiere retirar la comparación `0xa0 != 0x12` para igualar Samsung `nt36xxx.c:983`. Aún **NO declarado funcional** hasta capturar eventos reales en `E8-DUT-FT3`. |


---

## Actualización Misión 7.39.4 (2026-12-11)

| Subsistema | Cambio / Evidencia (`0057`, CI `48859499550`) | Estado físico |
|---|---|---|
| **`novatek-nt36672c-spi.c` + `novatek-nt36672c-core.h` (Parche `0057`, `8a4c500ed`)** | Alineado 100 % con Samsung `nt36xxx.c`: `FWINFO` valida `ver != 0 && (ver + ~ver) == 0xff` (acepta `0xA0/0x5F` `1080×2520`), `nvt_decode_frame_limits()` filtra con `fw_abs_x_max/fw_abs_y_max` sin escalado ni clamp arbitrario, HW-CRC + diagnóstico fallo preservados, `0` warnings `W=1`, regresiones `PASS` | **COMPILADO CI `48859499550` — VALIDACIÓN FÍSICA `E8-DUT-FT3` PENDIENTE** (NO declarado funcional hasta capturar eventos reales y confirmar multitáctil + 0 contactos fantasma). |
