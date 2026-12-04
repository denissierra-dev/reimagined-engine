# Pendientes y Bloqueos — Khaje Core (SM6225 / SM-A235M)

## 1. Validación offline pendiente / bloqueos del entorno local

| Ítem | Estado / Bloqueo exacto | Mitigación o acción futura |
|---|---|---|
| `dt-schema` (`make dtbs_check`) | **No ejecutable localmente**: `dt-validate` no está instalado en el sistema y la instalación vía pip falla al compilar `pylibfdt` por ausencia de `Python.h` (`python3-devel`), mismo bloqueo documentado por OpenBluetooth. | Instalar `python3-devel` + `dtschema` (o ejecutar en CI con `dt-validate`) y añadir bindings YAML formales para `qcom,sm6225-{gcc,dispcc,gpucc}`, `qcom,rpmcc-sm6225`, `qcom,sm6225-qmp-ufs-phy` y `samsung,a235m`. |
| Módulos completos fuera de Khaje Core | Se priorizó el enlace completo de `Image`, `sm6225-samsung-a235m.dtb` y módulos Khaje Core (`dispcc-sm6225.ko`, `gpucc-sm6225.ko`). | Ejecutar `make modules` completo cuando se prepare el paquete initramfs/rootfs de prueba física. |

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
