# Pendientes y Bloqueos — Khaje Core (SM6225 / SM-A235M)

## 1. Validación offline pendiente / bloqueos del entorno local

| Ítem | Estado / Bloqueo exacto | Mitigación o acción futura |
|---|---|---|
| `dt-schema` (`CHECK_DTBS=y`) | **Ejecutado en GitHub Actions** (`dtschema==2023.11`, run `47280286294`), no ejecutable localmente por falta de `python3-devel`. Detectó y permitió corregir el binding de `mpm@45f01b8` y `domain-cci-pc` (`f2b0b8d31`). | Añadir esquemas YAML formales de bindings para los compatibles nuevos de SM6225 (`samsung,a235m`, `qcom,sm6225-{gcc,dispcc,gpucc,qmp-ufs-phy,usb-hs-phy,ufshc}`, `qcom,rpmcc-sm6225`) cuando se prepare el envío a upstream. |
| Módulos completos del kernel | **Compilados en GitHub Actions** (`Image` + `modules` + `qcom/sm6225-samsung-a235m.dtb`, run `47280286294`). | Empaquetar `modules_install` en el futuro initramfs/rootfs de prueba física autorizada. |

## 2. Validación física pendiente (NO ejecutar sin autorización explícita)

| Área | Qué debe verificarse en el primer arranque autorizado |
|---|---|
| Arranque mínimo (Nivel 1) | Empaquetado de `Image` sin comprimir + `sm6225-samsung-a235m.dtb` para ABL Samsung, verificación de consola (`earlycon=qcom_geni,0x4a90000` / `ramoops@78c00000`), SMP de 8 núcleos, 4 GiB RAM y ausencia de fallos XPU sobre `reserved-memory`. |
| `gpio-reserved-ranges` en TLMM | En SM-A235M, GPIO 0–3 pertenecen a HLOS (`spi0` Novatek), a diferencia de CHUWI AuPad. Verificar si GPIO 14–17 (QUPv3 SE5, deshabilitado en stock) están protegidos por TrustZone y añadir `gpio-reserved-ranges = <14 4>` solo si se confirma. |
| Clocks (`gcc-sm6225`, `rpmcc-sm6225`) | Verificar `/sys/kernel/debug/clk/clk_summary` contra Android 4.19, enganche de `gpll8..11` (en especial `gpll10` con `PLL_FSM_LEGACY_MODE` y `gpll9` Zonda). |
| PM6125 y reguladores | Confirmar sondeo de `spmi_bus` vía MPM pin 86, `pon_pwrkey`, `pon_resin`, `vol_up` (`pm6125_gpios 5`), y voltajes reales de L4A–L24A. |
| Térmica y Watchdog | Confirmar lectura de los 16 sensores de `tsens0`, disparos pasivos a 95 °C en CPU0/CPU4 y funcionamiento de `qcom_wdt`. |
| Almacenamiento UFS y microSD | Habilitar `&ufs_mem_hc` + `&ufs_mem_phy` en modo **solo lectura** primero (`blockdev --setro`), verificar 2 carriles HS-G3 y paridad de hashes; probar detección de tarjeta en `&sdhc_2` (polaridad `GPIO 88`). |
| USB HS y cargador Samsung S2MU106 | Habilitar `&usb` + `&usb_hsphy` en modo gadget HS; investigar posteriormente soporte abierto para Samsung S2MU106 MUIC/charger (fuera de PM6125). |
| Integración con OpenBluetooth | Unir el fragmento Bluetooth sobre `&uart3` y `&vreg_l9a`/`&vreg_l16a`/`&vreg_l17a`/`&vreg_l23a` sin duplicar nodos ni reguladores; aclarar propiedad de GPIO 87 (`SW_CTRL`) e ID ROM físico. |
| Integración con OpenModem / Remoteprocs | Verificar `reg` de `remoteproc_adsp` (`0x0a400000` vs `0x0ab00000`), colocación de firmwares del silicio (`modem.*`, `adsp.*`, `cdsp.*`, `ipa_fws.*`), y nodo IPA v4.2 (`0x05800000`, `pil_ipa_fw_mem` en `0x57300000`) cuando OpenModem lo requiera. |
| Display / GPU / Audio / Cámaras / Sensores | Nivel 4 futuro: panel Novatek NT36672C (`ss_dsi_panel_NT36672C_PM6585JB3_FHD`), táctil SPI Novatek (`spi0`), firmware Adreno `a630_sqe.fw`/`a610_zap.*` + voto MX, LPASS/AudioReach (`tfa98xx` rev 09). |

## 3. Declaración de estado
Khaje Core permanece estrictamente en **estado experimental offline**. Ningún componente se declara funcional en hardware real hasta completar las pruebas físicas autorizadas sobre el Samsung Galaxy A23 4G SM-A235M.

## Pendientes actualizados tras Misión 7.30 (2026-12-06)
- **Misión 7.31 (`E8-U`):** Prueba física autorizada de solo lectura de OpenUFS U0–U4 + Interconnect SM6225 Stage I2 (`qcom,sm6225-*`, `boot-e8-u-linux-6.6.img`, `66981a0e...`).
- **OpenDisplay (`E8-D`/`E8-DU` — `NO-GO`):** Cerrar power-domain externo MDSS/RPMPD, máscaras DPU 6.10, transición continuous-splash→DRM, bus I²C 35 vs `i2c2` y temporización 60 Hz.
- **OpenPower / OpenUSB / OpenModem / OpenBluetooth:** Port funcional de registros S2MU106/HL7132/S2MPB03, USB-C attach/ADB FunctionFS, `ipa_data` SM6225 (IPA v4.2), validación PAS MPSS, ID ROM/firmware Bluetooth y `28` diagnósticos de schema `dtbs_check`.

## Pendientes actualizados tras Misión 7.31 (2026-12-06)
- **Candidato `E8-U2` (2 correcciones exactas de 1 línea):**
  1. `drivers/interconnect/qcom/sm6225.c:1487`: `.name = "qnoc-sm6115"` → `.name = "qnoc-sm6225"`.
  2. `drivers/ufs/host/ufs-qcom.c:1069`: mover `if (!host) return 0;` antes de `struct phy *phy = host->generic_phy;`.
- Tras recompilar `E8-U2` en GitHub Actions y obtener autorización expresa, re-ejecutar U2–U4 (y posteriormente U5 con lector de solo lectura dedicado).


---

## Actualización Misión 7.31.1 (2026-12-06)

- **Cerrado:**
  - Defecto U2 (`drivers/interconnect/qcom/sm6225.c:1487`, `.name = "qnoc-sm6115"` → `"qnoc-sm6225"`, commit `990290ab0`).
  - Defecto U3 (`drivers/ufs/host/ufs-qcom.c:1069`, NULL deref `host->generic_phy` antes de `if (!host)`, commit `be28eaf12`).
  - Recompilación ARM64 con `ccache` (`47703172899`) y empaquetado offline `4/4` `libufdt` de `E8-BASE2` (`8243ff9f...`) y `E8-U2` (`f26a4684...`).
- **Pendiente (requiere autorización expresa del usuario):**
  - Validación física de `E8-U2` (y opcionalmente control `E8-BASE2`) en Misión 7.32 para confirmar binding físico de los 6 proveedores `qnoc-sm6225`, inicialización de `4804000.ufshc`, enlace UniPro/UFS, detección de 6 LUNs y tablas GPT en modo estrictamente solo lectura.
  - Mantener deshabilitados ICE, MDSS, Bluetooth y MPSS hasta completar validación física de UFS.


---

## Actualización Misión 7.32 (2026-12-06)

- **Validado físicamente y cerrado:**
  - Registro `qnoc-sm6225` (`0` `-EEXIST`) y binding de los `6/6` proveedores SM6225 en `rc=0` (`deferred: 0`).
  - Eliminación total del Oops en `ufs_qcom_setup_clocks()` en silicio real.
- **Siguiente corrección acotada (para `E8-U3`):**
  - En `drivers/interconnect/qcom/sm6225.c`: cambiar `xm_ufs_mem.mas_rpm_id = 167 → -1` y `qhs_ufs_mem_cfg.slv_rpm_id = 262 → -1` (nodos `qcom,ap-owned;` en `running.dts`, igual que `xm_usb3_0`/`qhs_usb3` en `sm6115.c`), auditar `gpu_vert` (`165`/`266`) y validar físicamente U3–U5 (`4804000.ufs`, UniPro, 6 LUNs `sda–sdf`, GPT en solo lectura).


---

## Actualización Misión 7.32.1 (2026-12-06)

- **Cerrado:** Corrección `.mas_rpm_id = -1` (`xm_ufs_mem`) y `.slv_rpm_id = -1` (`qhs_ufs_mem_cfg`) en `sm6225.c` (`1203d7cf6`), auditoría completa de 93 nodos `ap-owned`, compilación CI `47707565329` y empaquetado de `E8-BASE3` (`036c759e...`) y `E8-U3` (`e406dfe2...`).
- **Pendiente (requiere autorización expresa):** Validación física de `E8-BASE3` / `E8-U3` (Misión 7.33) para confirmar voting UFS sin `-ENXIO`, inicialización HCI/UniPro de `4804000.ufs`, enumeración de 6 LUNs (`sda–sdf`) y tablas GPT en modo solo lectura.


---

## Actualización Misión 7.33 (2026-12-06)

- **Validado físicamente y cerrado:** Interconnect SM6225 Stage I2 (**U2 PASS 100 %**, `6/6` proveedores + voting UFS sin `-ENXIO`) y `probe of 4804000.ufs returned 0` (`scsi host0: ufshcd`, enlace UniPro levantado sin errores UIC).
- **Siguiente auditoría focalizada (`NOP OUT failed -11`):** auditar `reset-gpios` (`tlmm 113`) vs `pinctrl` `dev-reset-assert`/`deassert` (`ufs_reset` dedicado en `running.dts`), `qcom,vddp-ref-clk-supply`, reguladores `vcc`/`vccq2` y ruta DMA de `4804000.ufs` para completar U4 (6 LUNs) y U5 (GPT).


---

## Actualización Misión 7.33.1 (2026-12-06)

- **Cerrado:** Diagnóstico forense completo de `NOP OUT failed -11`, restauración de `iommus = <&apps_smmu 0x100 0>` en `sm6225-samsung-a235m-e8-u.dts` (`b7b02c68a`), compilación CI `47711774512` y preparación offline de `E8-BASE4` (`570298aa...`) y `E8-U4` (`c9a80288...`).
- **Pendiente (requiere autorización expresa):** Validación física de `E8-U4` (y control `E8-BASE4`) en Misión 7.34 para confirmar `4804000.ufs: Adding to iommu group`, respuesta `NOP IN`, enumeración de 6 LUNs (`sda–sdf`) y tablas GPT en modo estrictamente solo lectura.


---

## Actualización Misión 7.34 (2026-12-06)

- **Validado físicamente y cerrado (`U1–U5 PASS`):** OpenUFS completo en Linux `6.6.163` con SMMU estrictamente activo (SID `0x100`), Interconnect nativo SM6225 (`6/6` proveedores), `6/6` LUNs `SAMSUNG KM5P9001DM-B424` y `78` particiones GPT en solo lectura.
- **Pendiente para fases posteriores:**
  - Evaluar opcionalmente `limit-hs-gear = <3>;` para el evento UIC no fatal puntual de `t=3.80 s` (`saved_uic_err=0x42`).
  - Validación de lecturas SHA-256 repetidas cuando se habilite herramienta controlada de solo lectura en initramfs.
  - Siguientes subsistemas aún aislados (`MDSS`/Display, Bluetooth, MPSS, ICE) según plan escalonado.


---

## Actualización Misión 7.35 (2026-12-06)

- **Cerrado:** Captura de referencia `4.19.157` (`6/6` LUNs `3x` SHA-256), análisis del evento UIC `t=3.80 s`, compilación/auditoría del initramfs `E6-UFS-RO` (`05b01782...`) y empaquetado de `boot-e8-u4-ro-linux-6.6.img` (`67acb25f...`).
- **Pendiente (requiere autorización expresa):** Ejecución del plan R1–R4 (`OPENUFS_EXTENDED_TEST_PLAN.md`) sobre `E8-U4-RO` (integridad `3x` SHA-256 en las 6 LUNs + estabilidad prolongada `120 s` → `10 min` + restauración Stock `4.19.157`).


---

## Actualización Misión 7.35.1 (2026-12-06)

- **Validado físicamente y cerrado:** Integridad bit-a-bit de lectura OpenUFS en Linux `6.6.163` vs Samsung `4.19.157` (**`216/216` lecturas SHA-256 `MATCH`** en las 6 LUNs durante `12 min` continuos, `32.8–42.0 °C`, `0` escrituras, `6/6` GPT post-restauración intactos).
- **Pendiente (optimización UFS / siguientes subsistemas):**
  - Evaluar en misión dedicada la eliminación del evento UIC `0x42` recurrente en salida de Hibern8 (`limit-hs-gear = <3>;` / configuración Hibern8/clk-gating).
  - Siguientes subsistemas aún aislados (OpenDisplay/MDSS, Bluetooth, MPSS, ICE) solo bajo autorización expresa.


---

## Actualización Misión 7.35.2 (2026-12-06)

- **Cerrado:** Auditoría forense completa de M7.35.1, descarte de `limit-hs-gear` (inexistente en `6.6.163`), demostración de causa raíz H2/H7 (`phy_power_off()` en `ufs_qcom_setup_clocks()` durante `UIC_LINK_HIBERN8_STATE`), parche `0041`, CI `47720357934` (`6.6.163-00041-g660740a487d2`) y empaquetado/validación de `boot-e8-u5-ro-linux-6.6.img` (`28c450c2...`).
- **Pendiente (requiere autorización expresa):** Validación física de `E8-U5-RO` (`OPENUFS_STABILIZATION_TEST_PLAN.md`) con umbral estricto de aborto UIC / `host_reset` y monitoreo continuo de TSENS para confirmar `OPENUFS-STABLE-GO` (`0` `saved_uic_err=0x42`, `0` `host_reset`, `hibern8_exit_cnt > 1`, `100 %` SHA-256 `MATCH`).
- **Subsistemas aún aislados:** OpenDisplay/MDSS, Bluetooth, MPSS e ICE permanecen fuera de alcance hasta completar la estabilización física de OpenUFS y recibir autorización expresa.


---

## Actualización Misión 7.35.3 (2026-12-06)

- **Cerrado y congelado:** OpenUFS en modo solo lectura estabilizado y validado físicamente durante `734.91 s` (`E8-U5-RO`, `6.6.163-00041-g660740a487d2`, `252/252` SHA-256 `MATCH`, `695.44 s` en `HIBERN8`, `0` errores UIC, `0` `host_reset`, `30.8–35.9 °C`, `6/6` GPT post-restauración intactos). Veredicto: **`OPENUFS-STABLE-GO = GO (MODO SOLO LECTURA)`**.
- **Siguiente frente preparado (NO iniciado automáticamente):** **OpenDisplay (MDSS/DSI/panel)** sobre la base congelada `E8-U5-RO` (`OPENDISPLAY_HANDOFF_REPORT.md`), sujeto a auditoría previa de relojes/reguladores/GPIOs/SMMU y autorización expresa del usuario.
- **Fuera de alcance actual:** escritura UFS, rendimiento máximo, ICE, Bluetooth y MPSS.


---

## Actualización Misión 7.36 (2026-12-06)

- **Cerrado (estático + CI + offline):** Auditoría e integración D1–D6 de OpenDisplay-A23 90 Hz (`45` parches, `6.6.163-00045-g4e1d0d8663f9`, CI `47727170811`), resolución `i2c-35 == &i2c2`, `mdss_gdsc @ 0x1004`, corrección de 2 bugs bloqueantes en `NT36672C` y empaquetado offline de `E8-D` (`6a438032...`) y `E8-DU` (`0a6e7461...`).
- **Pendiente (requiere autorización expresa independiente):**
  1. Validación física de **`E8-D`** (OpenDisplay aislado, 120 s Dual-ACM + TSENS + verificación `/dev/dri/card0` 90 Hz + restauración Stock).
  2. Validación física de **`E8-DU`** (solo si `E8-D` pasa: OpenDisplay + OpenUFS RO sin regresiones de Hibern8 en `vreg_l4a`/`vreg_l18a`).
- **Fuera de alcance actual:** modo 60 Hz, GPU Adreno 610, escritura UFS, ICE, Bluetooth y MPSS.


---

## Actualización Misión 7.37 (2026-12-06)

- **Resuelto y congelado:** OpenDisplay-A23 (`E8-D-DRM-DIAG7`, `10/10 PASS`: First Light, `90.000 Hz`, `0` FIFO/DSI/SMMU, `335` fotogramas Tux, brillo físico `DCS 0x51 + S2DPS01A01` confirmado visualmente, `120 s` estabilidad térmica `35.5–37.8 °C`).
- **Siguiente hito activo (Misión 7.38):** Integración física conjunta **OpenDisplay-A23 + OpenUFS-A23 RO** (`E8-DU-STABLE`), auditoría de reguladores compartidos (`L4A`/`L18A`), SMMU (`0x100`, `0x420`, `0x421`, GPI DMA), interconnect SM6225 y runtime PM/Hibern8.
- **Subsistemas todavía deshabilitados y fuera de alcance:** OpenTouch, OpenGPU (Adreno 610), ICE, Bluetooth, MPSS/OpenModem, audio, cámara.


---

## Actualización Misión 7.38 (2026-12-06)

- **Resuelto y congelado:** Integración física conjunta **OpenDisplay-A23 90 Hz + OpenUFS-A23 RO** (`E8-DU-STABLE`, `C1`–`C11` `100 % PASS`, `342/342` SHA-256 `MATCH`, `869.21 s` Hibern8, `90.000 Hz`, `0` errores, TSENS `32.4–35.1 °C`).
- **Pendiente de siguiente decisión técnica (requiere autorización expresa):**
  - Integrar los cambios mínimos del DTB de `E8-DU-STABLE` (`&dispcc`, `&qupv3_id_0`, `&gpi_dma0` en in-tree `sm6225-samsung-a235m-e8-du.dts`).
  - Evaluar siguiente subsistema (p. ej. OpenTouch / entrada táctil, o arranque de userspace mínimo sobre UFS RO).
- **Subsistemas todavía deshabilitados y fuera de alcance:** OpenTouch, OpenGPU (Adreno 610), ICE, Bluetooth, MPSS/OpenModem, audio, cámara.


---

## Actualización Misión 7.39 (2026-12-10)

- **Cerrado (auditoría T5 + reconciliación `0051`–`0055` + CI `48714636088` + validación offline `E8-DUT-FT1`):**
  - Corregidos 7 defectos bloqueantes heredados de `b57fa0e94`/`09e583c77` (Makefile omitido, doble `nvt_get_le32`, `select INPUT_MT`, mapa de memoria `NT36675` `0x22D00`/`hw_crc=2`/longitud 3 bytes para ILM de 17 bits `0x12D17`, verificación CRC hardware `0x3F133`/`0x3F120`/`0x3F124`, chunk SPI `3968 B` + `qup_spi0_a23_active` `6 mA`/`bias-disable` + `IRQF_NO_AUTOEN`, `$ref` YAML y replay selectivo del notificador).
  - Auditado OpenGPU G4 (`2339640b6`) sin activar GPU ni `adreno_smmu`; adoptado `&adreno_smmu { status = "disabled"; };` de `53d699ce4`.
  - Empaquetado offline limpio `boot-e8-dut-ft1-nofw-linux-6.6.img` (`bf5c4fc1...`) con `E6-DRM-TOUCH-DIAG4` (`9/9` comandos allowlisted, `62/62` pruebas host) y `4/4` motores overlay (`slack = +3 870 B`).
- **Pendiente (requiere autorización expresa antes de tocar el teléfono):**
  1. Reconectar el SM-A235M vía USB/ADB para re-verificar en vivo Stock `4.19.157-perf`, `6/6` regiones GPT y diagnóstico opcional de solo lectura KernelSU sobre `spi0.0` (`4a80000.spi`).
  2. Autorizar la ejecución local de `stage_private_fw_initramfs.sh --authorized` dentro de `/mnt/khaje-linux` para incorporar `/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` (`3f5b36e3...`) exclusivamente en el initramfs privado `boot-e8-dut-ft1-private-linux-6.6.img` (nunca en Git/GitHub).
  3. Ejecutar la validación física controlada **T6 (`FT1`–`FT12`)** flasheando exclusivamente `--BOOT` y `--DTBO` (`dtbo-control-e3-g.img`), incluyendo confirmación empírica FIFO vs GPI DMA en GENI SE0 y captura de eventos reales en Linux 6.6.
- **Subsistemas todavía deshabilitados y fuera de alcance:** OpenGPU (Adreno 610 / `adreno_smmu` / `gpucc`), `i2c0`, ICE, escritura UFS, Bluetooth, MPSS/OpenModem, audio, cámara.


---

## Actualización Misión 7.39.1 (2026-12-11)

- **Validado físicamente en `E8-DUT-FT1` (`309.83 s`, `6.6.163-00055-g68b2673f4f0e`):**
  - Arranque Linux 6.6 + Dual-ACM (`FT1`), OpenDisplay `89.958 Hz` (`FT2`), GENI SPI0 + GPI DMA (`FT3`, `633` IRQs en `gpi-dma` GPII0, `0` SMMU), lectura real del trim ID `0c0000726603 @ 0x1f64e -> NT36672C/NT36675` (`FT4`), descarga SRAM de 18 particiones + `nvt_check_reset_state() == 0` `6/6` veces (`FT5`), `/dev/input/event0` (`FT7`), ciclo `panel_cycle 1` (`OFF→ON`), coexistencia UFS RO `6/6` (`18/18` `MATCH`), y recuperación Stock `4.19.157-perf` (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `pstore=0`).
- **Bloqueo aislado en `FT6` (próximo parche `0056` / candidato `E8-DUT-FT2`, pendiente de autorización):**
  - Corregir `novatek-nt36672c-spi.c:400-407` para alinear con Samsung `nt36xxx_fw_update.c:954-972`: tras `nvt_check_reset_state() == 0`, validar `nvt_log_fw_info()` (`0x22D78`) y habilitar IRQ 89 (`GPIO34`), reservando `nvt_dump_bld_hw_crc()` (`0x3F133`/`0x3F120`/`0x3F124`) solo para la rama de fallo cuando `nvt_check_reset_state()` falle.
  - Ejecutar `FT6–FT12` completos (incluyendo prueba visual `touch_test` con Denis, `3` ciclos `panel_cycle` y estabilidad `120 s + 600 s`) una vez compilado y autorizado `E8-DUT-FT2`.
- **Subsistemas todavía deshabilitados y fuera de alcance:** OpenGPU (Adreno 610 / `adreno_smmu` / `gpucc`), `i2c0`, ICE, escritura UFS, Bluetooth, MPSS/OpenModem, audio, cámara.


---

## Actualización Misión 7.39.2 (2026-12-11)

- **Cerrado offline (parche `0056` + regresiones + CI `48726546593` + `E8-DUT-FT2`):**
  - Parche `0056` (`d73a31cd4`) alinea el flujo HW-CRC con Samsung `nt36xxx_fw_update.c:954-972`, preserva la verificación HW-CRC en bootloader + validación obligatoria `FWINFO` (`0x22D78`) + volcado diagnóstico `0x3F1xx` en ruta de fallo + ESD handshake (`0x77×6`) + `spi_device_id` + 4 suites de regresión host `PASS`.
  - Candidato privado `boot-e8-dut-ft2-private-linux-6.6.img` (`c0740461...`) empaquetado localmente en `/mnt/khaje-linux` y verificado con `unpack_bootimg` `3/3` y `4/4` motores overlay (`slack = +3 870 B`).
- **Pendiente (requiere autorización expresa antes de flashear):**
  1. Validación física única controlada de **`E8-DUT-FT2`** (`FT1–FT12`, incluyendo prueba visual interactiva `touch_test` con el propietario, verificación de multitáctil 2/5/10 dedos, 60 s sin contactos fantasma, `panel_cycle 3`, estabilidad conjunta `120 s + 600 s` y recuperación Stock `4.19.157-perf`).
  2. **OpenDisplay / OpenPower (investigación térmica pendiente):** caracterizar el calentamiento localizado observado por el propietario en el borde inferior delantero del LCD dependiente del brillo (`83 %` frente a `30 %`) sin modificar voltajes ni corriente de retroiluminación hasta auditar la curva `S2DPS01A01`/`DCS 0x51` y la contribución del COF/LED bar (`OPENDISPLAY_OPENPOWER_LCD_CHIN_THERMAL_NOTE.md`).
- **Subsistemas todavía deshabilitados y fuera de alcance:** OpenGPU (Adreno 610 / `adreno_smmu` / `gpucc`), `i2c0`, ICE, escritura UFS, Bluetooth, MPSS/OpenModem, audio, cámara.


---

## Actualización Misión 7.39.3 (2026-12-11)

- **Demostrado físicamente en `E8-DUT-FT2`:** el firmware `nt36672_a23_csot.bin` arranca en SRAM bajo Linux 6.6 y reporta exactamente **`ver=0xa0 ~ver=0x5f x=1080 y=2520`** en `0x22D78`, idéntico bit-a-bit a Stock `4.19.157` (`fw_ver=160, x_num=16, y_num=36, abs_x_max=1080, abs_y_max=2520, PID=5F49`).
- **Pendiente (requiere autorización expresa):**
  1. Preparar **Parche `0057` / `E8-DUT-FT3`** (1 línea: eliminar la comparación `buf[0] != image.version` en `nvt_verify_fw_info()` para alinear exactamente con Samsung `nt36xxx.c:983` `(buf[0]+buf[1])==0xff`, manteniendo íntegro el HW-CRC del bootloader + diagnóstico de fallo + clamp seguro de `y <= 2520 -> 2408`), compilar en CI con `ccache` (~7 min) y ejecutar **`FT6–FT12`** + `touch_test` visual con el propietario.
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %` brillo).


---

## Actualización Misión 7.39.4 (2026-12-11)

- **Cerrado offline (parche `0057` + auditoría Samsung `4.19.157` + CI `48859499550` + `E8-DUT-FT3`):**
  - Eliminada la comparación injustificada `0xA0 != 0x12`, reproducido exactamente el filtrado runtime `1080×2520` de Samsung `nt36xxx.c:2494` sin escalado ni clamp arbitrario, y validadas regresiones `0xA0/0x5F` + `Y = 2408/2409/2520/2521` + 10 dedos simultáneos.
  - Empaquetado privado local `boot-e8-dut-ft3-private-linux-6.6.img` (`4aa932cd...`) verificado con `unpack_bootimg` `3/3` y `4/4` motores overlay (`slack = +3 870 B`).
- **Pendiente (requiere autorización expresa antes de flashear):**
  1. Validación física única controlada de **`E8-DUT-FT3`** con brillo inicial al ~30 % (`bl_set 76`), `FT1–FT12`, prueba interactiva visual **`touch_test`** con el propietario (centro + 4 esquinas, deslizamientos H/V, figuras, 2/5/10 dedos, liberación, 60 s sin contactos fantasma, Tux), `panel_cycle 3`, estabilidad conjunta `120 s + 600 s` y recuperación Stock `4.19.157-perf`.
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.13 (2026-12-12)

- **Cerrado (solo auditoría estática + diagnósticos vivos no destructivos en Stock `4.19.157-perf`):**
  - Reconstrucción verificada del worktree FT7-B (`0001`–`0060`, tree `8c839a69...` `EXACT PASS`), Auditorías A–F completas (`first-boot/mission-7.39.13/`), y verificación criptográfica pendiente de Stock (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, SELinux `Enforcing`).
  - Descartada la ausencia de `HOST_CMD` SEC como bloqueante (`DISPROVEN`); debilitada la configuración software de `GPIO34`/TLMM (`tlmm_ctl=0xc0`, `intr_cfg=0x7b` coinciden bit-a-bit con `pinctrl-khaje.c`).
- **Pendiente (requiere autorización expresa antes de implementar, compilar o flashear):**
  1. **Propuesta `E8-DUT-FT8` / Parche `0061` (FT8-A):** Mover `NT36672C_PANEL_POWERED` a `.enable()` y `POWERING_OFF` a `.disable()` en `panel-novatek-nt36672c-pm6585jb3.c` (1 solo archivo, sin tocar tablas DSI ni 90 Hz) para ejecutar la descarga SRAM y `BOOT_RDY=1` con DSI HS Video / VSYNC activo y comprobar si `0x22D60` progresa de `0xA0` a `0xA1..0xA3`.
  2. **Experimento reservado FT8-B (`0062`):** Solo si FT8-A muestra `bad_checksum > 0` o repetición de 18 B en lecturas `110 B`, poblar `peripheral.rx_len` en la rama `SPI_DUPLEX` de `drivers/spi/spi-geni-qcom.c` (igualando Samsung `4.19.157`).
  3. **Investigación térmica pendiente** OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.14 (2026-12-12)

- **Cerrado offline (`E8-DUT-FT8-A`, Parche `0061`):**
  - Verificado orden exacto DRM/DPU/DSI/Panel en Linux `6.6.163`, implementados `.enable()`/`.disable()` exclusivamente en `panel-novatek-nt36672c-pm6585jb3.c`, compilado en CI `49053747803` (`W=1`, `0` warnings en OpenDisplay/OpenTouch, DTB idéntico a FT7-B) y empaquetado en host privado (`boot-e8-dut-ft8a-private-linux-6.6.img`: `fab87663...`, `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS`, `slack = +3 870 B`).
- **Pendiente (requiere autorización expresa independiente antes de flashear):**
  1. **Validación física controlada de `E8-DUT-FT8-A`** (etapas `1`–`13` en `first-boot/mission-7.39.14/E8_DUT_FT8A_PHYSICAL_TEST_PLAN.md`, brillo ~30 %, observación de cronología `nt36672c_enable` → `RESET_STATE`, `GPIO34`, `touch_test 60`, coexistencia UFS RO y recuperación Stock con verificación KernelSU).
  2. **Evaluación condicional de Parche `0062` (FT8-B):** Solo si `E8-DUT-FT8-A` genera IRQs con `bad_checksum > 0` o repetición de 18 B en lecturas `110 B` (`spi-geni-qcom.c` `SPI_DUPLEX` `rx_len`).
  3. **Investigación térmica pendiente** OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.15 (2026-12-12)

- **Cerrado físicamente (`E8-DUT-FT8-A`, Parche `0061`):**
  - Validación física completa + restauración Stock `4.19.157-perf` verificada criptográficamente (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, SELinux `Enforcing`).
  - **H1 (`.prepare()` vs `.enable()` aislada) queda `WEAKENED` como causa suficiente:** pese a confirmarse el desplazamiento cronológico en hardware, `RESET_STATE` permaneció en `0xA0` (`2.2..224.2 s`) y `touch_test 60` + captura de 2 s bajo contacto confirmado arrojaron `0` IRQs y `0` transiciones `GPIO34`.
- **Pendiente (causa raíz OpenTouch-A23 ABIERTA; sin parche `0062` autorizado todavía):**
  1. **Misión `7.39.16` propuesta:** Auditar qué hace transicionar `RESET_STATE` de `0xA0` a `0xA3` en Stock `4.19.157-perf` (descarga diferida tras `fb0`/scanout activo, comandos `HOST_CMD`/inicialización post-`boot_ready`, secuencia exacta de escritura SRAM/SPI y traza `dmesg` de Stock en ciclo pantalla OFF→ON).
  2. **Evaluar Parche `0062` (`SPI_DUPLEX` `rx_len`)** únicamente tras confirmar si interviene en el arranque/descarga o cuando aparezcan tramas SPI con `irq > 0`.
  3. **Investigación térmica pendiente** OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.16 (2026-12-12)

- **Cerrado offline (`E8-DUT-FT9`, Parche `0062`):**
  - Confirmados dos defectos en `drivers/spi/spi-geni-qcom.c` (`SPI_DUPLEX` con `peripheral.rx_len = 0` → `TRE_RX_LEN = 0` y ausencia de espera `rx_desc`), implementado Parche `0062` conservando `0061`, compilado en CI `49060768131` (`0` warnings `W=1`) y validado offline (`boot-e8-dut-ft9-private-linux-6.6.img`: `e767f7c2...`, `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS`).
  - Demostrado en `msm_atomic.c:236, 291` + `dpu_encoder_phys_vid.c:480, 643` que FT8-A solo demostró orden de callbacks DRM y que `enable_timing(1)` / primer `VBLANK` ocurren **después** de `nt36672c_enable()`.
- **Pendiente (requiere autorización expresa independiente antes de flashear):**
  1. **Validación física controlada de `E8-DUT-FT9`** (`first-boot/mission-7.39.16/E8_DUT_FT9_PHYSICAL_TEST_PLAN.md`): verificar desaparición de la corrupción `6 × 18 B` en `nvt_probe packet`, `0` errores DMA RX, estado real de `RESET_STATE` y `touch_test 60`.
  2. Si `E8-DUT-FT9` confirma SPI RX íntegro con `RESET_STATE=0xA0` y `0` IRQs, diseñar sincronización real post-`enable_timing(1)` / primer `VBLANK` (sin retrasos arbitrarios).
  3. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.17 (2026-12-12)

- **Cerrado físicamente (`E8-DUT-FT9`, Parche `0062`):**
  - Validación física completa + restauración Stock `4.19.157-perf` verificada criptográficamente (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `SELinux Enforcing`, `NVT-ts` `889` IRQs).
  - **Escenario B con matiz E:** `0` regresiones ni residuos DMA en `spi-geni-qcom.c`, pero `RESET_STATE=0xA0`, `0` IRQs `GPIO34` y persistencia del patrón `6 × 18 B` en `nvt_probe packet` (`TRE_RX_LEN=0` queda descartado como origen del patrón).
- **Pendiente (causa raíz OpenTouch-A23 ABIERTA; Parche `0063` NO implementado todavía):**
  1. **Propuesta `E8-DUT-FT10` (`0063`):** sincronización TDDI efectiva posterior a `hw_intf->ops.enable_timing(1)` y al **primer `VBLANK` físico** (`work_struct` diferida + `drm_crtc_vblank_count()`, sin retrasos arbitrarios), detallada en `first-boot/mission-7.39.17/OPENTOUCH_FT9_ROOT_CAUSE_AND_FT10_PROPOSAL.md`.
  2. Complemento opcional no destructivo en Stock vivo: capturar traza `dmesg` de `NVT-ts`/`sde_dsi` en un ciclo pantalla OFF→ON.
  3. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.18 (2026-12-12)

- **Cerrado offline (`E8-DUT-FT10`, Parche `0063`):**
  - Implementada sincronización TDDI diferida y cancelable post-`hw_intf->ops.enable_timing(1)` + primer `VBLANK` físico real (workqueue `nt36672c-tddi`, timeout `2000 ms`, `boottime_ns` completo hasta primera IRQ/paquete/Input), compilada en CI `49065470703` (`0` warnings `W=1`, DTB idéntico a FT9) y validada offline (`boot-e8-dut-ft10-private-linux-6.6.img`: `c09489e4...`, `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS`).
  - Completada auditoría estática independiente `6 × 18 B` (`OPENTOUCH_SPI_REPEATED_DATA_AUDIT.md`, sin cambios SPI en FT10).
- **Pendiente (requiere autorización expresa independiente antes de flashear):**
  1. **Validación física controlada de `E8-DUT-FT10`** (`first-boot/mission-7.39.18/E8_DUT_FT10_PHYSICAL_TEST_PLAN.md`): verificar cronología `enable_timing(1)` → `VBLANK` → descarga SRAM, transición `RESET_STATE`, `GPIO34`, `touch_test 60`, `nvt_probe packet` aislado y recuperación Stock KernelSU.
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.19 (2026-12-12)

- **Cerrado físicamente (`E8-DUT-FT10`, Parche `0063`):**
  - Validación física completa + restauración Stock `4.19.157-perf` verificada criptográficamente (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `SELinux Enforcing`, `MPON`, `pstore` vacío).
  - **`VBLANK` real confirmado (`+446 ms` antes de descarga SRAM, `0` timeouts), pero ausencia de contactos** (`RESET_STATE=0xA0`, `0` IRQs `GPIO34`, patrón `6 × 18 B` persistente). Sin Parche `0064`.
- **Pendiente (siguiente investigación — SIN compilar ni flashear hasta aprobar diseño y dependencias):**
  1. **`OpenTouch-SamsungREF`** (`first-boot/mission-7.39.19/OPENTOUCH_SAMSUNG_REF_PROPOSAL.md`): instrumentación diferencial del controlador Samsung `4.19.157` (`nt36523_spi`) y evaluación de su port diagnóstico temporal a Linux `6.6.163` (preservando OpenTouch-A23 como controlador definitivo experimental).
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.20 (2026-12-12)

- **Cerrado offline (`first-boot/mission-7.39.20/`):** auditoría completa REF0/REF1/REF2 de `OpenTouch-SamsungREF`, parche diagnóstico `4.19` verificado en seco (`24be0a28...`), formato JSONL común `khaje-nvt-trace-v1` y herramienta `tools/samsungref_diff.py` (`self-test: PASS`).
- **Pendiente (requiere autorización independiente antes de compilar o flashear):**
  1. Decidir si ejecutar primero **REF2** (port diagnóstico temporal `CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG` sobre Linux `6.6.163` reutilizando la rama CI caliente `ci/a235m-e8-mission-7.39.18-ft10` — prueba binaria más rápida con infraestructura CI ya operativa) y/o **REF1** (workflow CI dedicado Clang 10.0 / GCC 4.9 para compilar Samsung `4.19.157` instrumentado).
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


---

## Actualización Misión 7.39.21 (2026-12-12)

- **Cerrado offline (`E8-DUT-SamsungREF66`):**
  - Capturada línea base Stock `4.19.157` (`1 359` `spi_transfer_start`, `190` `drm_vblank_event`, `0xA0 → 0xA3` en `+16.7 ms` en ciclo OFF→ON).
  - Implementado y compilado `OpenTouch-SamsungREF` (`CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG=y`, `NT36672C_SPI=n`, OpenTouch-A23 preservado intacto) en CI `49070899122` (rama caliente `ci/a235m-e8-mission-7.39.18-ft10`), empaquetado localmente (`boot-e8-dut-samsungref66-private-linux-6.6.img`: `36e6c070...`, `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS`).
- **Pendiente (requiere autorización expresa independiente antes de flashear):**
  1. **Validación física controlada de `E8-DUT-SamsungREF66`** (`first-boot/mission-7.39.21/SAMSUNGREF_66_PHYSICAL_TEST_PLAN.md`): prueba binaria discriminante (driver Novatek vs entorno plataforma `6.6.163`) + exportación `/sys/kernel/debug/nvt_ref_trace/events` + restauración Stock KernelSU.
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).

## Actualización Misión 7.39.22 (2026-12-13)
- **Pendiente (esperando autorización):** `E8-DUT-SamsungREF66-v2` — corregir únicamente `nvt_parse_bin_header()` (usar parser exacto de Samsung `4.19.157`: `end=le32(fw[0..3])`, `0x30..end`, `fw[0x28]`) y exponer el ring buffer `khaje-nvt-trace-v1` bajo `/sys/kernel/debug/spi0.0/probe` (allowlist E6), reutilizando la rama CI caliente `ci/a235m-e8-mission-7.39.18-ft10` (`ccache` `1.2 GB`).
- Causa raíz OpenTouch-A23 permanece abierta hasta ejecutar la prueba binaria completa con `SamsungREF66-v2`.

## Actualización Misión 7.39.23 (2026-12-13)
- **`E8-DUT-SamsungREF66-v2`** compilado y validado offline (`BOOT 00a9ce26...`, `DTBO 2758b258...`). Esperando autorización independiente para validación física controlada.

## Actualización Misión 7.39.24 (2026-12-13)
- **Resuelto (prueba binaria discriminante):** `E8-DUT-SamsungREF66-v2` validó físicamente First Touch y multitáctil (`6,541` IRQs, `7` dedos simultáneos, `0` fantasmas, `0` errores SPI/SMMU/DSI/UFS) en Linux `6.6.163`, demostrando que la plataforma `6.6.163` está sana y aislando la causa raíz exacta de `OpenTouch-A23` (`SWRST_N8_ADDR 0x03f0fe = 0x00` faltante tras `BOOT_RDY = 1` + puerta `RESET_STATE_REK >= 0xA1`). Stock `4.19.157-perf` restaurado y verificado `100 %`.
- **Pendiente (requiere nueva autorización expresa):**
  1. **Parche `0064` sobre `OpenTouch-A23`** (`novatek-nt36672c-spi.c`): añadir `nvt_write_u8(ts, ts->swrst_addr, 0x00)` + `10 ms` tras `BOOT_RDY = 1`, limpiar 3 B en `0x22d60`, exigir `RESET_STATE_REK >= 0xA1` (observado `0xA3`) y `nvt_set_page(EVENT_BUF_ADDR)` antes de `enable_irq()`, deshabilitar `CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG`, añadir tests unitarios, compilar en CI, empaquetar localmente y ejecutar validación física completa `FT1–FT12` (incluyendo multitáctil 10 dedos y 3 ciclos de panel).
  2. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).

## Actualización Misión 7.39.25 (2026-12-13)
- **Listo offline (`E8-DUT-FT11`, `OFFLINE-GO = GO`, sin flashear):** Parche aislado `0064` (`BOOT_RDY 0x03F10D=0x01 → 5 ms → SWRST_N8_ADDR 0x03F0FE=0x00 → 10 ms` + tests unitarios) compilado en CI `49137515060`, empaquetado localmente (`BOOT 3fe1267b...`, `DTBO E3-G 2758b258...`) y validado offline (`65/65` SHA-256). Esperando autorización expresa del propietario para ejecutar el plan físico `FT11` (`19` pruebas).
- **Puntos abiertos reservados fuera de `0064`:**
  1. Si `FT11` falla: auditar anomalía `1,008 ms` vs `188 ms` SRAM download + buffer en stack de `nvt_set_page()` bajo GPI DMA `0062`, pre-trim `ENG_RST`/`0x3F004`, limpieza 3 B en `0x22D60` y espera `RESET_STATE_REK >= 0xA1`.
  2. `SamsungREF66-v2` (referencia provisional congelada): documentados máximo físico de `7` dedos (no `10`) e investigación abierta sobre `active_contacts_end=7`.
  3. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).

## Actualización Post-FT11 y Preparación `E8-DUT-SamsungREF66-v3` (2026-12-13)
- **Cerrado:** prueba física `E8-DUT-FT11` (`FAIL_NO_CONTACTS`, `0064` refutado como causa única; 7 puntos forenses documentados en `mission-7.39.25/E8_DUT_FT11_PHYSICAL_TEST_REPORT.md`) + recuperación Stock KernelSU `100 %`. Desarrollo nativo `OpenTouch-A23` pausado temporalmente (preservando `0051–0064` intactos).
- **Pendiente inmediato (esperando autorización expresa):**
  1. **Validación física controlada de `E8-DUT-SamsungREF66-v3`** (`BOOT ea57fd58...`, `DTBO 2758b258...`): comprobar liberación limpia de los 10 slots (`active_contacts_end=0`), multitáctil, `0` fantasmas (`60 s`) y **`3/3` ciclos `panel_cycle 3`** con recuperación táctil real + restauración Stock KernelSU. *(Ninguno de los 2 puntos se declara resuelto hasta pasar esta prueba física.)*
  2. Tras validar estabilidad de `SamsungREF66-v3`, congelar la referencia funcional provisional (`Display 90 Hz + UFS RO + Touch 90 Hz`) y preparar handoff para **OpenGPU-A23 (Adreno 610)** (manteniendo GPU/SMMU gráfico deshabilitados hasta autorización).
  3. Retomar posteriormente `OpenTouch-A23` nativo (auditoría de `828–1,008 ms` vs `188 ms`, buffer DMA stack en `nvt_set_page()`, `ENG_RST`/`0x3F004`, `RESET_COMPLETE`, `REK`).
  4. Investigación térmica pendiente OpenDisplay/OpenPower del borde inferior LCD (`83 %` vs `30 %`).


## Actualización de Pendientes — Cierre Misión 7.39.26 y Handoff OpenGPU-A23 (2026-12-13)
- **Cerrado y congelado provisionalmente:** validación física de `E8-DUT-SamsungREF66-v3` (10 dedos simultáneos, liberación parcial y completa de slots `active=0 btn=0`, `0` fantasmas `60 s`, `3/3` ciclos `OFF→ON` `0xA3`/`resume_failures=0`, `uptime 627.82 s`, `0` errores SPI/SMMU, OpenDisplay 90 Hz + OpenUFS RO `6/6 MATCH`, restauración Stock KernelSU `100 %`). Etiqueta `e8-dut-samsungref66-v3-provisional-freeze`.
- **Siguiente paso habilitado (esperando autorización expresa):**
  1. **OpenGPU-A23 (Adreno 610, SM6225):** integrar selectivamente la serie auditada `integration/a23-6.6-opengpu-g4` (`48aee3683..2339640b6`), promover `CONFIG_SM_GPUCC_6225=y`, mantener `&gmu_wrapper` acotado (`0x0596a000..0x05990000`) e IOMMU aislado obligatorio (`&adreno_smmu`), y ejecutar validación escalonada (`G5-A gpucc+adreno_smmu` → `G5-B gpu+ZAP` con los 5 firmwares privados locales verificados `5/5` en Stock → `G5-C /dev/dri/renderD128`). GPU y SMMU gráfico permanecen **deshabilitados** hasta autorización.
  2. **Reanudación futura de `OpenTouch-A23` nativo (`0051–0064`, `e8-dut-ft11`):** ahora con evidencia física adicional de que descargas SRAM de `1,166–1,580 ms` sí alcanzan `0xA3` en `SamsungREF` durante ciclos `OFF→ON`, descartando la duración pura como causa suficiente del bloqueo `FT11` y concentrando la auditoría futura en DMA stack safety (`nvt_set_page()`), `ENG_RST`/`0x3F004`, `RESET_COMPLETE` y `REK`.
  3. **Investigación térmica OpenDisplay/OpenPower:** calentamiento localizado en el borde inferior del LCD dependiente del brillo (`83 %` vs `30 %`; `bl=77` mantuvo `display-thermal` en `33.6 °C`).


## Actualización de Pendientes — Misión 7.40 Offline (`E8-DUT-GPU-CTRL` listo, `GPU-PROBE` `BLOCKED`, 2026-12-13)
- **Preparado offline (esperando autorización física):** validación física de control **`E8-DUT-GPU-CTRL`** (`BOOT 56cd1654...`, `DTBO E3-G 2758b258...`) para confirmar cero regresiones sobre OpenDisplay 90 Hz, OpenUFS RO `6/6`, OpenUSB Dual-ACM y `SamsungREF66-v3` con los 4 nodos GPU en `disabled`.
- **Bloqueo principal de `GPU-PROBE` (sin cambios):** ownership y reset del SMMU gráfico (`adreno_smmu@59a0000`). Ruta escalonada documentada en `first-boot/mission-7.40/OPENGPU_SMMU_OWNERSHIP_AUDIT_7_40.md`:
  1. Fase `7.40-A`: `E8-DUT-GPU-CTRL` PASS.
  2. Fase `7.40-B`: `GPUCC-ONLY` (`&gpucc` `okay` aislado, `&adreno_smmu`/`&gpu`/`&gmu_wrapper` `disabled`) para validar `PLL0`/`PLL1`/`GPU_CX_GDSC`/`GPU_GX_GDSC`/`GPU_CC_HLOS1_VOTE_GPU_SMMU_CLK`.
  3. Fase `7.40-C`: observación pasiva no destructiva de `IDR1.NUMCB`/SMR/S2CR en `59a0000` (o diagnóstico `4.19.157-SMMU-DIAG.patch`) antes de autorizar cualquier reset en `adreno_smmu`.
  4. Fase `7.40-D`: `GPU-PROBE` a 320 MHz `low_svs` con los 5 firmwares privados locales (`5/5` SHA-256 verificados).
- **Auditoría pendiente independiente:** revisión de los `4` worktrees pre-OpenTouch (`6.0 GiB`) conservados tras la consolidación de OpenTouch.
- **Cerrado y congelado (`2026-12-13`):** `E8-DUT-GPU-CTRL-v2` superó físicamente todas las pruebas sin regresiones y fue congelado como **`e8-dut-gpu-ctrl-v2-stable`** (Stock `4.19.157-perf` restaurado y verificado vía KernelSU).
- **Desbloqueo técnico identificado para `GPU-PROBE` (`OPENGPU_SMMU_SAMSUNG_VS_UPSTREAM_DESIGN.md`):** evidencia viva en `/proc/interrupts` de Stock `4.19.157-perf` probó `CB0` (`hwirq 199`) = `gfx3d_user` (`SID 0`) y `CB1` (`hwirq 200`) = `gfx3d_secure` (`SID 2`, master-side HLOS), y Samsung `arm-smmu.c` no depende de KGSL. **Siguiente paso esperando autorización:** implementar `Patch 9108` (handoff + reset selectivo `skip_init` para `adreno_smmu` SM6225 en Linux `6.6.163` sin portar KGSL ni tocar `apps_smmu`) y compilar en la rama CI caliente (`1.5 GiB` `ccache`) el escalón 1 (`E8-DUT-GPU-SMMU-PROBE`: `&gpucc` + `&adreno_smmu`, `&gpu` `disabled`) y/o escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`).


## Actualización de Pendientes — Misión 7.40.1 (`Patch 9108` + `Patch 9109` Listos Offline, 2026-12-13)
- **Implementado y validado offline (`OFFLINE-GO = GO`, NO flasheado):** `Patch 9108` (`7d0508a11`, SMMU gráfico SM6225 selectivo `skip_init` + handoff + fallo cerrado en `CB0` sin hardware bypass) y `Patch 9109` (`8fcd722ac`, DTBs escalonados) en CI Run `49206145000`. Referencia `E8-DUT-GPU-CTRL-v2` (`e8-dut-gpu-ctrl-v2-stable`) preservada intacta.
- **Siguiente paso físico (esperando autorización expresa):** ejecutar exclusivamente **Escalón 1 — `E8-DUT-GPU-SMMU-PROBE`** (`BOOT 0c94b121...`, `DTBO 2758b258...`) para confirmar en hardware real `gpucc-sm6225`, `NUMSMRG`/`NUMCB`, `handoff_smrs`, `cb0_free=1`, `sACR.CACHE_LOCK` y ausencia de errores XPU/NOC/SMMU sin activar aún GPU ni GMU.
- **Compuerta estricta para Escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`, `BOOT 8f16f94d...`):** empaquetado y validado offline con `&gmu_wrapper` acotado, OPP único `320 MHz / low_svs / 4,376,000 kB/s` y `5/5` firmwares Adreno 610 exclusivamente en el initramfs privado local; **permanece GATED** hasta superar Escalón 1 y auditar sus registros.
- **Sin cambios en pendientes abiertos:** propiedad real de `CB2..CB7` (prohibido reutilizar), calentamiento localizado en borde inferior del LCD (mantener brillo inicial al `30 %`), desarrollo futuro de `OpenTouch-A23` nativo (`0051–0064`), y auditoría de los `4` worktrees pre-OpenTouch (`6.0 GiB`).
- **Cerrado físicamente (`2026-12-13`, PASS):** **Escalón 1 — `E8-DUT-GPU-SMMU-PROBE`** validó `gpucc-sm6225` (`320 MHz` en `gpu_cc_pll0_out_main`) y `adreno_smmu@59a0000` (`NUMSMRG=4`, `NUMCB=5`, `handoff_smrs=0`, `cb0_free=1`, `ID7=0x24`, `sCR0=0x00200406`, `sACR=0x1c`, `sGFSR=0`, `runtime_status=suspended`, `0` errores SMMU/NOC/XPU/TZ), y restauró Stock `4.19.157-perf` (`100 % MATCH` vía KernelSU). **Compuerta hacia Escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`, `BOOT 8f16f94d...`) SUPERADA (`GO`, esperando autorización física expresa, sin recompilar ni crear ramas).** `CB1..CB4` permanecen estrictamente prohibidos; los 3 bancos restantes hasta 8 no existen en el espacio no-seguro (`IDR1.NUMCB=5`).
- **Cerrado físicamente (`2026-12-13`, `GPU-PROBE-PASS`):** **Escalón 2 — `E8-DUT-GPU-PROBE-320MHZ`** logró inicialización completa de Adreno 610 v2 (`0x06010001`) a `320 MHz` con `CB0` Stage-1 aislado (`0` fallos SMMU, `CB1..CB4` intocados), SQE + ZAP + ringbuffers + `gpu-irq` (`hwirq 209`) + `renderD128` y restauración Stock `100 % MATCH` vía KernelSU.
- **Pendientes para `FIRST-RENDER-PASS` (sin parches aún, requiere autorización):**
  1. Incorporar un diagnóstico determinista minimalista en el initramfs (`DRM_IOCTL_MSM_GEM_NEW` + `DRM_IOCTL_MSM_SUBMIT` sobre `/dev/dri/renderD128` con espera de fence y verificación de salida a `320 MHz`, sin benchmarks).
  2. Corregir en parche independiente autorizado `clk_zonda_pll_set_rate()` (`clk-alpha-pll.c:2217`) para omitir el polling `wait_for_pll_enable_lock()` cuando `gpu_cc_pll0` está apagado durante `a6xx_pm_resume -> dev_pm_opp_set_opp()`.


## Actualización Misión 7.40.2 — Pendientes tras preparación offline `FIRST-RENDER` (`2026-12-13`)
- **Pendiente inmediato (bloqueado a autorización expresa):** flasheo único controlado de `E8-DUT-GPU-FIRST-RENDER-320MHZ` (`BOOT f1b83dca...` + `DTBO E3-G 2758b258...`) para ejecutar `gpu_info`, `gpu_probe_submit` (2 pasadas con runtime PM suspend/resume), `gpu_render_visual` (confirmación visual humana + SHA-256 `f183cedb...`), coexistencia con OpenDisplay 90 Hz / `SamsungREF66-v3` / OpenUFS RO y restauración Stock `4.19.157-perf`.
- **Evaluación diferida de `clk_zonda_pll_set_rate()`:** deliberadamente sin parchear en 7.40.2; se observará en hardware si re-dispara warnings durante múltiples submits/runtime PM o si afecta el renderizado.
- **Reservado para misiones futuras (después de `FIRST-RENDER-PASS`):** OPPs `> 320 MHz`, pipeline 3D con shaders / Mesa Freedreno / Vulkan, y migración futura desde `SamsungREF66-v3` a OpenTouch nativo.
- **Cierre Misión 7.40.2 (`2026-12-13`):** **`FIRST-RENDER-PASS`** completado y verificado físicamente en silicio a `320 MHz` (CP/SQE PM4 Type-7 + 100 % GPU-written PRIME scanout `89.919 Hz` + confirmación visual humana + Stock `8/8 MATCH`). Confirmado que `clk_zonda_pll_set_rate()` solo dispara 1 warning puntual en el arranque y `0` durante los envíos/runtime PM. Siguientes metas abiertas: evaluación limpia de `clk_zonda_pll_set_rate()`/`devfreq`, OPPs superiores a `320 MHz`, pipeline 3D con shaders / Mesa Freedreno y migración futura desde `SamsungREF66-v3` a OpenTouch nativo.


## Actualización Misión 7.40.3 — Cierre `FIRST-3D-PASS` y paso a 7.40.4 GPU DVFS (`2026-12-14`)
- **`FIRST-3D-PASS` completado y congelado (`320 MHz`):** OpenGL ES 3.2 (`FD610`, `44.45 FPS`), video H.264 por shader GPU (`30.00 FPS`), Vulkan Turnip (`1.0.296`, `1024/1024`) y Stock `8/8 MATCH`.
- **Siguiente paso inmediato (Misión 7.40.4 — GPU DVFS):** parche mínimo en `clk_zonda_pll_set_rate()` (`if (!clk_hw_is_enabled(hw)) return 0;`), validación progresiva de los 6 OPPs originales de Samsung (`320, 465, 600, 785, 1025, 1114.8 MHz`), luego Misión 7.40.5 (estabilidad sostenida y cierre OpenGPU-A23) y auditoría de compatibilidad Android 17.


---

## Actualización post-OpenGPU-A23 — Pendientes para Android 17 (2026-12-14)

- **Cerrado:** OpenGPU-A23 (`7.40` → `7.40.5`, `DRM/MSM` + `Mesa Freedreno/Turnip` + `DVFS 6/6 OPPs` + estabilidad sostenida) **completado y congelado** (`e8-dut-gpu-dvfs-stable`).
- **Pendientes P0 antes de intentar arranque Android 17** (ver `first-boot/mission-7.40.5/KHAJE_CORE_6_6_ANDROID_17_COMPATIBILITY_AUDIT.md`):
  1. **Kernel `khaje-core-a17.config`:** habilitar `SECURITY_SELINUX=y`, `SECURITY_NETWORK=y`, `F2FS_FS=y`, `EROFS_FS=y`, `EXT4_FS_SECURITY=y`, `BLK_DEV_DM=y`, `DM_VERITY=y`, `DM_CRYPT=y`, `FS_ENCRYPTION=y`, `FS_VERITY=y`, `DMABUF_HEAPS=y` (`SYSTEM`+`CMA`), `PSI=y`, `PM_WAKELOCKS=y`, `PM_AUTOSLEEP=y`, `UCLAMP_TASK=y`, `USERFAULTFD=y`, `NF_TABLES=y`, `ZRAM=y`, `CGROUP_MISC=y`.
  2. **Pila gráfica Android abierta (SIN blobs propietarios KGSL):** compilar `Mesa Freedreno/Turnip (Android Bionic)` + `minigbm_msm` (`IAllocator`/`IMapper` AIDL) + `drm_hwcomposer` (`HWC3` AIDL) + manifiesto VINTF AIDL actualizado.
  3. **Almacenamiento RW y cifrado (`userdata`):** Stock cifra `/data` en `f2fs` con `inlinecrypt` + `dm-default-key` (UFS ICE). No montar `userdata` de Stock hasta validar `QCOM_ICE`/`fscrypt` o usar partición/imagen de laboratorio aislada.
  4. **Mejoras menores opcionales:** corregir en `msm_gpu_devfreq.c` el rounding `ceil` de `msm_devfreq_active()` para OPPs fraccionales (`+97/+98 Hz`) y auditar calentamiento localizado del borde inferior LCD (OpenDisplay/OpenPower).


---

## Actualización Fase A17-1 — Pendientes hacia Android 16/17 (2026-12-14)

- **Cerrado offline en Fase A17-1 (`CI Run 49357078116`, `OFFLINE-GO = GO`, NO flasheado):**
  - Fragmento independiente `arch/arm64/configs/khaje-core-a17.config` (Parche `9201`, `283/283` símbolos resueltos, `267/279` conformidad AOSP `v/6.6 + c/6.12`, `0` regresiones en `69/69` símbolos hardware E8).
  - Auditoría completa ACK `android15-6.6` y preparación de contratos kernel para pila gráfica abierta (`first-boot/mission-a17-1/A17_1_ACK_COMPARISON_AND_SUBSYSTEM_AUDIT.md` y `A17_1_OPEN_GRAPHICS_STACK_PREP.md`).
- **Pendientes ordenados por prioridad para Fases A17-2 / A17-3 / A17-4:**
  1. **Backports ACK `android15-6.6` identificados (12 brechas exactas frente a `v/6.6 + c/6.12`):**
     - **P0 (si hay metadata encryption en `/data`):** portar `drivers/md/dm-default-key.c` (452 líneas en ACK `android15-6.6`; `DM_TARGET_PASSES_CRYPTO` y `blk_crypto_*` ya existen en `6.6.163`; en UFS SM-A235M no se usa `wrappedkey_v0`).
     - **P1 (VINTF / telemetría):** `CONFIG_CPU_FREQ_TIMES`, `CONFIG_UID_SYS_STATS`, `CONFIG_TRACE_GPU_MEM` (prompt Kconfig + trazas), y opcionalmente `DMABUF_HEAPS_PAGE_POOL` / `DEFERRED_FREE`.
     - **P1 (toolchain GKI/VINTF estricto):** `CC_IS_CLANG`, `LD_IS_LLD`, `AS_IS_LLVM`, `CFI_CLANG`, `SHADOW_CALL_STACK` (CI actual usa GCC 13 con `ccache` caliente; no bloquea arranque funcional pero sí VINTF GKI estricto).
     - **P2 (legacy / opcional):** `ASHMEM`, `NETFILTER_XT_MATCH_QUOTA2/_LOG` (Android 14+ usa eBPF), `DM_USER` (no necesario en dispositivo A-only).
  2. **Fase A17-2 (Pila gráfica Android abierta, SIN blobs KGSL):** compilar `Mesa Freedreno/Turnip` para Android Bionic + `minigbm` (`msm.c`, `IAllocator` v2 / `IMapper` v5 AIDL) + `drm_hwcomposer` (`hwc3` `IComposer3` AIDL) + manifiesto VINTF AIDL + `.idc` táctil `NVT-ts-samsungref`.
  3. **Fase A17-3 (`QCOM_ICE` / `SCSI_UFS_CRYPTO` y estrategia `userdata`):** mantener `# CONFIG_SCSI_UFS_CRYPTO is not set` y `# CONFIG_QCOM_ICE is not set` hasta validar físicamente `qcom_scm_ice_available()` / nodo DT `ice`; **nunca montar ni modificar el `userdata` cifrado de Stock**.
  4. **Validación física de regresión (pendiente de autorización expresa):** probar el kernel A17-1 (`Image.gz` `9307bd9d...`) con initramfs diagnóstico (sin modificar `userdata`) para confirmar 0 regresiones en Display 90 Hz / Touch / GPU DVFS / UFS RO antes de pasar a `SurfaceFlinger`.
- **Resultado físico DUT Regression A17-1 (`2026-12-14`):** **`DUT-NO-GO`** — regresión crítica 100 % aislada: `CONFIG_DRM_VGEM=y` en `khaje-core-a17.config` (no requerido por AOSP `v/6.6` ni `c/6.12`) ocupó `/dev/dri/card0` y `/dev/dri/renderD128` (`minor 0`), desplazando `drm/msm` a `minor 1`. Stock `4.19.157-perf` restaurado y verificado **`8/8 MATCH`**.
- **Acción inmediata requerida antes de A17-2 (esperando revisión/autorización):**
  1. Cambiar `CONFIG_DRM_VGEM=y` a `# CONFIG_DRM_VGEM is not set` en `arch/arm64/configs/khaje-core-a17.config` (Parche `9202` o actualización de `9201`), recompilar aprovechando `ccache` (`2.0 GB` caliente en `ci/a235m-e8-mission-7.39.18-ft10`) y re-ejecutar la batería física completa A17-1 DUT Regression (incluyendo `OpenDisplay 90 Hz`, `OpenTouch` real, `OpenGPU` Freedreno 3D + Video + Vulkan, `GPU DVFS` 6 OPPs) hasta obtener **`DUT-GO`**.
  2. Mantener **A17-2 pausado** hasta revisar el informe final y lograr `DUT-GO`.
- **Resuelto y verificado físicamente (`2026-12-14`, `DUT-GO`):** `A17-1-FIX1-NOVGEM` (`Parche 9202`, `# CONFIG_DRM_VGEM is not set`, `6.6.163-00080-g13037a7b9914`) superó el 100 % de la regresión física (`8/8` subsistemas `PASS`: Boot, OpenUSB, OpenDisplay `89.928 Hz` + brillo `actual_brightness`, OpenTouch `10` dedos / `1 995` IRQs, OpenGPU Freedreno ES 3.2 + Video `30 FPS` + Turnip `1024/1024`, GPU DVFS `6/6` OPPs + `112` transiciones, OpenUFS RO `6/6 MATCH`, OpenPower `TSENS 37.8–41.7 °C`, `0` fallos SMMU/PLL/hang, Stock `8/8 EXACT MATCH`).
- **Compuerta hacia Fase A17-2 SUPERADA (`DUT-GO`, esperando autorización explícita del propietario para iniciar A17-2):**
  1. Portar backports ACK `android15-6.6` priorizados (`dm-default-key`, `TRACE_GPU_MEM`, `CPU_FREQ_TIMES`, `UID_SYS_STATS`).
  2. Compilar pila gráfica abierta Android Bionic (**Mesa Freedreno/Turnip + `minigbm_msm` + `drm_hwcomposer` HWC3 AIDL + VINTF AIDL**).
  3. Aplicar como cambio independiente la auditoría de descubrimiento dinámico DRM en herramientas de diagnóstico (`A17_1_DRM_DYNAMIC_DISCOVERY_AUDIT.md`).
- **Cerrado offline en Misión A17-2 (`CI Run 49386472931`, `OFFLINE-GO`, 2026-12-14):**
  - Portados y compilados los 4 backports ACK prioritarios (`DM_DEFAULT_KEY`, `CPU_FREQ_TIMES`, `UID_SYS_STATS`, `TRACE_GPU_MEM`, Parches `9203–9207`), elevando la conformidad contra `compatibility_matrix.202404.xml` de la GSI AOSP 17 QPR2 a **`270/278` (GCC)** y **`275/278` diseñados en la variante Clang/LLVM** (`.github/workflows/a235m-a17-clang-llvm.yml`).
  - Publicado handoff gráfico hacia `OpenAndroid-A23` (`first-boot/mission-a17-2/A17_2_ANDROID_GRAPHICS_HANDOFF.md`) sin duplicar trabajo ni modificar `/mnt/khaje-linux/home/OpenAndroid-A23/`.
- **Pendientes siguientes (esperando revisión de informes y autorización expresa):**
  1. **Variante Clang/LLVM:** registrar/disparar `.github/workflows/a235m-a17-clang-llvm.yml` en `main` para validar compilación real con `clang` + `ld.lld` + `CFI_CLANG` + `SHADOW_CALL_STACK` sin alterar el baseline GCC.
  2. **Validación sintética de `dm-default-key` (laboratorio):** probar `dm-default-key` + `fscrypt` exclusivamente sobre imagen loopback sintética (nunca sobre `userdata` real, manteniendo `QCOM_ICE`/`SCSI_UFS_CRYPTO` desactivados).
  3. **Integración `/vendor` en `OpenAndroid-A23`:** compilación Bionic de Mesa Freedreno/Turnip, `minigbm_msm` (`IAllocator` AIDL + `IMapper5`), `drm_hwcomposer` (`HWC3`), política `SELinux 202404` y manifiesto VINTF `target-level="202404"`.


---

## Actualización Pendientes tras Misión A17-2 DUT Validation (2026-12-14)

- **Cerrado físicamente en silicio (`SM-A235M`):**
  - Regresión completa A17-2 GCC (`6.6.163-00085-gb4005532f5a0`): `8/8` subsistemas **PASS** sin regresiones.
  - `DM_DEFAULT_KEY` + `blk-crypto-fallback` (RAM-only, `v2` `aes-xts-plain64`, rechazo `wrappedkey_v0` y clave inválida): **PASS**.
  - `UID_SYS_STATS` (`uid_cputime`, `uid_io` con `syscfs`, `uid_procstat`): **PASS**.
- **Estado al cierre de la revisión A17-2 (histórico):** `CPU_FREQ_TIMES` y `TRACE_GPU_MEM` quedaban incompletos en el kernel congelado E8. El trabajo de A17-3 preparó un DTS CPUFreq separado y productor DRM/MSM; ver el estado actual y las compuertas pendientes en la sección A17-3 al final de este informe. El DTS congelado no se modifica.


## A17-3 — estado real y pendientes (2026-12-15)

- **Offline implementado:** patches `9208–9213` sobre la serie base `9201–9207`; `git am` de `9201–9213` reproduce `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`. Kernel HEAD `2cf39cf8c`; CI HEAD `04fd343`.
- **CI completado:** GCC `49467366397`, Clang `49467385056` y GCC `devicetree` PASS. Artifacts conservados bajo `first-boot/mission-a17-3/ci-artifacts/`: GCC `1,268/1,268` SHA; Clang `1,254/1,254` SHA; configuración, símbolos, `1,236` módulos y DTB CPUFreq separados verificados. Corrida Clang anterior `49460721237` no se considera artifact completo porque el uploader omitió `.config`; fix `include-hidden-files: true` validado por rerun.
- **CPUFreq DUT:** Stock RO ya se capturó en `first-boot/mission-a17-3/stock-cpufreq-capture.txt`: policy0 (CPUs 0–3) y policy4 (CPUs 4–7), siete frecuencias disponibles por dominio, límites y governors. Sin interfaz segura de LUT no declarar equivalencia de índices/fuentes/multiplicadores/voltajes. Cotejo con candidato y pruebas dinámicas requieren revisión y autorización de flasheo.
- **GPU runtime:** aún por probar handles/contextos, múltiples DRM files, DMA-BUF import/export y sharing entre PIDs, cierre concurrente, snapshots ordenados y cero final contra gpuservice. La métrica global implementada es tamaño virtual por identidad GEM/DMA-BUF, no páginas físicas residentes; wrappers DMA-BUF distintos que aliasen páginas no tienen identidad universal deducible.
- **Próximo gate:** flash del BOOT A17-3 bloqueado por incompatibilidad demostrada: DTBO Stock Entry 1 requiere fixup/símbolo/nodo `bolero`, ausente en el DTB candidato; `fdtoverlay` falla con y sin `dtc -@`, aunque pasa sobre el DTB Stock de control. Los IDs coinciden, pero no bastan. Preparar/revisar un DTB que conserve ese nodo y valide el overlay, más BOOT con hash nuevo; pedir autorización para ese hash. No flashear el autorizado `26f078f4…`, no tocar DTBO/SUPER/userdata ni iniciar pruebas físicas. Stock estaba montando UFS RW; los flags `ro` quedaron denegados por SELinux. No se modificó el dispositivo. No editar OpenAndroid-A23.
- **Restricciones persistentes:** no tocar `userdata` ni `SUPER`; UFS solo lectura; `QCOM_ICE`/`SCSI_UFS_CRYPTO` deshabilitados; candidatos congelados intactos; al final de cualquier prueba autorizada, restaurar Stock y verificar `8/8 EXACT MATCH`.


---

## Actualización Pendientes tras Congelación `a17-3-backports-dut-go` (2026-12-15)

- **Cerrado físicamente en silicio (`SM-A235M`, kernel `6.6.163-00091-gf6b81a358b98`, DTB `628d395e...`):**
  - `4/4` backports ACK validados en hardware real: `DM_DEFAULT_KEY` + `blk-crypto-fallback` (RAM-only `0/65536`), `UID_SYS_STATS` (`syscfs`), `TRACE_GPU_MEM` (`gpu_probe_submit`, `gpu_mem_account_probe` PRIME deduplicado, Freedreno ES 3.2, Turnip Vulkan) y `CPU_FREQ_TIMES` + `qcom-cpufreq-hw` (`=y`, `policy0` + `policy4` `14/14` frecuencias exactas a Stock).
  - Causa raíz de fallo modular (`=m`) y DTB sin `-@` documentada y aislada.
- **Pendiente (no declarado como probado aún):**
  1. **Regresión conjunta completa sobre `a17-3-backports-dut-go` (`42802314...`):** ejecutar en un mismo arranque la batería completa de periféricos (`OpenDisplay` 90 Hz + brillo, `OpenTouch` 10 dedos, `GPU DVFS` 6/6 OPPs, `OpenUFS` RO `6/6 MATCH`, `OpenPower` TSENS y `OpenUSB`) junto con los 4 backports ya validados.
  2. **Validación física de la variante Clang/LLVM (`49467385056`):** si se requiere soporte GKI Clang/LLVM (`CFI_CLANG` + `SHADOW_CALL_STACK`), empaquetar con el DTB `-@` (`628d395e...`) y validar físicamente en `SM-A235M`.
  3. **Sincronizar fix `-@` en workflow principal CI (`ci/a235m-e8-mission-7.39.18-ft10`)** cuando se abra la siguiente ronda de compilación.
  4. **Integración Android 17 con `OpenAndroid-A23`:** construir `/vendor` abierto (`202404`), `Mesa Freedreno/Turnip`, `minigbm_msm`, `drm_hwcomposer`, `fstab` `v2` (sin `wrappedkey_v0`) y estrategia `/data` de laboratorio sin tocar `userdata` Stock.
