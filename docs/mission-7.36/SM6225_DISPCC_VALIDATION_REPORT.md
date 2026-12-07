# Validación del Display Clock Controller SM6225 (`dispcc-sm6225`) — Misión 7.36 (D1)

- **Archivos auditados:**
  - `drivers/clk/qcom/dispcc-sm6225.c`
  - `include/dt-bindings/clock/qcom,sm6225-dispcc.h`
  - `arch/arm64/boot/dts/qcom/sm6225.dtsi`
- **Referencia hardware:** `backup-live-2026-12-04/running.dts` (`clock-controller@5f00000` y `mdss_core_gdsc`)

---

## 1. Contraste de IDs de relojes SM6225 vs SM6115

En `include/dt-bindings/clock/qcom,sm6225-dispcc.h`, los IDs numéricos de SM6225 difieren en `1` respecto a `qcom,sm6115-dispcc.h` (porque SM6115 reserva ID `1` para `DISP_CC_PLL0_OUT_MAIN`, mientras que `dispcc-khaje.c` asigna `1` a `DISP_CC_MDSS_AHB_CLK`).

Por ello, `sm6225.dtsi` usa exclusivamente los macros prefijados `SM6225_DISP_CC_*` sobre `&mdss`, `&mdp`, `&mdss_dsi0` y `&mdss_dsi0_phy`, verificados 1:1 contra `running.dts`:

| Reloj | ID en `running.dts` (`phandle 0xb8`) | Macro en `sm6225.dtsi` | Coincidencia |
|---|---:|---|---|
| `DISP_CC_MDSS_AHB_CLK` | `0x01` (`1`) | `SM6225_DISP_CC_MDSS_AHB_CLK` (`1`) | **EXACTA** |
| `DISP_CC_MDSS_BYTE0_CLK` | `0x03` (`3`) | `SM6225_DISP_CC_MDSS_BYTE0_CLK` (`3`) | **EXACTA** |
| `DISP_CC_MDSS_BYTE0_CLK_SRC` | `0x04` (`4`) | `SM6225_DISP_CC_MDSS_BYTE0_CLK_SRC` (`4`) | **EXACTA** |
| `DISP_CC_MDSS_BYTE0_INTF_CLK` | `0x06` (`6`) | `SM6225_DISP_CC_MDSS_BYTE0_INTF_CLK` (`6`) | **EXACTA** |
| `DISP_CC_MDSS_ESC0_CLK` | `0x07` (`7`) | `SM6225_DISP_CC_MDSS_ESC0_CLK` (`7`) | **EXACTA** |
| `DISP_CC_MDSS_MDP_CLK` | `0x09` (`9`) | `SM6225_DISP_CC_MDSS_MDP_CLK` (`9`) | **EXACTA** |
| `DISP_CC_MDSS_MDP_LUT_CLK` | `0x0b` (`11`) | `SM6225_DISP_CC_MDSS_MDP_LUT_CLK` (`11`) | **EXACTA** |
| `DISP_CC_MDSS_PCLK0_CLK` | `0x0d` (`13`) | `SM6225_DISP_CC_MDSS_PCLK0_CLK` (`13`) | **EXACTA** |
| `DISP_CC_MDSS_PCLK0_CLK_SRC` | `0x0e` (`14`) | `SM6225_DISP_CC_MDSS_PCLK0_CLK_SRC` (`14`) | **EXACTA** |
| `DISP_CC_MDSS_ROT_CLK` | `0x0f` (`15`) | `SM6225_DISP_CC_MDSS_ROT_CLK` (`15`) | **EXACTA** |
| `DISP_CC_MDSS_VSYNC_CLK` | `0x13` (`19`) | `SM6225_DISP_CC_MDSS_VSYNC_CLK` (`19`) | **EXACTA** |

---

## 2. Hallazgo crítico D1: `MDSS_GDSC` en offset `0x1004` (NO `0x3000`)

En `running.dts` (phandle `0xe4`, `sde-vdd-supply` de `qcom,mdss_mdp`):
```dts
mdss_core_gdsc: qcom,gdsc@5f03000 {
    compatible = "qcom,gdsc";
    reg = <0x5f01004 0x04>;
    regulator-name = "mdss_core_gdsc";
    qcom,support-hw-trigger;
};
```
- **Confirmado:** A pesar del nombre heredado `@5f03000`, la dirección física real del registro GDSCR es **`0x5f01004`**, es decir, **offset `0x1004`** dentro de `dispcc@5f00000` (a diferencia de SM6115 donde `gdscr = 0x3000`).
- **Parche `0042` (`53f60e7dd`):** Se añade `mdss_gdsc` (`gdscr = 0x1004`, `pwrsts = PWRSTS_OFF_ON`, `flags = HW_CTRL | RETAIN_FF_ENABLE`) a `dispcc-sm6225.c`, se define `SM6225_MDSS_GDSC = 0`, se conserva `#power-domain-cells = <1>` en `&dispcc`, y se asigna `power-domains = <&dispcc SM6225_MDSS_GDSC>` en `&mdss`.
- **Resets:** `dispcc-sm6225.c` no inventa resets; `#reset-cells` permanece eliminado en `&dispcc` hasta que exista evidencia de hardware que los requiera.
- **Kconfig:** Promovido `CONFIG_SM_DISPCC_6225=y` para arranque sin `modprobe`.

---

## 3. Frecuencias OPP de MDP

Verificadas en `sm6225.dtsi` (`&mdp_opp_table`): `200`, `300`, `383`, `470` y `560 MHz` (`0x11e1a300 = 300 MHz` inicial y `0x2160ec00 = 560 MHz` máximo en `running.dts`), mapeadas sobre `rpmpd` (`low_svs` → `turbo`).
