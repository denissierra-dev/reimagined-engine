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


---

## Actualización Misión 7.39.13 (2026-12-12)

| Subsistema | Hallazgo de Auditoría `7.39.13` (FT7-B `0001`–`0060` vs Samsung `4.19.157`) | Estado físico |
|---|---|---|
| **`panel-novatek-nt36672c-pm6585jb3.c` + `novatek-nt36672c-spi.c`** | `NT36672C_PANEL_POWERED` se emite en `.prepare()` (LP11, antes de DSI HS Video/VSYNC), dejando `0x22D60` en `0xA0` hasta `t=471 s`. Propuesto parche `0061` (FT8-A) moviendo la notificación a `.enable()`/`.disable()`. | **NO FUNCIONAL** (0 eventos en FT3–FT7-B; propuesta FT8-A pendiente de autorización). |
| **`drivers/spi/spi-geni-qcom.c` (GPI DMA `SPI_DUPLEX`)** | `setup_gsi_xfer()` deja `peripheral.rx_len = 0` en `SPI_DUPLEX` (Samsung `4.19` sí lo programa); correlacionado con repetición `6 × 18 B` en `nvt_probe packet` (FT5). Reservado como experimento aislado FT8-B (`0062`). | **GPI DMA activo (`0` errores en lecturas cortas/escrituras SRAM)**; verificación RX `110 B` pendiente en FT8. |
| **`drivers/pinctrl/qcom/pinctrl-sm6115.c` (`GPIO34`)** | `tlmm_ctl=0xc0` e `intr_cfg=0x7b` coinciden bit-a-bit con `pinctrl-khaje.c` (`EDGE_FALLING`, `RAW_STATUS_EN=1`, `TARGET_PROC=KPSS`). | **Configuración TLMM verificada**; `0` flancos recibidos (`intr_status=0`). |


---

## Actualización Misión 7.39.14 (2026-12-12)

| Subsistema | Cambio / Evidencia (`0061`, CI `49053747803`) | Estado físico |
|---|---|---|
| **`panel-novatek-nt36672c-pm6585jb3.c` (Parche `0061`, `367548010`)** | Implementa `.enable()`/`.disable()` desplazando `NT36672C_PANEL_POWERED` tras `dpu_encoder_virt_atomic_enable()` (DSI HS Video 90 Hz activo) y `POWERING_OFF` antes de detener video/rails, con logs `boottime_ns`, `0` warnings `W=1`, DTB idéntico a FT7-B. | **COMPILADO CI `49053747803` — `E8-DUT-FT8-A` LISTO OFFLINE (`fab87663...`)** (NO flasheado ni declarado funcional hasta validación física). |


---

## Actualización Misión 7.39.15 (2026-12-12)

| Subsistema | Evidencia física `E8-DUT-FT8-A` (Parche `0061`, `6.6.163-00061-g54837e7ba0c8`) | Estado físico |
|---|---|---|
| **`panel-novatek-nt36672c-pm6585jb3.c` (Parche `0061`)** | Cronología `.prepare()` → `dpu_encoder_virt_atomic_enable()` → `.enable()` → descarga Novatek verificada en `dmesg` (`+126 µs`). Sin regresiones en `90 Hz`, OpenUFS RO ni térmica (`33.6–35.9 °C`). | **OpenDisplay `90 Hz` PASS / OpenTouch NO FUNCIONAL** (`RESET_STATE=0xA0`, `0` IRQs en `touch_test 60` y captura `GPIO34` bajo contacto confirmado; H1 debilitada como causa suficiente). |
| **Restauración Stock `4.19.157-perf`** | Verificación criptográfica en vivo por KernelSU (`SELinux Enforcing`): `BOOT`, `DTBO` y `6/6` GPT `EXACT MATCH`; `NVT-ts` activo (`11` IRQs). | **VERIFICADO (`PASS`)**. |


---

## Actualización Misión 7.39.16 (2026-12-12)

| Subsistema | Cambio / Evidencia (`0062`, CI `49060768131`) | Estado físico |
|---|---|---|
| **`drivers/spi/spi-geni-qcom.c` (Parche `0062`, `e697b68e3`)** | Pobla `peripheral.rx_len` para `SPI_DUPLEX` (`TRE_RX_LEN` real en `GO TRE`) y sincroniza la finalización con `tx_desc` + `rx_desc` (`gsi_pending`/`gsi_status`) sin tocar `gpi.c`, preservando Parche `0061`. `0` warnings `W=1`, DTB idéntico a FT7-B/FT8-A. | **COMPILADO CI `49060768131` — `E8-DUT-FT9` LISTO OFFLINE (`e767f7c2...`)** (NO flasheado; a la espera de autorización independiente). |


---

## Actualización Misión 7.39.17 (2026-12-12)

| Subsistema | Evidencia física `E8-DUT-FT9` (Parche `0062`, `6.6.163-00062-gbfc6257067d7`) | Estado físico |
|---|---|---|
| **`drivers/spi/spi-geni-qcom.c` (Parche `0062`)** | `0` errores, `0` timeouts, `0` residuos DMA en `TX`+`RX` (`SPI_DUPLEX` con `TRE_RX_LEN` real). `nvt_probe packet` (`108 B`) reprodujo `6 × 18 B`, descartando `rx_len=0` como origen del patrón. | **Transporte GPI DMA sin regresiones / OpenTouch NO FUNCIONAL** (`RESET_STATE=0xA0`, `0` IRQs `GPIO34`; propuesta FT10 `0063` post-`VBLANK` sin implementar). |
| **Restauración Stock `4.19.157-perf`** | Verificación criptográfica KernelSU (`SELinux Enforcing`): `BOOT`, `DTBO`, `6/6` GPT `EXACT MATCH`, `NVT-ts` `889` IRQs. | **VERIFICADO (`PASS`)**. |


---

## Actualización Misión 7.39.18 (2026-12-12)

| Subsistema | Cambio / Evidencia (`0063`, CI `49065470703`) | Estado físico |
|---|---|---|
| **`dpu_encoder_phys_vid.c` + `dpu_crtc.c` + `panel-novatek-nt36672c-pm6585jb3.c` + `novatek-nt36672c-spi.c` (Parche `0063`, `4a18abdda`)** | Sincronización TDDI diferida y cancelable tras `enable_timing(1)` + primera IRQ física `VBLANK` (`nt36672c-tddi`, timeout `2000 ms`, `boottime_ns` completo hasta primer evento Input), preservando `0062` y DTB idéntico a FT9. `0` warnings `W=1`. | **COMPILADO CI `49065470703` — `E8-DUT-FT10` LISTO OFFLINE (`c09489e4...`)** (NO flasheado; a la espera de autorización independiente). |


---

## Actualización Misión 7.39.19 (2026-12-12)

| Subsistema | Evidencia física `E8-DUT-FT10` (Parche `0063`, `6.6.163-00063-g3a3757117d6a`) | Estado físico |
|---|---|---|
| **OpenDisplay + Parche `0063` (`VBLANK` real TDDI)** | `enable_timing(1)` + `vblank_seq=2` + `fb0` verificados `+446 ms` antes de descarga SRAM (`0` timeouts, `89.875 Hz`, `0` errores DMA/SMMU/DSI). | **OpenDisplay `90 Hz` PASS / OpenTouch NO FUNCIONAL** (`RESET_STATE=0xA0`, `0` IRQs `GPIO34`, `6 × 18 B` persistente; transición a investigación `OpenTouch-SamsungREF`). |
| **Restauración Stock `4.19.157-perf`** | Verificación criptográfica KernelSU (`SELinux Enforcing`): `BOOT`, `DTBO`, `6/6` GPT `EXACT MATCH`, `MPON`, `pstore` vacío. | **VERIFICADO (`PASS`)**. |


---

## Actualización Misión 7.39.20 (2026-12-12)

| Subsistema | Diseño / Auditoría (`first-boot/mission-7.39.20/`) | Estado |
|---|---|---|
| **`OpenTouch-SamsungREF` (`CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG`, temporal)** | Matriz de dependencias REF0 (`15 195` líneas), parche ring-buffer `4.19` (`24be0a28...`, dry-run `PASS`), diseño de port `6.6.163` mutuamente excluyente con OpenTouch-A23 y comparador `tools/samsungref_diff.py` (`PASS`). | **DISEÑO COMPLETADO OFFLINE** (NO compilado ni flasheado; OpenTouch-A23 se mantiene como controlador definitivo experimental). |


---

## Actualización Misión 7.39.21 (2026-12-12)

| Subsistema | Cambio / Evidencia (`E8-DUT-SamsungREF66`, CI `49070899122`) | Estado físico |
|---|---|---|
| **`drivers/input/touchscreen/novatek-samsungref/` (Serie diagnóstica `9001`, temporal)** | Port fiel de `nt36523_spi` (`SPI`, `SRAM`, `HW-CRC`, `BOOT_RDY`, `RESET_STATE_REK`, `mode_restore`/`freqhops`, `10-slot MT`, ring-buffer JSONL `nvt_ref_trace`) con exclusión mutua estricta (`NT36672C_SPI=n`), DTB idéntico a FT10. | **COMPILADO CI `49070899122` — `E8-DUT-SamsungREF66` LISTO OFFLINE (`36e6c070...`)** (NO flasheado; a la espera de autorización independiente). |

## Actualización Misión 7.39.22 — `OpenTouch-SamsungREF` (2026-12-13)
- `NVT-ts-samsungref` validado en hardware hasta `Trim ID 0c0000726603` con exclusión mutua respecto a `OpenTouch-A23`; pendiente corrección puntual de `nvt_parse_bin_header()` (`-22`) y ruta de exportación compatible con allowlist E6 (`SamsungREF66-v2`).

## Actualización Misión 7.39.23 — `E8-DUT-SamsungREF66-v2` (2026-12-13)
- Parche diagnóstico `9002`: parser BIN (`18/18` particiones `EXACT_3WAY_MATCH`) y exportación `khaje-nvt-trace-v1` vía `/sys/kernel/debug/spi0.0/probe` (`seq_operations`). Compilado CI `49075496185` (`8m11s`, `87.22 %` `ccache` hits), validado offline `OFFLINE-GO = GO`.

## Actualización Misión 7.39.24 — First Touch Físico en `6.6.163` y Causa Raíz `OpenTouch-A23` (2026-12-13)
- **`NVT-ts-samsungref` (diagnóstico temporal):** **PASS FÍSICO COMPLETO** en Linux `6.6.163` (`RESET_STATE 0xA0 → 0xA3`, `6,541` IRQs `GPIO34` a 90 Hz, `6,540/6,541` tramas válidas, `max_simultaneous=7`, `0` fantasmas en `60 s`, `0` errores SPI/SMMU/DSI/UFS).
- **`OpenTouch-A23` (`novatek-nt36672c-spi.c`, definitivo):** Causa raíz aislada (`SWRST_N8_ADDR 0x03f0fe = 0x00` ausente tras `BOOT_RDY = 1`); **no se declara funcional aún** hasta aplicar Parche `0064`, retirar el diagnóstico temporal y completar validación física `FT1–FT12` bajo autorización expresa.

## Actualización Misión 7.39.25 — `OpenTouch-A23` Nativo `E8-DUT-FT11` Listo Offline (2026-12-13)
- **`OpenTouch-A23` (`novatek-nt36672c-spi.c`, Parche `0064` aislado):** `CONFIG_TOUCHSCREEN_NOVATEK_NT36672C_SPI=y` (`SAMSUNGREF_DIAG` retirado y congelado en tag `e8-dut-samsungref66-v2`), compilado CI `49137515060` (`W=1` `0` warnings, `NT36672C core tests: PASS`), empaquetado local `OFFLINE-GO = GO` (`BOOT 3fe1267b...`). **Pendiente de autorización expresa para validación física `FT11` (aún no declarado funcional físicamente).**

## Actualización Post-FT11 y Provisional `E8-DUT-SamsungREF66-v3` (2026-12-13)
- **`OpenTouch-A23` (`novatek-nt36672c-spi.c`, `0051–0064`):** `E8-DUT-FT11` (`0064` aislado) resultó `FAIL_NO_CONTACTS` (`irq=0`, `0xA0`, `828 ms`); preservado íntegramente con sus hipótesis forenses para retomarlo posteriormente (en pausa temporal).
- **`NVT-ts-samsungref` (`E8-DUT-SamsungREF66-v3`, Parche `9003`, provisional):** compilado CI `49140946782`, empaquetado local `OFFLINE-GO = GO` (`BOOT ea57fd58...`, initramfs con `panel_cycle [1..5]`) revisando exclusivamente liberación de 10 slots y recuperación tras ciclos OFF→ON del panel; pendiente autorización para validación física y congelación previa a **OpenGPU-A23**.


## Actualización Cierre Misión 7.39.26 — Congelación Provisional `SamsungREF66-v3` y Estado OpenGPU-A23 (2026-12-13)
- **`NVT-ts-samsungref` (`E8-DUT-SamsungREF66-v3`, Parche `9003`):** **VALIDADO FÍSICAMENTE Y CONGELADO COMO CONTROLADOR TÁCTIL PROVISIONAL** (`e8-dut-samsungref66-v3-provisional-freeze`): 10 dedos (`0x3ff`), liberación limpia de slots en `evdev` (`active=0 btn=0`), `0` fantasmas (`60 s`), `3/3` ciclos reales `OFF→ON` (`0xA3`, `resume_failures=0`), `8,520` IRQs, `0` errores SPI/SMMU en `627.82 s`.
- **`OpenTouch-A23` (`novatek-nt36672c-spi.c`, `0051–0064`, `e8-dut-ft11`):** preservado en pausa temporal para desarrollo nativo futuro.
- **`OpenGPU-A23` (`drm/msm` Adreno 610 / `adreno_smmu` / `gpucc-sm6225`):** **DESHABILITADO** en el baseline congelado; auditoría de handoff completada (`OPENGPU_A23_INTEGRATION_HANDOFF_REPORT.md`, serie G4 `48aee3683..2339640b6`, `CONFIG_SM_GPUCC_6225=m` pendiente de promoción a `=y`, `5/5` hashes de firmware verificados en solo lectura en Stock `4.19.157-perf`).


## Actualización Misión 7.40 — OpenGPU-A23 Reconciliado (`GPU-CTRL` Offline GO / `GPU-PROBE` `BLOCKED`, 2026-12-13)
- **`OpenGPU-A23` (`drm/msm` Adreno 610 v2 + `gpucc-sm6225`, Parches `9101–9107`, etiqueta `e8-dut-gpu-ctrl-v2`):** código de catálogo Khaje (`0x06010001`), guarda IOMMU obligatorio (`ADRENO_QUIRK_IOMMU_REQUIRED`), `&gmu_wrapper` acotado (`0x26000`), `CONFIG_SM_GPUCC_6225=y` y `CONFIG_DYNAMIC_DEBUG=y` compilados en CI `49154689708` (`W=1` `0` warnings, `binding_gpu=0`, `e8-dut-gpu-ctrl.dtb rc:0`). Todos los nodos GPU (`gpu`, `adreno_smmu`, `gmu_wrapper`, `gpucc`) permanecen **`status = "disabled"`** en `E8-DUT-GPU-CTRL`; **`GPU-PROBE` permanece `BLOCKED`** por ownership/reset del SMMU gráfico (`0x59a0000`).
- **`E8-DUT-GPU-CTRL-v2` (congelado `e8-dut-gpu-ctrl-v2-stable`):** **PASS FÍSICO** (`0` regresiones en Display 90 Hz / UFS RO / Dual-ACM / `SamsungREF66-v3`, los 4 nodos GPU confirmados `disabled`). Auditoría live Stock `4.19` demostró `CB0` (`hwirq 199`) = `gfx3d_user` HLOS-owned y `0` dependencias KGSL en Samsung `arm-smmu.c`; listo diseño `Patch 9108` (`skip_init` selectivo + handoff) para desbloquear `GPU-SMMU-PROBE` / `GPU-PROBE-320MHZ` previa autorización.


## Actualización Misión 7.40.1 — `Patch 9108` SMMU Gráfico SM6225 y Candidatos Escalonados Offline (`2026-12-13`)
- **`arm-smmu-qcom.c` (`qcom_adreno_smmu_sm6225_impl`, `Patch 9108`, `7d0508a11`):** activado exclusivamente para `qcom,adreno-smmu` sobre `qcom,sm6225` (`apps_smmu@c600000` intacto en `qcom_smmu_500_impl`). Implementa `ARM_SMMU_FEAT_SKIP_INIT` (handoff solo lectura de SMR/S2CR/CB, preservación en `probe` y `runtime_resume`, omisión de ventana `CLIENTPD` RMR, `sACR.CACHE_LOCK` sin bits bypass TLB, `ACTLR.CPRE` solo en CB propio, asignación estricta a `CB0` para GPU `SID 0` y `write_s2cr` que mapea `BYPASS -> FAULT` en hardware). Compilado en CI `49206145000` con `0` warnings `W=1`.
- **Candidatos escalonados (`Patch 9109`, `8fcd722ac`):** `E8-DUT-GPU-SMMU-PROBE` (`&gpucc` + `&adreno_smmu`, `OFFLINE-GO = GO`) y `E8-DUT-GPU-PROBE-320MHZ` (`&gmu_wrapper` + `&gpu` limitado a `320 MHz / low_svs`, `5/5` firmwares locales privados, **GATED** tras Escalón 1). Estado físico GPU: aún **no activada** (esperando autorización Escalón 1).
- **Validación física Escalón 1 (`2026-12-13`, `PASS`):** `gpucc-sm6225` (`5990000.clock-controller`) y `arm-smmu-qcom` (`qcom_adreno_smmu_sm6225_impl` en `59a0000.iommu`, `Patch 9108`) pasan a **VALIDADO FÍSICAMENTE EN SILICIO REAL** (`NUMSMRG=4`, `NUMCB=5`, `ID7=0x24` MMU-500 r2p4, `sCR0=0x00200406`, `sACR=0x1c`, `sGFSR=0`, `runtime_suspend` limpio, `0` fallos en `126.02 s`, `apps_smmu@c600000` inalterado). `Adreno 610` (`&gpu` + `&gmu_wrapper`) sigue aún sin activar físicamente, con veredicto **`GO`** para Escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`) previa autorización.
- **Validación física Escalón 2 (`2026-12-13`, `GPU-PROBE-PASS`):** `drm/msm` Adreno 610 v2 (`0x06010001`, `5900000.gpu`) + `gmu_wrapper` (`596a000.gmu`, `0x26000`) + `adreno_smmu` (`Patch 9108`, `CB0` exclusivo sin bypass) pasan a **`GPU-PROBE-PASS` EN SILICIO REAL** a `320 MHz` (`SQE`, `ZAP`, `msm_gpu_hw_init`, `gpu-irq`, `renderD128`, `runtime_suspend` limpio, `0` fallos SMMU/NOC/XPU/hang). **`FIRST-RENDER-PASS` permanece `PENDIENTE`** hasta ejecutar una prueba gráfica determinista con fences y verificación de salida sobre `/dev/dri/renderD128`.


### Actualización Misión 7.40.2 (`2026-12-13`)
- **Adreno 610 (`drm/msm` + `gpucc-sm6225` + `adreno_smmu` CB0):** estado físico vigente continúa siendo **`GPU-PROBE-PASS`** (`320 MHz`); cliente diagnóstico userspace freestanding DRM/MSM (`gpu_info`, `gpu_probe_submit`, `gpu_render_visual`) implementado y validado offline (`96/96` pruebas host + candidato privado `BOOT f1b83dca...`), pero **`FIRST-RENDER-PASS` permanece `PENDIENTE`** hasta su ejecución física autorizada y verificación de salida en hardware.
- **Validación física Misión 7.40.2 (`2026-12-13`):** **Adreno 610 (`drm/msm` + `gpucc-sm6225` + `adreno_smmu` CB0)** asciende a **`FIRST-RENDER-PASS` (CP/SQE PM4 Type-7 + DMA SMMU CB0 + DRM PRIME zero-copy `1080×2408` @ `89.919 Hz`, OPP `320 MHz`)** con `gpu_probe_submit` `3/3 PASS`, `gpu_render_visual` `mismatches=0/2600640` (SHA-256 `f183cedb...` bit-exacto + confirmación visual humana), `gpu-irq=11`, `0` fallos SMMU/NOC/XPU/hang y coexistencia limpia con OpenDisplay/Touch/OpenUFS RO. Pipeline 3D con shaders / Mesa Freedreno / OPPs `> 320 MHz` siguen **PENDIENTES**.
- **Validación física Misión 7.40.3 (`2026-12-14`):** **Adreno 610 (`drm/msm` + `Mesa 24.3.4 Freedreno` + `Turnip`)** asciende a **`FIRST-3D-PASS` EN SILICIO REAL (`320 MHz`)**: **OpenGL ES 3.2** (`FD610`, `44.45 FPS` a `1080×2408` con shaders/texturas/depth buffer), **video H.264 por shader GPU** (`30.00 FPS` exactos) y **Vulkan 1.0.296 (Turnip)** (`1024/1024` verificado), con `1 600` `gpu-irq`, `0` fallos SMMU y coexistencia completa con OpenDisplay 90 Hz / `SamsungREF66-v3` / OpenUFS RO. Pendiente: **GPU DVFS (`465–1114.8 MHz`, Misión 7.40.4)** y estabilidad sostenida (Misión 7.40.5).


---

## Actualización Matriz de Controladores — Cierre OpenGPU-A23 (2026-12-14)

| Subsistema | Controlador Linux 6.6.163 | Estado físico | Notas |
|---|---|---|---|
| **GPU Adreno 610 (`5900000.gpu`)** | `DRM/MSM` + `Mesa 24.3.4 Freedreno` (`FD610`, ES 3.2) + `Turnip` (`Vulkan 1.0.296`) | **`PASS & FROZEN` (`e8-dut-gpu-dvfs-stable`)** | 6/6 OPPs Samsung (`320..1114.8 MHz`, `39.86 → 84.89 FPS`), `310` transiciones DVFS, `30` suspends, `0` fallos SMMU, `0` advertencias PLL |
| **GPU Clock Controller (`gpucc-sm6225`)** | `drivers/clk/qcom/gpucc-sm6225.c` + Parche `9110` (`clk-alpha-pll.c`) | **`PASS & FROZEN`** | `clk_zonda_pll_set_rate()` sin advertencias tras `310` transiciones |
| **Adreno SMMU (`59a0000.iommu`)** | `arm-smmu-qcom.c` + Parche `9108` (`skip_init` handoff) | **`PASS & FROZEN`** | CB0 exclusivo para GPU, `0/8` fallos SMMU tras `4259` `gpu-irq` |
| **Pila gráfica Android 17 (planificada)** | `DRM/MSM` → `minigbm_msm` → `drm_hwcomposer (HWC3)` → `Mesa Android` | **Auditado (pendiente userspace + `DMABUF_HEAPS`)** | Blobs propietarios KGSL descartados explícitamente |


---

## Actualización Matriz de Controladores — Fase A17-1 (Android 16/17 Kernel Prep, 2026-12-14)

| Subsistema / Componente | Configuración / Código en Linux `6.6.163` (`Parche 9201`) | Estado CI (`49357078116`) | Estado físico / Notas |
|---|---|---|---|
| **SELinux + LSM + Hardening** | `SECURITY_SELINUX=y`, `SECURITY_NETWORK=y`, `DEFAULT_SECURITY_SELINUX=y`, `CONFIG_LSM="...,selinux,bpf"`, `AUDIT=y`, `SECCOMP_FILTER=y`, `HARDENED_USERCOPY=y`, `KFENCE=y`, `BPF_JIT_ALWAYS_ON=y` | **COMPILADO BUILT-IN (`selinux_init` en `vmlinux`)** | Pendiente validación física + política SELinux Android 16/17 |
| **F2FS + EROFS + EXT4 Security + ZRAM** | `F2FS_FS=y` (+ security/ACL/LZ4/ZSTD), `EROFS_FS=y` (+ security/ACL/ZIP/LZMA/pcpu), `EXT4_FS_SECURITY=y`, `OVERLAY_FS=y`, `FUSE_FS=y`, `ZRAM=y` | **COMPILADO BUILT-IN (`init_f2fs_fs`, `erofs_module_init` en `vmlinux`)** | Built-in obligatorio para `first_stage_init` en dispositivo A-only |
| **Device Mapper + `fscrypt` + `fs-verity`** | `BLK_DEV_DM=y`, `DM_VERITY=y`, `DM_VERITY_FEC=y`, `DM_CRYPT=y`, `DM_SNAPSHOT=y`, `FS_ENCRYPTION=y`, `FS_ENCRYPTION_INLINE_CRYPT=y`, `FS_VERITY=y`, `BLK_INLINE_ENCRYPTION=y` + `FALLBACK=y` | **COMPILADO BUILT-IN (`dm_init` en `vmlinux`)** | `DM_DEFAULT_KEY` requiere backport ACK (P0 para `/data` cifrado); `QCOM_ICE`/`SCSI_UFS_CRYPTO` mantenidos desactivados hasta Fase A17-3 |
| **DMA-BUF Heaps + Sync + Gráficos abiertos** | `DMABUF_HEAPS=y`, `DMABUF_HEAPS_SYSTEM=y`, `DMABUF_HEAPS_CMA=y`, `DMABUF_SYSFS_STATS=y`, `UDMABUF=y`, `SYNC_FILE=y`, `SW_SYNC=y`, `DRM_VGEM=y` + `DRM_MSM=y` | **COMPILADO BUILT-IN (`system_heap_create` en `vmlinux`)** | Contratos kernel listos para `minigbm` (`msm.c`), `drm_hwcomposer` (`hwc3`) y `Mesa Freedreno/Turnip` Android; `TRACE_GPU_MEM` diferido a A17-2 |
| **Binder + Cgroups + Namespaces + PSI + Energía** | `ANDROID_BINDER_IPC=y`, `ANDROID_BINDERFS=y` (`BINDER_FREEZE` UAPI), `PSI=y`, `PM_WAKELOCKS=y`, `PM_AUTOSLEEP=n`, `UCLAMP_TASK=y`, `CGROUP_MISC=y`, `NAMESPACES=y` (`UTS/IPC/USER/PID/NET_NS=y`), `USERFAULTFD=y` | **COMPILADO BUILT-IN (`psi_init`, `pm_wake_lock` en `vmlinux`)** | Cumple `v/android-6.6` + `c/android-6.12`; `CPU_FREQ_TIMES`/`UID_SYS_STATS` identificados como backports ACK P1 |

- **Actualización física DUT Regression A17-1 (`2026-12-14`):** **`DUT-NO-GO`** — `CONFIG_DRM_VGEM=y` capturó `minor 0` (`/dev/dri/card0`, `/dev/dri/renderD128`), desplazando `DRM/MSM` a `minor 1`; `DMABUF_HEAPS` (`system`/`cma`), `Device Mapper`, `ZRAM`, `Binder`, `OpenUFS RO 6/6`, `OpenUSB`, `OpenPower/TSENS` y `adreno`/`gpucc` sin regresiones. Pendiente desactivar `CONFIG_DRM_VGEM` y repetir DUT Regression antes de A17-2.
- **Actualización física `A17-1-FIX1-NOVGEM` (`Parche 9202`, `6.6.163-00080-g13037a7b9914`, 2026-12-14):** **`DUT-GO`** — `# CONFIG_DRM_VGEM is not set` restauró `DRM/MSM` en **`minor 0`** (`card0`/`renderD128`); `8/8` subsistemas validados físicamente sin regresiones (OpenDisplay `89.928 Hz` + brillo, OpenTouch `10` dedos / `1 995` IRQs, OpenGPU Freedreno ES 3.2 + Video `30 FPS` + Turnip `1024/1024` + DVFS `6/6` OPPs / `112` transiciones, OpenUFS RO `6/6`, OpenPower/TSENS, `0` fallos SMMU, Stock `8/8 MATCH`).
- **Actualización offline `A17-2` (`Parches 9203–9207`, `6.6.163-00085-gb4005532f5a0`, CI `49386472931`, 2026-12-14):** **`OFFLINE-GO`** — integrados y verificados en `vmlinux` los 4 backports ACK `android15-6.6` (`DM_DEFAULT_KEY` + `bi_skip_dm_default_key`, `CPU_FREQ_TIMES`, `UID_SYS_STATS` + `syscfs`, `TRACE_GPU_MEM`), `270/278` contra `compatibility_matrix.202404.xml` (GCC), variante independiente Clang/LLVM preparada (`275/278`), `DTB EXACT_BIT_FOR_BIT`, `# CONFIG_DRM_VGEM is not set`, `# CONFIG_QCOM_ICE is not set`, `# CONFIG_SCSI_UFS_CRYPTO is not set`. Handoff gráfico abierto entregado a `OpenAndroid-A23`.


---

## Actualización Misión A17-2 — Backports ACK Android 16/17 (Validación Física 2026-12-14)

| Componente / Backport ACK | Archivo(s) | Parche | Estado Compilación (CI `49386472931`) | Validación Física (`SM-A235M`) | Prerrequisitos / Notas |
|---|---|---|---|---|---|
| **`DM_DEFAULT_KEY` + `bi_skip_dm_default_key`** | `drivers/md/dm-default-key.c`, `block/bio.c`, `include/linux/blk_types.h` | `9203` (`ce8a4775b`) | **OK (built-in)** | **PASS (RAM-only)** — `65 536 B` `0/65536` errores, `0/16` texto claro, rechazo `wrappedkey_v0` (`-95`) y clave inválida (`-22`) | Usa `blk-crypto-fallback` (`v2`, sin ICE). |
| **`UID_SYS_STATS` + `syscfs`** | `drivers/misc/uid_sys_stats.c`, `fs/sync.c`, `kernel/exit.c` | `9205` (`9b4ee5b0e`) | **OK (built-in)** | **PASS** — `uid_cputime`, `uid_io` (`syscfs` `2→3`), `uid_procstat/set` verificados | Listo para `storaged`/`BatteryStats` en Android 16/17. |
| **`CPU_FREQ_TIMES`** | `drivers/cpufreq/cpufreq_times.c`, `fs/proc/base.c`, `kernel/sched/cputime.c` | `9204` (`bf59757b3`) | **OK (built-in)** | **INCOMPLETE** — `/proc/self/time_in_state` existe pero devuelve `0 B` | Requiere habilitar `qcom-cpufreq-hw` en DT/kernel para poblar `cpufreq_policy` en `cpu0..7`. |
| **`TRACE_GPU_MEM`** | `drivers/gpu/trace/Kconfig`, `drivers/gpu/trace/trace_gpu_mem.c` | `9206` (`0719a8b5d`) | **OK (built-in)** | **INCOMPLETE** — `tracefs` ausente (`-ENOENT`) | Requiere `CONFIG_FTRACE=y` + instrumentar `trace_gpu_mem_total()` en `drivers/gpu/drm/msm/`. |


---

## Actualización Final A17-3 — `4/4` Backports ACK Validados en Silicio (`a17-3-backports-dut-go`, 2026-12-15)

| Componente | Archivo / DTB | Estado Compilación | Validación Física (`SM-A235M`) | Notas |
|---|---|---|---|---|
| **`TRACE_GPU_MEM` + `msm_gem` accounting** | `drivers/gpu/drm/msm/msm_gem.c` (`9208`, `9210–9213`), `FTRACE=y` | **OK (`gcc-49467366397` + `clang-49467385056`)** | **PASS (`6b5b97c2...` y `42802314...`)** — `gpu_probe_submit` `12` eventos, `gpu_mem_account_probe` PRIME deduplicado, Freedreno `144` eventos, Turnip `20` eventos `0→176128→0`, `0` fallos SMMU | `G_MSM_BO_WC` requerido en `DRM_IOCTL_MSM_GEM_NEW`. |
| **`CPU_FREQ_TIMES` + `qcom-cpufreq-hw` (`=y`)** | `drivers/cpufreq/cpufreq_times.c` (`9204`), `sm6225-samsung-a235m-a17-cpufreq-symbols.dtb` (`9209` + `-@`) | **OK (`gcc-49467366397` + DTB `628d395e...`)** | **PASS (`42802314...`)** — `policy0` (`0–3`) `7/7` + `policy4` (`4–7`) `7/7` (`14/14` exacto a Stock), `schedutil`, `/proc/self/time_in_state` activo bajo carga | Variante modular `=m` (`49605216098`) descartada (no enumera Dual-ACM). |
