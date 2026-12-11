# OPENTOUCH_GENI_SPI_AUDIT — Auditoría QUPv3 GENI SE0 (`spi@4a80000`), CS0 y FIFO vs GPI DMA

- **Misión:** 7.39 — Integración OpenTouch-A23 sobre `E8-DU-STABLE`
- **Fecha:** 2026-12-10
- **Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, SM6225 / Khaje)
- **Estado del teléfono durante la auditoría:** Sin conexión USB activa en el host; auditoría basada íntegramente en `stock-merged.dts`, código fuente Samsung `4.19.157`, código fuente Linux `6.6.163` y logs físicos congelados de `E8-DU-STABLE` (Misión 7.38). Ningún flasheo ni reinicio ejecutado.

---

## 1. Mapa físico de QUPv3 SE0 (`0x04a80000`)

| Recurso | Stock `4.19.157` (`stock-merged.dts`) | Linux `6.6.163` (`sm6115.dtsi` + `E8-DUT-FT1`) | Contraste |
|---|---|---|---|
| **Wrapper QUPv3** | `qupv3_0: qcom,qupv3_0_geni_se@4ac0000` (`0x2000`) | `qupv3_id_0: geniqup@4ac0000` (`0x2000`), `apps_smmu SID 0xe3` | **EXACT MATCH** (verificado físicamente en `E8-DU-STABLE`, `iommu group 1`) |
| **Serial Engine 0** | `qupv3_se0_spi: spi@4a80000` (`0x4000`, `status="okay"`) | `spi0: spi@4a80000` (`0x4000`, `status="okay"` solo en `E8-DUT-FT1`; `disabled` en DTS base) | **EXACT MATCH** |
| **Exclusión mutua I2C0** | `qupv3_se0_i2c: i2c@4a80000` (`status="disabled"`) | `&i2c0 { status = "disabled"; };` | **EXACT MATCH** (nunca ambos activos) |
| **IRQ GICv3** | `GIC_SPI 327` (`0x147`, `IRQ_TYPE_LEVEL_HIGH`) | `GIC_SPI 327` (`0x147`, `IRQ_TYPE_LEVEL_HIGH`) | **EXACT MATCH** |
| **Clock SE0** | `GCC_QUPV3_WRAP0_S0_CLK`, `ftbl_gcc_qupv3_wrap0_s0_clk_src` (`19.2 MHz` XO → `9.6 MHz` div 2) | `GCC_QUPV3_WRAP0_S0_CLK` en `gcc-sm6225.c` (tabla `ftbl_gcc_qupv3_wrap0_s0_clk_src` **100 % bit-a-bit idéntica** a `gcc-khaje.c` 4.19) | **EXACT MATCH** |
| **Frecuencia / modo SPI** | `spi-max-frequency = <9600000>` (`0x927c00`), Mode 0, 8 bits | `spi-max-frequency = <9600000>`, `SPI_MODE_0`, `bits_per_word = 8` | **EXACT MATCH** |
| **Pines TLMM** | `qupv3_se0_spi_active`: `gpio0..gpio3`, `function="qup0"`, `drive-strength=<6>`, `bias-disable` | `qup_spi0_a23_active`: `gpio0..gpio3`, `function="qup0"`, `drive-strength=<6>`, `bias-disable` (corregido sobre el `drive-strength=<2>; bias-pull-up` heredado de `sm6115.dtsi`) | **CORREGIDO EN T5** |
| **Propiedad TLMM** | `gpio0..gpio3` pertenecen a HLOS (`gpio-reserved-ranges = <14 4>` protege solo SE5 fingerprint) | `gpio-reserved-ranges = <14 4>` intacto | **EXACT MATCH** |

---

## 2. Auditoría CS0 (`GPIO3`): Hardware QUP0 CS0 vs `cs-gpios`

- En `stock-merged.dts:13366`, Samsung configuró `cs-gpios = <&tlmm 3 0 &tlmm 3 0>` y `novatek,cs-gpio = <&tlmm 3 0>` en `tsp_novatek` (`nt36xxx.c:455-461`) únicamente porque el mismo bus `qupv3_se0_spi` albergaba tres nodos alternativos (`novatek@0`, `focaltech@1`, `ilitek@3`) compartiendo el pin físico `GPIO3` para los distintos paneles del A23.
- En `pinctrl-sm6115.c:750` (`[3] = PINGROUP(3, WEST, qup0, ...)`), `GPIO3` es el pin nativo de **hardware CS0 de QUP0** (`reg = <0>`).
- En Linux `6.6.163` (`drivers/spi/spi-geni-qcom.c:724-728`, `1149-1150`):
  - En modo `GENI_SE_FIFO` / `GENI_SE_DMA`, `spi_geni_init()` limpia `CS_TOGGLE` y registra `spi->set_cs = spi_geni_set_cs` para controlar manualmente CS0 por hardware en toda la transferencia (`SPI_CS_ASSERT` / `SPI_CS_DEASSERT`).
  - En modo `GENI_GPI_DMA`, `spi->set_cs` es `NULL` y el TRE GSI configura `peripheral.cs = 0` para asertar CS0 por hardware sobre `GPIO3` (`function = "qup0"`).
- **Decisión técnica confirmada:** usar `qup_spi0_a23_active` (`gpio0..3`, `function = "qup0"`, `drive-strength = <6>`, `bias-disable`, idéntico a `qupv3_se0_spi_active` de `stock-merged.dts:12049`), compatible de forma unificada tanto con `GENI_SE_FIFO`/`GENI_SE_DMA` como con `GENI_GPI_DMA`.

---

## 3. Análisis FIFO vs `GENI_SE_DMA` vs `GENI_GPI_DMA` en SE0

### 3.1 Contraste de código fuente (`4.19.157` vs `6.6.163`)

- **Samsung `4.19.157` (`drivers/spi/spi-geni-qcom.c:346-363`):**
  ```c
  fifo_disable = geni_read_reg(mas->base, GENI_IF_FIFO_DISABLE_RO) & FIFO_IF_DISABLE;
  if (!fifo_disable) mode = SE_DMA;
  else if (dma_chan_valid) mode = GSI_DMA;
  ```
- **Linux `6.6.163` (`drivers/spi/spi-geni-qcom.c:691-721`, `560-580`, `889-897`):**
  - Lee el mismo bit de hardware `GENI_IF_DISABLE_RO & FIFO_IF_DISABLE` configurado por el firmware QUPv3 (`qupfw`) en XBL/TZ:
    1. Si `FIFO_IF_DISABLE == 0`: selecciona `GENI_SE_FIFO` para transferencias `<= fifo_size` y `GENI_SE_DMA` (`nents == 1` mapeado sobre `4ac0000.geniqup` `SID 0xe3`) para transferencias mayores. **Nunca** invoca `spi_geni_grab_gpi_chan()` ni usa `gpi_dma0`.
    2. Si `FIFO_IF_DISABLE == 1`: solicita canales `tx`/`rx` de `gpi_dma0` (`4a00000.dma-controller`, `SID 0xf6`, `dma-channel-mask = <0xf>`) y activa `SPI_CONTROLLER_MUST_TX` (satisfecho por `novatek-nt36672c-spi.c`, que siempre pasa `tx_buf` tanto en `nvt_spi_read()` como en `nvt_write_mem()`).

### 3.2 Estado heredado de `gpi_dma0` en `E8-DU-STABLE`

- En el candidato congelado `E8-DU-STABLE` (Misión 7.38), `gpi_dma0` (`4a00000.dma-controller`, `SID 0xf6`) y `qupv3_id_0` (`4ac0000.geniqup`, `SID 0xe3`) **ya están habilitados y validados físicamente sin fallos SMMU** (`E8_DU_STABLE_ACM1_CMD.log:2792-2801`) porque `i2c2` (`4a88000.i2c`, `S2DPS01A01`) reside en el mismo wrapper QUPv3.
- **No se modifica `gpi_dma0`, SMMU ni `spi-geni-qcom.c` globalmente:**
  - Si `GENI_IF_DISABLE_RO` de SE0 es `0`, `spi0` operará en `FIFO`/`SE_DMA` sin consumir ningún canal de `gpi_dma0` (observable en FT3 mediante contadores de `4a80000.spi` en `/proc/interrupts`).
  - Si `GENI_IF_DISABLE_RO` de SE0 es `1` (SE configurado como GSI-only por `qupfw`), `spi0` operará limpiamente sobre los canales ya existentes de `gpi_dma0` (observable mediante contadores `gpi` en `/proc/interrupts`).

### 3.3 Corrección crítica T5 de tamaño de bloque SPI (`NVT_FW_CHUNK`)

- El código OpenTouch T4 utilizaba `NVT_FW_CHUNK = 63 * 1024` (`kmalloc(64513)`, orden 4, `16` páginas).
- Tanto `spi-geni-qcom.c:891` (`SE_DMA`) como `drivers/dma/qcom/gpi.c:1848` (`GPI_DMA`) requieren `nents == 1` en el scatterlist.
- En T5 se fijó **`NVT_FW_CHUNK = 3968` bytes** (`31 × 128` bytes, alineado exactamente a páginas xdata de Novatek; `3968 + 1 = 3969 <= 4096` bytes = **1 sola página `order-0`**), garantizando `nents == 1` en FIFO, `SE_DMA` y `GPI_DMA` sin fragmentación de memoria.

---

## 4. Veredicto de auditoría GENI SPI0

- **Hechos confirmados:** dirección `0x04a80000`, IRQ `GIC_SPI 327`, clock `GCC_QUPV3_WRAP0_S0_CLK` (tabla idéntica a 4.19), pinctrl `6 mA`/`bias-disable` en `gpio0..3`, exclusión estricta de `i2c0`, compatibilidad de chunk `3968 B` y coexistencia SMMU (`0xe3`/`0xf6`).
- **Pendiente de confirmación física en FT3:** lectura empírica en hardware del modo runtime seleccionado por `GENI_IF_DISABLE_RO` (`FIFO/SE_DMA` vs `GPI_DMA`) vía `/proc/interrupts` (`touch_info`) en `E8-DUT-FT1` o mediante diagnóstico no destructivo KernelSU en Stock `4.19.157` al reconectar el dispositivo.
