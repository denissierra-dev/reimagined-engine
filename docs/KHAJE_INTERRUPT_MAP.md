# Mapa de Interrupciones — SM6225 (Khaje) en SM-A235M

Fuentes primarias:
- `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dts`
- `/home/denissierra/kernel-4.19.157/drivers/irqchip/qcom-mpm-khaje.c`
- `/home/denissierra/linux-6.6/arch/arm64/boot/dts/qcom/sm6115.dtsi`
- `/home/denissierra/KhajeCore-A23/worktrees/linux-6.6/arch/arm64/boot/dts/qcom/sm6225.dtsi`

## 1. Controladores de interrupciones jerárquicos

1. **GICv3 (`intc@0f200000`)**: controlador raíz (`GICD` `0x0f200000/0x10000`, `GICR` `0x0f300000/0x100000`, stride `0x20000`, maintenance PPI 9).
2. **MPM (`mpm`, vMPM en `0x045f01b8`)**: controlador de despertar durante colapso de APSS (`qcom,mpm`, 96 pines, IRQ hacia GIC `GIC_SPI 197 IRQ_TYPE_EDGE_RISING`, mailbox `&apcs_glb 1`).
3. **TLMM (`tlmm@00500000`)**: controlador de interrupciones GPIO (113 GPIOs + `ufs_reset`, resumen en `GIC_SPI 227 IRQ_TYPE_LEVEL_HIGH`).
4. **SPMI PMIC Arbiter (`spmi_bus@01c40000`)**: multiplexa interrupciones de periféricos PM6125 (`pon`, `rtc`, `temp-alarm`, `pm6125_gpios`) hacia MPM pin 86 (`GIC_SPI 183`).
5. **SMP2P (`adsp_smp2p_in`, `cdsp_smp2p_in`, `modem_smp2p_in`)**: controladores de interrupciones virtuales inter-procesador para remoteprocs.
6. **MDSS (`mdss@05e00000`)**: controlador hijo para sub-bloques DPU/DSI sobre `GIC_SPI 186`.

## 2. Mapeo MPM -> GIC SPI de SM6225 (verificado en `qcom-mpm-khaje.c`)

En `~/kernel-4.19.157/drivers/irqchip/qcom-mpm-khaje.c`, los números GIC incluyen el desplazamiento `+32` de SGI/PPI (`hwirq = SPI + 32`):

| Pin MPM | Valor 4.19 (`qcom-mpm-khaje.c`) | GIC SPI (`hwirq - 32`) | Línea en `sm6225.dtsi` | Dispositivo / Función | Estado |
|---|---|---|---|---|---|
| `2` | `222` (ver nota) | `275` (`0x113` en `a23-running.dts` uplow) / `190` (`0xbe` critical) | `<2 275>` | TSENS0 `uplow` (ver nota abajo) | [CONFIRMADO en `aupad-linux` hw] |
| `5` | `328` | `296` | `<5 296>` | `lpass_irq_out_sdc` (SoundWire master) | [CONFIRMADO] |
| `12` | `454` | `422` (`0x1a6`) | `<12 422>` | `DWC3 ss_phy_irq` (`b3_lfps_rxterm_irq`) | [CONFIRMADO] |
| `24` | `111` | `79` | `<24 79>` | `bi_px_lpi_1_aoss_mx` (SoundWire wake) | [CONFIRMADO] |
| `86` | `215` | `183` (`0xb7`) | `<86 183>` | `SPMI periph_irq` (PM6125 PON/RTC/temp) | [CONFIRMADO] |
| `90` | `220` | `188` (`0xbc`) | `<90 188>` | `USB HS PHY DM` (`eud_p0_dmse_int_mx`) | [CONFIRMADO] (corregido frente a `260` de qcm2290) |
| `91` | `216` | `184` (`0xb8`) | `<91 184>` | `USB HS PHY DP` (`eud_p0_dpse_int_mx`) | [CONFIRMADO] (añadido desde `qcom-mpm-khaje.c`) |

> Nota sobre Pin MPM 2: `qcom-mpm-khaje.c` lista `{2, 222}` (`222 - 32 = 190`, `tsens-critical`), mientras `sm6115.dtsi`/`qcm2290.dtsi` y `aupad-linux` (probado en hardware SM6225) mapean Pin 2 a SPI `275` (`tsens0` `uplow`) dejando `critical` (SPI `190`) directo en el GIC. Validar comportamiento de interrupción térmica en suspensión durante pruebas físicas futuras.

## 3. Tabla de interrupciones GIC principales (confirmadas en `a23-running.dts` y `sm6225.dtsi`)

| Tipo | Número (dec / hex) | Disparo | Propietario | Estado |
|---|---|---|---|---|
| PPI | `9` (`0x09`) | `LEVEL_HIGH` | GICv3 maintenance | [CONFIRMADO] |
| PPI | `13, 14, 11, 10` (4.19: `1, 2, 3, 0`) | `LEVEL_LOW` | ARMv8 Arch Timer | [CONFIRMADO] |
| SPI | `3`, `4` (`0x03`, `0x04`) | `EDGE_RISING`, `LEVEL_HIGH` | Watchdog APSS (`qcom_wdt` bark / bite) | [CONFIRMADO] |
| SPI | `81` (`0x51`), `88..151` (`0x58..0x97`) | `LEVEL_HIGH` | `apps_smmu` (1 global + 64 bancos de contexto) | [CONFIRMADO] |
| SPI | `177` (`0xb1`) | `LEVEL_HIGH` | Adreno 610 GPU (`kgsl_3d0_irq`) | [CONFIRMADO] |
| SPI | `183` (`0xb7`) | `LEVEL_HIGH` (vía MPM 86) | SPMI PMIC Arbiter (`periph_irq`) | [CONFIRMADO] |
| SPI | `184`, `188` (`0xb8`, `0xbc`) | `EDGE_RISING` | USB HS PHY DP / DM wake | [CONFIRMADO] |
| SPI | `186` (`0xba`) | `LEVEL_HIGH` | MDSS / DPU | [CONFIRMADO] |
| SPI | `190` (`0xbe`) | `LEVEL_HIGH` | TSENS0 `critical` | [CONFIRMADO] |
| SPI | `194` (`0xc2`) | `EDGE_RISING` | GLINK RPM | [CONFIRMADO] |
| SPI | `197` (`0xc5`) | `EDGE_RISING` | MPM wakeup | [CONFIRMADO] |
| SPI | `227` (`0xe3`) | `LEVEL_HIGH` | TLMM GPIO summary | [CONFIRMADO] |
| SPI | `255` (`0xff`) | `LEVEL_HIGH` | DWC3 core | [CONFIRMADO] |
| SPI | `257`, `259` (`0x101`, `0x103`) | `LEVEL_HIGH` | IPA / GSI | [CONFIRMADO] |
| SPI | `263` (`0x107`) | `EDGE_RISING` | SMP2P CDSP | [CONFIRMADO] |
| SPI | `275` (`0x113`) | `LEVEL_HIGH` (vía MPM 2) | TSENS0 `uplow` | [CONFIRMADO] |
| SPI | `279` (`0x117`) | `EDGE_RISING` | SMP2P ADSP | [CONFIRMADO] |
| SPI | `282` (`0x11a`) | `EDGE_RISING` | ADSP watchdog | [CONFIRMADO] |
| SPI | `302` (`0x12e`) | `LEVEL_HIGH` | USB `pwr_event_irq` | [CONFIRMADO] |
| SPI | `307` (`0x133`) | `EDGE_RISING` | MPSS (módem) watchdog | [CONFIRMADO] |
| SPI | `327` (`0x147`) | `LEVEL_HIGH` | QUPv3 SE0 (`i2c0`/`spi0`) | [CONFIRMADO] |
| SPI | `328` (`0x148`) | `LEVEL_HIGH` | QUPv3 SE1 (`i2c1`/`spi1`) | [CONFIRMADO] |
| SPI | `329` (`0x149`) | `LEVEL_HIGH` | QUPv3 SE2 (`i2c2`/`spi2`) | [CONFIRMADO] |
| SPI | `330` (`0x14a`) | `LEVEL_HIGH` | QUPv3 SE3 (**`uart3` OpenBluetooth** / `i2c3` / `spi3`) | [CONFIRMADO] |
| SPI | `331` (`0x14b`) | `LEVEL_HIGH` | QUPv3 SE4 (`uart4` consola / `i2c4` / `spi4`) | [CONFIRMADO] |
| SPI | `332` (`0x14c`) | `LEVEL_HIGH` | QUPv3 SE5 (`i2c5`/`spi5`) | [CONFIRMADO] |
| SPI | `335..344` (`0x14f..0x158`) | `LEVEL_HIGH` | `gpi_dma0` (10 canales GPII) | [CONFIRMADO] |
| SPI | `350`, `353` (`0x15e`, `0x161`) | `LEVEL_HIGH` | `sdhc_2` (`hc_irq`, `pwr_irq`) | [CONFIRMADO] |
| SPI | `356` (`0x164`) | `LEVEL_HIGH` | `ufs_mem_hc` | [CONFIRMADO] |
| SPI | `422` (`0x1a6`) | `LEVEL_HIGH` | USB `ss_phy_irq` (MPM 12) | [CONFIRMADO] |
