# Mapa de Alimentación, PMIC, Reguladores, Dominios y Térmica — SM-A235M (SM6225)

Fuentes primarias:
- `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dts`
- `/home/denissierra/kernel-4.19.157/arch/arm64/boot/dts/samsung/a23/khaje-sec-a23-pm-common.dtsi`
- `/home/denissierra/linux-6.6/arch/arm64/boot/dts/qcom/pm6125.dtsi`

> Restricciones cumplidas: no se inventaron voltajes ni secuencias eléctricas, no se modificó firmware de PMIC y **todas las protecciones térmicas permanecen activas**.

## 1. Arquitectura PMIC y SPMI en SM-A235M

- **Bus SPMI**: `spmi_bus: spmi@1c40000` (`qcom,spmi-pmic-arb`, IRQ MPM 86 -> GIC SPI 183).
- **PMIC activo**: **PM6125 único** (`qcom,pmic-id = <0x2D 0x0 0x0 0x0>`, SPMI USID `0` y `1`).
- **PMICs ausentes/deshabilitados en A23**:
  - `qcom,pm7250b@2` / `@3`: **deshabilitado** (`khaje-sec-a23-pm-common.dtsi` y `a23-running.dts`).
  - `qcom,pm8008@8` / `@9`: **deshabilitado** (`khaje-sec-a23-pm-common.dtsi`).
- **Cargador / MUIC de placa**: Samsung **S2MU106** (`s2mu106_charger` confirmado en `chosen.bootargs`), fuera de SPMI; pendiente como controlador específico de placa.
- **Control de recursos de potencia del SoC**: **RPM sobre GLINK/SMD** (`qcom,rpm-sm6115`, `qcom,glink-rpm`, `rpm_msg_ram@45f0000`, `apcs_glb` ch 0), **NO RPMh**.

## 2. Reguladores PM6125 vía RPM SMD (`sm6225-samsung-a235m.dts`)

Todos los rangos están confirmados directamente en `a23-running.dts`:

| Phandle Khaje Core | Nodo PM6125 | Rango en `a23-running.dts` (uV) | Rango en `sm6225-samsung-a235m.dts` (uV) | Consumidores confirmados en SM-A235M | Estado |
|---|---|---|---|---|---|
| `&vreg_l4a` | `l4` | `720000–1050000` (uso real `880000`) | `880000–1050000` | `usb_hsphy` (`vdda-pll`), `ufs_mem_phy` (`vdda-phy`), `mdss_dsi0_phy` (`vdds`) | [CONFIRMADO] |
| `&vreg_l5a` | `l5` | `1650000–3050000` | `1650000–3050000` | `sdhc_2` (`vqmmc`, 1.8 V / 2.96 V) | [CONFIRMADO] |
| `&vreg_l7a` | `l7` | `1200000–1300000` | `1200000–1300000` | `sdhc_2` (`vdd-io-bias`, 1.256 V) | [CONFIRMADO] |
| `&vreg_l9a` | `l9` | `1504000–2000000` | `1504000–2000000` | **OpenBluetooth** (`vddio`), panel VDDIO | [CONFIRMADO] (propietario único: Khaje Core) |
| `&vreg_l11a` | `l11` | `1700000–1950000` | `1700000–1950000` | `ufs_mem_hc` (`vccq2`, 1.8 V) | [CONFIRMADO] |
| `&vreg_l12a` | `l12` | `1620000–1980000` | `1620000–1980000` | `usb_hsphy` (`vdda18`) | [CONFIRMADO] |
| `&vreg_l15a` | `l15` | `2700000–3544000` | `2700000–3544000` | `usb_hsphy` (`vdda33`) | [CONFIRMADO] |
| `&vreg_l16a` | `l16` | `1700000–1900000` | `1700000–1900000` | **OpenBluetooth** (`vddxo`) | [CONFIRMADO] (propietario único: Khaje Core) |
| `&vreg_l17a` | `l17` | `1220000–1304000` | `1220000–1304000` | **OpenBluetooth** (`vddrf`) | [CONFIRMADO] (propietario único: Khaje Core) |
| `&vreg_l18a` | `l18` | `1100000–1300000` | `1100000–1300000` | `ufs_mem_phy` (`vdda-pll`, 1.232 V), `ufs_mem_hc` (`vddp-ref-clk`), `mdss_dsi0` (`vdda`) | [CONFIRMADO] |
| `&vreg_l22a` | `l22` | `2950000–3300000` | `2950000–3300000` | `sdhc_2` (`vmmc`, 2.96 V) | [CONFIRMADO] |
| `&vreg_l23a` | `l23` | `3200000–3400000` | `3200000–3400000` | **OpenBluetooth** (`vddch0`) | [CONFIRMADO] (propietario único: Khaje Core) |
| `&vreg_l24a` | `l24` | `2700000–3544000` | `2700000–3544000` | `ufs_mem_hc` (`vcc`, 2.95–2.96 V) | [CONFIRMADO] |

> Otros rieles PM6125 presentes en `a23-running.dts` sin consumidor habilitado aún en Nivel 1–3 (`s6`, `s7`, `s8`, `l1`, `l6`, `l8`, `l10`, `l13`, `l14`, `l19`, `l20`, `l21`) no se fuerzan como `always-on` para evitar alterar estados eléctricos gestionados por el bootloader/RPM.

## 3. Dominios de potencia (RPMPD y GDSCs)

- **RPMPD (`qcom,sm6115-rpmpd`)**:
  - `SM6115_VDDCX` (`s3`), `SM6115_VDDMX` (`s5`), `SM6115_VDD_LPI_CX` (`l2`), `SM6115_VDD_LPI_MX` (`l3`), con esquinas `RPM_SMD_LEVEL_MIN_SVS`..`TURBO_NO_CPR`.
- **GDSCs**:
  - GCC: 9 GDSCs (`GCC_CAMSS_TOP_GDSC`, `GCC_UFS_PHY_GDSC`, `GCC_USB30_PRIM_GDSC`, `GCC_VCODEC0_GDSC`, `GCC_VENUS_GDSC`, 4× `HLOS1_VOTE_*_MMU_TBU*_GDSC`).
  - DISPCC: `MDSS_GDSC` en offset `0x1004` (específico SM6225).
  - GPUCC: `GPU_CX_GDSC`, `GPU_GX_GDSC`.

## 4. Estados de inactividad PSCI, Suspensión y Estadísticas RPM

Verificado contra `qcom,lpm-levels` en `a23-running.dts`:
- **Clúster 0 (LITTLE, CPU0–3, `CLUSTER_0_PD` -> `CLUSTER_0_SLEEP_1`)**:
  - `arm,psci-suspend-param = <0x41000043>`, entrada `800 us`, salida `2118 us`, residencia mínima `7376 us`.
- **Clúster 1 (BIG, CPU4–7, `CLUSTER_1_PD` -> `CLUSTER_1_SLEEP_1`)**:
  - `arm,psci-suspend-param = <0x41000043>`, entrada `640 us`, salida `1654 us`, residencia mínima `8094 us`.
- **Dominio padre CCI (`cci_pd` -> `cci_pc`)**:
  - `arm,psci-suspend-param = <0x42000343>`, entrada `10831 us`, salida `4506 us`, residencia mínima `15338 us`.
  - `cci-ret` (`0x42000043`) se omite porque el firmware Khaje responde `INVALID_PARAMETERS` (`-22`).
- **Estadísticas de sueño RPM**:
  - `qcom,rpm-stats` (`0x04690000`, `CONFIG_QCOM_STATS=m`).
  - `qcom,rpm-master-stats` (`0x045f0150` paso `0x1000` para `APSS`, `MPSS`, `ADSP`, `CDSP`, `TZ`, `CONFIG_QCOM_RPM_MASTER_STATS=m`).
- **Botones de encendido y teclas**:
  - `pon_pwrkey` (`KEY_POWER`, PM6125 PON `0x800`), `pon_resin` (`KEY_VOLUMEDOWN`), `gpio-keys` (`KEY_VOLUMEUP` en `pm6125_gpios` pin 5 `GPIO_ACTIVE_LOW`, confirmado en `a23-running.dts`).

## 5. Protección térmica (activa y obligatoria)

- **TSENS0 (`0x04411000` / `0x04410000`)**: 16 sensores internos (`mapss`, `cdsp-hvx`, `wlan`, `camera`, `video`, `modem0/1`, `cpu4..7`, `cpu45`, `cpu67`, `cpu0123`, `display`, `gpu`), IRQ uplow vía MPM 2 -> SPI 275 e IRQ crítico directo en GIC SPI 190.
- **Refrigeración pasiva CPU (`sm6225.dtsi`)**: `#cooling-cells = <2>` en `&CPU0` y `&CPU4`; puntos de disparo pasivo a **95 °C** (`hysteresis = 2000 mC`) con `cooling-maps` en las 7 zonas de CPU (`cpu4`, `cpu5`, `cpu6`, `cpu7`, `cpu45`, `cpu67`, `cpu0123`).
- **Térmica PMIC PM6125 (`pm6125.dtsi`)**: `pm6125-thermal` (`95 °C` passive, `115 °C` hot, `145 °C` critical) + `CONFIG_QCOM_SPMI_TEMP_ALARM=y` + `CONFIG_QCOM_SPMI_ADC5=y`.
