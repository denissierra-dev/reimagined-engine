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
