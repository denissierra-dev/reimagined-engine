# Limitaciones Conocidas y Bloqueos Pendientes — Generación E8 (Misión 7.29)

1. **OpenDisplay (`DISPLAY-ENABLE-GO: NO-GO` — bloqueos vinculantes sin cerrar):**
   - **Power-domain externo de MDSS/DPU/DSI:** `dispcc-sm6225.c` no expone GDSC (fiel a 4.19); el mapeo exacto de RPMPD para `mdss` en Linux 6.6 no está demostrado.
   - **Catálogo DPU 6.10.0 (`dpu_6_10_sm6225.h`):** Offsets y longitudes provienen de 4.19, pero máscaras compartidas, VBIF e IRQs siguen marcados como inferidos hasta validación física.
   - **SMMU/ICC Display:** `running.dts:16192` confirma `smmu_sde_unsec` en `<&apps_smmu 0x420 0x2>` y rutas `mdss_sde` (`MASTER_MDP_PORT0 -> SLAVE_EBI_CH0`) / `mdss_reg` (`MASTER_AMPSS_M0 -> SLAVE_DISPLAY_CFG`), pero aún no se ha validado el enlace real ni la transición `continuous-splash (0x5c000000)` → DRM.
   - **Backlight S2DPS01A01 (`0x66`):** El DT 6.6 lo ubica en `&i2c2`, pendiente de contrastar contra el bus físico 35 del stock 4.19 (posible I²C software/GPIO o distinto SE QUPv3).
   - **Modo 60 Hz:** Sin temporización completa demostrada; solo `90 Hz` está permitido.

2. **OpenUFS (`UFS-ENABLE-GO: CONDITIONAL-GO` solo lectura):**
   - **SMMU/DMA UFS en Linux 6.6:** Stock 4.19 no declara `iommus` en `ufshc@4804000`, por lo que `E8-U` elimina el SID `0x100` heredado de SM6115. No se puede afirmar que DMA funcionará sin observar el probe real y `arm-smmu` en `dmesg`.
   - **ICE / Cifrado inline:** `CONFIG_SCSI_UFS_CRYPTO` y `CONFIG_BLK_INLINE_ENCRYPTION` permanecen deshabilitados hasta auditar versión ICE, fuses y SCM/TrustZone en SM6225.
   - **Seguridad de datos:** Prohibido cualquier montaje r/w, escritura, formateo o `blkdiscard` en pruebas iniciales.

3. **OpenPower P3:**
   - `s2mu106.ko`, `s2mu106-power.ko`, `hl7132.ko` y `openpower-a23-aux.ko` son **capas de identidad/boundary** compiladas como módulos (`=m`) y **no controladores funcionales**; no escriben registros ni gestionan carga, fuel gauge, USB-PD/PPS 25 W, MUIC ni OTG.
   - `spmi_bus` y termistores PM6125 (`Stage T2`) y `cpufreq_hw` (`Stage T3`) permanecen diferidos.

4. **OpenUSB:**
   - Dual-ACM está validado 60 min (`E7-TI`), pero `openusb-adb.sh` / FunctionFS + `adbd` autenticado y attach/VBUS USB-C (`S2MU106` I²C `34-003c`) siguen sin prueba física en 6.6.

5. **OpenModem y OpenBluetooth:**
   - `remoteproc_mpss` permanece `disabled` (compatibilidad PAS SM6225 no demostrada).
   - `ipa.ko` compila, pero carece de tabla `ipa_data` para SM6225 (IPA v4.2) y de nodo DT; RMNET/ModemManager no tendrán plano de datos todavía.
   - `uart3` y nodo Bluetooth (`qcom,wcn3990-bt` provisional) permanecen `disabled` a falta de ID ROM físico, firmware/NVM y función eléctrica de GPIO87.

6. **`dtbs_check` (28 diagnósticos `from schema`):**
   - Documentados transparentemente en [`E8_BUILD_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_BUILD_REPORT.md); requieren actualización de bindings upstream 6.6 para `qcom,rpmcc-sm6225`, `qcom,sm6225-mdss`/`dpu`, `cfg_ahb` en USB PHY y `qref` en QMP UFS PHY.
