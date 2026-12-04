# Mapa de Clocks, PLLs, Resets y GDSCs — SM6225 (Khaje)

Fuentes primarias:
- `/home/denissierra/kernel-4.19.157/drivers/clk/qcom/{gcc,dispcc,gpucc}-khaje.c`
- `/home/denissierra/kernel-4.19.157/include/dt-bindings/clock/qcom,{gcc,dispcc,gpucc}-khaje.h`
- `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dts`
- `/home/denissierra/KhajeCore-A23/worktrees/linux-6.6/drivers/clk/qcom/{gcc,dispcc,gpucc}-sm6225.c`

## 1. Relojes raíz de placa (`sm6225-samsung-a235m.dts`)

| Reloj | Nodo DT | Frecuencia | Fuente | Estado |
|---|---|---|---|---|
| Oscilador TCXO | `&xo_board` | `19200000` Hz (19.2 MHz) | `a23-running.dts` (`0x124f800`), `aupad-linux` | [CONFIRMADO] |
| Reloj de sueño | `&sleep_clk` | `32764` Hz | `sm6115` / `aupad-linux` | [CONFIRMADO] |

> Sin configurar `&xo_board` y `&sleep_clk` en el DTS de placa, `sm6115.dtsi` deja sus frecuencias vacías y todos los relojes derivados de XO y `cpufreq-hw` fallan al leer tasa `0`.

## 2. Controlador Global de Clocks — GCC (`0x01400000`, `qcom,sm6225-gcc`)

Driver implementado: `drivers/clk/qcom/gcc-sm6225.c` (`CONFIG_SM_GCC_6225=y`), generado desde el árbol local GPL-2.0 `~/kernel-4.19.157/drivers/clk/qcom/gcc-khaje.c` + `gcc-sm6115.c` (Linux 6.6) y adaptado a `qcom_cc_really_probe(pdev, ...)`.

### 2.1 PLLs de GCC en SM6225 (diferencia clave frente a SM6115)

A diferencia de SM6115 (PLLs Spark/Brammo), Khaje emplea PLLs **Lucid** y **Zonda**:
- **PLLs Lucid**: `gpll0`, `gpll0_out_even`, `gpll0_out_aux2`, `gpll1`, `gpll3`, `gpll3_out_even`, `gpll4`, `gpll5`, `gpll6`, `gpll6_out_even`, `gpll7`, `gpll8`, `gpll8_out_even`, `gpll10`, `gpll11`.
- **PLL Zonda**: `gpll9`.
- **Configuración en `gcc_sm6225_probe()`**:
  - Mantiene activos `0x17028` (`gcc_camera_xo`), `0x2b004` (`gcc_cpuss_gnoc`), `0x1702c` (`gcc_disp_xo`) y `0x36004` (`gcc_gpu_cfg_ahb`).
  - Registra DFS RCGs mediante `qcom_cc_register_rcg_dfs()` para QUPv3 SE0..SE5.
  - Configura `gpll8`, `gpll10`, `gpll11` con `clk_lucid_pll_configure()` y `gpll9` con `clk_zonda_pll_configure()`.
- **Corrección crítica en `clk-alpha-pll.c`**:
  - `clk_trion_pll_configure()` honra ahora `SUPPORTS_FSM_LEGACY_MODE` (`PLL_FSM_LEGACY_MODE`, `BIT(24)`), indispensable para que **`gpll10`** enganche en SM6225.
  - `clk_zonda_pll_set_rate()` y `clk_zonda_pll_recalc_rate()` ajustan `L` y calculan correctamente el alfa negativo con bit 15 (`BIT(alpha_width - 1)`) activo.

### 2.2 IDs de relojes, resets y GDSCs añadidos en `include/dt-bindings/clock/qcom,gcc-sm6115.h`

- **Relojes adicionales SM6225 (167..175)**:
  - `167`: `GCC_UFS_PHY_RX_SYMBOL_1_CLK` (2.º carril RX de UFS en SM6225)
  - `168`: `GCC_DISP_SLEEP_CLK`
  - `169`: `GCC_USB3_PRIM_PHY_PIPE_CLK_SRC`
  - `170`: `GPLL0_OUT_EVEN`
  - `171`: `GPLL1`
  - `172`: `GPLL3_OUT_EVEN`
  - `173`: `GPLL5`
  - `174`: `GPLL6_OUT_EVEN`
  - `175`: `GPLL8_OUT_EVEN`
- **Tasa específica verificada del árbol Samsung 4.19 (`gcc-khaje.c`)**:
  - `ftbl_gcc_sdcc2_apps_clk_src` conserva `F(300000, P_BI_TCXO, 32, 1, 2)` coincidiendo con `qcom,clk-rates = <0x493e0 ...>` en `a23-running.dts`.
- **Resets GCC (0..12)**:
  - `0..11`: heredados de SM6115 (`GCC_QUSB2PHY_PRIM_BCR`, `GCC_UFS_PHY_BCR`, `GCC_USB30_PRIM_BCR`, `GCC_SDCC1_BCR`, `GCC_SDCC2_BCR`, etc.).
  - `12`: `GCC_USB3_DP_PHY_PRIM_BCR` (añadido para SM6225).
- **GDSCs GCC (0..8)**: `GCC_CAMSS_TOP_GDSC`, `GCC_UFS_PHY_GDSC`, `GCC_USB30_PRIM_GDSC`, `GCC_VCODEC0_GDSC`, `GCC_VENUS_GDSC`, `HLOS1_VOTE_TURING_MMU_TBU{0,1}_GDSC`, `HLOS1_VOTE_MM_SNOC_MMU_TBU_{RT,NRT}_GDSC` (direcciones confirmadas contra `a23-running.dts`).

## 3. Controlador de Clocks de Pantalla — DISPCC (`0x05f00000`, `qcom,sm6225-dispcc`)

Driver implementado: `drivers/clk/qcom/dispcc-sm6225.c` (`CONFIG_SM_DISPCC_6225=m`).
Verificación 1:1 contra `~/kernel-4.19.157/drivers/clk/qcom/dispcc-khaje.c`: **32/32 registros idénticos** y **13/13 entradas `freq_tbl` idénticas**.
- **PLL**: `disp_cc_pll0` (Lucid).
- **Diferencia crítica respecto a SM6115**:
  - `mdss_gdsc` en offset **`0x1004`** (en SM6115 es `0x3000`; en `a23-running.dts` el nombre del nodo dice `gdsc@5f03000` pero su `reg` físico es `0x5f01004`).
  - Reset `DISP_CC_MDSS_CORE_BCR` en offset **`0x1000`** (en SM6115 es `0x2000`).
- **Relojes adicionales (`qcom,sm6115-dispcc.h`)**: `DISP_CC_MDSS_RSCC_AHB_CLK` (`22`), `DISP_CC_MDSS_RSCC_VSYNC_CLK` (`23`), reset `DISP_CC_MDSS_CORE_BCR` (`0`).
- **Tasas MDP (`&mdp_opp_table`)**: `200`, `300`, `383`, `470`, `560` MHz (esquinas `LOW_SVS` -> `TURBO`).
- **`&mdss`**: añade `DISP_CC_MDSS_AHB_CLK` para evitar lecturas nulas de `HW_VERSION` tras ciclos de energía.

## 4. Controlador de Clocks de GPU — GPUCC (`0x05990000`, `qcom,sm6225-gpucc`)

Driver implementado: `drivers/clk/qcom/gpucc-sm6225.c` (`CONFIG_SM_GPUCC_6225=m`).
Verificación 1:1 contra `~/kernel-4.19.157/drivers/clk/qcom/gpucc-khaje.c`: **25/25 registros idénticos** y **10/10 entradas `freq_tbl` idénticas** (tope **1114.8 MHz** para silicio SM6225 estándar del SM-A235M; se omitió el punto de 1260 MHz propio de SM6225-PRO).
- **PLLs**: `gpu_cc_pll0` (**Zonda** — depende del fix de alfa negativo en `clk-alpha-pll.c`!) y `gpu_cc_pll1` (**Lucid**).
- **ID adicional (`qcom,sm6115-gpucc.h`)**: `GPU_CC_PLL0_OUT_MAIN` (`17`).
- **GDSCs**: `GPU_CX_GDSC`, `GPU_GX_GDSC`; reset `GPU_GX_BCR`.

## 5. Relojes RPM SMD — RPMCC (`qcom,rpmcc-sm6225`)

Driver modificado: `drivers/clk/qcom/clk-smd-rpm.c` (`CONFIG_QCOM_CLK_SMD_RPM=y`).
- Reutiliza la tabla `sm6115_clks` (`RPM_SMD_XO_CLK_SRC`, `RPM_SMD_IPA_CLK`, `RPM_SMD_CE1_CLK`, `RPM_SMD_RF_CLK{1,2}`, `RPM_SMD_SNOC_{PERIPH,LPASS}_CLK`, etc.) y `sm_qnoc_icc_clks`.
- Activa `.skip_clks_handoff = true` solo para `qcom,rpmcc-sm6225` (backport de `aupad-linux` `1afad790b912`) para no bloquear el apagado de XO con votos `INT_MAX` permanentes en relojes sin consumidor.

## 6. Clocks de periféricos expuestos a otros agentes
- **OpenBluetooth (`&uart3`)**: `GCC_QUPV3_WRAP0_S3_CLK` (SE3) + `GCC_QUPV3_WRAP_0_{M,S}_AHB_CLK` (en `&qupv3_id_0`).
- **Consola diagnóstico (`&uart4`)**: `GCC_QUPV3_WRAP0_S4_CLK` (SE4).
- **OpenModem / Remoteprocs**: `RPM_SMD_XO_CLK_SRC` / `&xo_board`, `RPM_SMD_IPA_CLK`.
- **UFS (`&ufs_mem_hc` + `&ufs_mem_phy`)**: 9 relojes en HC (`AXI`, `SYS_NOC_AXI`, `AHB`, `UNIPRO_CORE`, `XO`, `TX_SYMBOL_0`, `RX_SYMBOL_0`, `RX_SYMBOL_1`, `ICE_CORE`) + 2 en PHY (`CLKREF`, `PHY_AUX`).
