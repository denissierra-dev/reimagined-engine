# OPENDISPLAY_OPENPOWER_LCD_CHIN_THERMAL_NOTE — Investigación Térmica Pendiente (Borde Inferior LCD)

- **Fecha de observación:** 2026-12-11 (en Stock `4.19.157-perf`, posterior a la recuperación C11 de Misión 7.39.1)
- **Clasificación:** **Investigación pendiente de OpenDisplay / OpenPower** (sin cambios de voltaje, reguladores ni corriente de retroiluminación en esta misión).

## 1. Observación Reportada por el Propietario y Evidencia Medida

- **Síntoma físico observado al tacto:** calentamiento localizado en el borde inferior delantero de la pantalla ("barbilla" / chin del panel PLS LCD de 6.6"), con fuerte dependencia del nivel de brillo (**alto al ~83 %**, notablemente más frío al **~30 %**).
- **Lecturas en vivo en Stock `4.19.157-perf` (solo lectura vía KernelSU):**
  - `/sys/class/backlight/panel0-backlight/brightness = 255 / 306` (~83 %), `mWakefulness = Awake`
  - `tsens` (SoC): `39.0 °C – 42.8 °C` (`display-usr = 40.1 °C`)
  - `s2mu106` (`chg_temp`): `37.6 °C – 37.8 °C` (USB conectado, `online = 1`)
  - `pm6125-tz`: `37.0 °C`
  - `hl7132` (`dchg_temp`): `35.8 °C` (`online = 0`)
  - `battery` (`batt_temp`): `33.8 °C`
- **Referencia comparativa en Linux 6.6 (`E8-DUT-FT1`):** `brillo = 127 / 255` (50 %), `TSENS = 33.2 °C – 35.5 °C`.

## 2. Hipótesis Físicas a Investigar Futuramente (OpenDisplay / OpenPower)

1. **Concentración térmica de la barra LED de retroiluminación + IC COF (`NT36672C`):** en este panel PLS LCD la tira LED y el COF están pegados detrás del borde inferior del cristal y carecen de un termistor NTC propio; al ~83 % de brillo la potencia disipada se percibe directamente en el vidrio inferior.
2. **Curva de corriente `S2DPS01A01` (`0x66` en `&i2c2`) vs `DCS 0x51` (CABC_PWM):** en futuras misiones de OpenDisplay/OpenPower conviene caracterizar con precisión la tabla de corriente LED por nivel de brillo de Samsung `4.19.157` (solo lectura/auditoría de registros) y el escalado térmico/CABC/SIOP antes de habilitar brillos máximos sostenidos en Linux 6.6.
3. **Contribución secundaria de la sub-placa USB-C / `s2mu106-charger`** cuando el dispositivo está alimentado por cable USB durante pruebas prolongadas.

> **Restricción cumplida:** no se ha modificado ningún voltaje, límite de corriente ni registro de `S2DPS01A01` o `NT36672C` en el parche `0056` ni en `E8-DUT-FT2`.
