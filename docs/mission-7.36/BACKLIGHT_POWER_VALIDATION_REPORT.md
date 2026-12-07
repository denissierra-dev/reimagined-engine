# Validación de Alimentación Display (D2) y Backlight `S2DPS01A01` (D5) — Misión 7.36

---

## 1. Resolución definitiva D5: `i2c-35` (4.19) == `&i2c2` (`4a88000.i2c`, 6.6)

Capturado directamente en el dispositivo vivo (`audit/stock_419_i2c_and_splash.txt`):

```text
/sys/bus/i2c/devices/35-0066 -> ../../../devices/platform/soc/4a88000.i2c/i2c-35/35-0066
controller: Geni-I2C (qcom,i2c-geni), reg = 0x04a88000 (0x4000)
pinctrl-0: qupv3_se2_i2c_active -> pins = "gpio6", "gpio7", function = "qup2"
```

En Linux `6.6.163` (`arch/arm64/boot/dts/qcom/sm6115.dtsi:626,1156`):
- `&i2c2`: `i2c@4a88000`, `reg = <0x0 0x04a88000 0x0 0x4000>`, `pinctrl-0 = <&qup_i2c2_default>` (`pins = "gpio6", "gpio7"`, `function = "qup2"`).
- **Conclusión D5:** Queda **demostrado físicamente** que el bus lógico downstream `i2c-35` corresponde al controlador hardware **QUPv3 SE2 (`4a88000.i2c` == `&i2c2`)**, con los mismos pines TLMM (`gpio6`/`gpio7`, `qup2`) y dirección I²C **`0x66`**.
- **Secuencia I²C `S2DPS01A01`:** Los `13` pares registro/valor en `drivers/video/backlight/s2dps01a01.c:15-20` coinciden **13/13 byte a byte** con los registrados en vivo en el `dmesg` de Samsung `4.19.157` (`1c:13, 1d:cf, 1e:70, 1f:0a, 21:0f, 22:60, 23:00, 24:01, 25:01, 26:02, 11:df, 20:01, 24:00`).
- **Límite conocido:** `s2dps01a01.c` actúa como compuerta ON/OFF + modo PWM (`max_brightness = 0xff`), mientras el control fino de brillo en 4.19 (`max_brightness = 306`) se realiza mediante comandos DCS/PWM del panel. Esto es suficiente para iluminación inicial DRM/KMS en modo de validación.

---

## 2. Alimentación MDSS / DSI / Panel (D2) y convivencia con OpenUFS

| Consumidor | Propiedad DT (6.6) | Fuente física (`running.dts`) | Voltaje / GPIO | ¿Compartido con OpenUFS? |
|---|---|---|---|---|
| `&mdss` | `power-domains = <&dispcc SM6225_MDSS_GDSC>` | `mdss_core_gdsc` (`0x5f01004`, `HW_CTRL`) | GDSC interno | No |
| `&mdp` / `&mdss_dsi0` | `power-domains = <&rpmpd SM6115_VDDCX>` | `VDD_CX_LEVEL` (`S3A`) | RPMPD corners | Compartido vía RPMPD (estándar SoC) |
| `&mdss_dsi0` | `vdda-supply = <&vreg_l18a>` | `PM6125 L18A` (`1.232 V`, `21.8 mA`) | `1.10–1.30 V` | **Sí** (`ufs_mem_phy` `vdda-pll-supply`) |
| `&mdss_dsi0_phy` | `vdds-supply = <&vreg_l4a>` | `PM6125 L4A` (`0.880 V`, `36 mA`) | `0.88–1.05 V` | **Sí** (`ufs_mem_phy` `vdda-phy-supply`) |
| `panel@0` (`vddi`) | `vddi-supply = <&lcd_vddi>` | `fixed_regulator@0` (`tlmm 47`) | `enable-active-high`, `regulator-boot-on` | No |
| `panel@0` (`vsp`) | `vsp-supply = <&lcd_vsp>` | `fixed_regulator@1` (`tlmm 48`) | `enable-active-high`, `regulator-boot-on` | No |
| `panel@0` (`vsn`) | `vsn-supply = <&lcd_vsn>` | `fixed_regulator@2` (`tlmm 49`) | `enable-active-high`, `regulator-boot-on` | No |
| `panel@0` (`reset`) | `reset-gpios = <&tlmm 24 GPIO_ACTIVE_HIGH>` | `fixed_regulator@3` (`tlmm 24`) | Secuencia `1ms/1ms/10ms` | No |

### Auditoría de convivencia con OpenUFS (Parche `0041`)
- Con el parche `0041` (`E8-U5-RO`), `ufs_mem_phy` mantiene `vreg_l4a` y `vreg_l18a` habilitados durante `UIC_LINK_HIBERN8_STATE`.
- En Linux, `regulator_enable()`/`regulator_disable()` usa conteo de referencias por consumidor (`use_count`). Al compartir `vreg_l4a` y `vreg_l18a` entre `ufs_mem_phy` y `mdss_dsi0`/`mdss_dsi0_phy`:
  - Cuando OpenDisplay suspende la pantalla, el `use_count` decrementa sin apagar los rieles mientras OpenUFS siga activo (y viceversa).
  - Los rangos de `vreg_l4a` (`880–1050 mV`) y `vreg_l18a` (`1100–1300 mV`) en `sm6225-samsung-a235m.dts` cubren los voltajes de ambos subsistemas sin conflicto.
- **Validación física pendiente:** Confirmar en `E8-DU` que encender/apagar DSI0 no perturba las transiciones Hibern8 de OpenUFS.
