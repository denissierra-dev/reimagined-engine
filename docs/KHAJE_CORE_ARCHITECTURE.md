# Khaje Core — Arquitectura del Soporte SM6225 en Linux 6.6

## 1. Principios de arquitectura

1. **Separación estricta SoC vs Placa**:
   - `arch/arm64/boot/dts/qcom/sm6225.dtsi`: descripción común del silicio SM6225 (Khaje) construida sobre `sm6115.dtsi` sin modificar `sm6115.dtsi`, evitando regresiones en placas SM6115 y conflictos con otros agentes.
   - `arch/arm64/boot/dts/qcom/sm6225-samsung-a235m.dts`: descripción específica de la placa Samsung Galaxy A23 4G SM-A235M (revisión `09`, `qcom,msm-id = <0x206 0x10000>`, `qcom,board-id = <0x10022 0x09>`), con su mapa exacto de `reserved-memory`, PMIC PM6125 único y rieles de alimentación verificados.
2. **Reutilización máxima de controladores abiertos**:
   - Controladores upstream 6.6 sin cambios cuando el modelo de programación es idéntico (`pinctrl-sm6115`, `qcom-spmi-pmic-arb`, `smd-rpm`, `rpmpd`, `qcom-smd-regulator`, `irq-qcom-mpm`, `rpm_master_stats`, `qcom_scm`, `smem`, `smp2p`, `qcom-apcs-ipc-mailbox`, `qcom_q6v5_pas`, `arm-smmu`, `qcom-geni-se`, `qcom_geni_serial`, `i2c-qcom-geni`, `spi-geni-qcom`, `qcom-gpi-dma`, `qcom_wdt`, `tsens`, `phy-qcom-snps-femto-v2`, `ufshcd-qcom`, `sdhci-msm`, `dwc3-qcom`).
   - Adaptaciones mínimas y backports selectivos donde SM6225 o Linux 6.6.163 lo demuestran estrictamente necesario:
     - `drivers/clk/qcom/clk-alpha-pll.c` (Zonda negative alpha + Trion/Lucid FSM legacy mode).
     - `drivers/clk/qcom/gcc-sm6225.c`, `dispcc-sm6225.c`, `gpucc-sm6225.c` + IDs en headers `dt-bindings/clock/`.
     - `drivers/clk/qcom/clk-smd-rpm.c` (`qcom,rpmcc-sm6225` con `skip_clks_handoff`).
     - `drivers/interconnect/qcom/sm6115.c` + `icc-rpm.{c,h}` (`ab_coeff`).
     - `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` (`qcom,sm6225-qmp-ufs-phy`).
     - `net/qrtr/ns.c` (reintento en `announce_servers()`).
3. **Independencia y fronteras con otros agentes**:
   - **Khaje Core** es propietario único de: CPU/PSCI/GIC/timer, memoria y `reserved-memory`, relojes (`gcc`, `dispcc`, `gpucc`, `rpmcc`), resets, GDSCs, TLMM/pinctrl base, SPMI/PM6125 y sus reguladores RPM, MPM, térmica/TSENS, watchdog, NoC interconnect, SMMU, DMA (GPI/BAM), QUPv3/GENI base (`uart4`, `uart3`, `i2c*`, `spi*`), SCM, SMEM, TCSR, APCS mailbox, GLINK/SMD, SMP2P, QRTR y esqueletos de remoteproc.
   - **OpenBluetooth** es propietario del nodo hijo serdev Bluetooth bajo `&uart3`, el driver HCI QCA (`hci_qca`/`btqca`), la definición de `swctrl-gpios` (GPIO 87) y la selección de firmware `qca/*`.
   - **OpenModem** es propietario del stack de telefonía, RIL, IMS, VoLTE y configuración de espacio de usuario/servicio sobre QRTR/remoteproc/IPA.

## 2. Capas e interfaces expuestas a otros agentes

```mermaid
flowchart TD
    subgraph L1["Nivel 1 — Arranque mínimo"]
        CPU["8x Kryo 265 (4+4) + PSCI 1.0"]
        GIC["GICv3 @ 0x0f200000 + Arch Timer"]
        MEM["RAM 4 GB + reserved-memory SM-A235M"]
        CON["Consola diagnóstico QUPv3 SE4 uart4 @ 0x04a90000"]
    end

    subgraph L2["Nivel 2 — Infraestructura crítica"]
        CLK["gcc-sm6225 / dispcc-sm6225 / gpucc-sm6225 / rpmcc-sm6225"]
        PWR["SPMI @ 0x01c40000 -> PM6125 + RPM SMD Reguladores + RPMPD"]
        TLMM["TLMM @ 0x00500000/0x00900000/0x00d00000 (114 pines)"]
        SAFE["MPM @ 0x045f01b8 + TSENS0 + CPU cooling + WDT @ 0x0f017000 + SCM"]
    end

    subgraph L3["Nivel 3 — Comunicación interna y buses"]
        QUP["QUPv3 @ 0x04ac0000 (SE0..SE5: uart3, uart4, i2c*, spi*) + GPI DMA"]
        NOC["NoC Interconnect: SNOC / CNOC / BIMC / virt"]
        IOMMU["apps_smmu @ 0x0c600000 + adreno_smmu @ 0x059a0000"]
        IPC["SMEM + TCSR hwlock + APCS mbox + GLINK/RPM + SMP2P + QRTR"]
    end

    subgraph L4["Nivel 4 — Interfaces para otros agentes (nodos deshabilitados en base)"]
        BT["OpenBluetooth: &uart3 + &vreg_l9a/l16a/l17a/l23a + &tlmm"]
        MDM["OpenModem: &remoteproc_mpss + &pil_modem_mem + QRTR + SMP2P"]
        SUB["Almacenamiento/USB/GPU/Display: &ufs_mem_hc, &sdhc_2, &usb, &gpu, &mdss"]
    end

    L1 --> L2 --> L3 --> L4
```

## 3. Contrato de interfaz con OpenBluetooth

Khaje Core expone los siguientes phandles estables en `sm6225.dtsi` + `sm6225-samsung-a235m.dts` sin declarar ningún nodo hijo `bluetooth`:

| Recurso | Phandle Khaje Core | Dirección / Rango | Estado en DTS base | Propietario |
|---|---|---|---|---|
| UART QUPv3 SE3 | `&uart3` | `0x04a8c000`, `0x4000`, SPI 330, `GCC_QUPV3_WRAP0_S3_CLK` | `disabled` | Khaje Core (controlador) / OpenBluetooth (hijo BT) |
| Regulador BT VDDIO | `&vreg_l9a` | `1.504–2.000 V` (PM6125 L9A) | Definido en `regulators-0` | Khaje Core (propietario único del riel) |
| Regulador BT VDDXO | `&vreg_l16a` | `1.700–1.900 V` (PM6125 L16A) | Definido en `regulators-0` | Khaje Core (propietario único del riel) |
| Regulador BT VDDRF | `&vreg_l17a` | `1.220–1.304 V` (PM6125 L17A) | Definido en `regulators-0` | Khaje Core (propietario único del riel) |
| Regulador BT VDDCH0 | `&vreg_l23a` | `3.200–3.400 V` (PM6125 L23A) | Definido en `regulators-0` | Khaje Core (propietario único del riel) |
| Controlador TLMM | `&tlmm` | GPIO 8–11 (`qup3`), GPIO 87 (`SW_CTRL`) | `okay` | Khaje Core (pin controller) / OpenBluetooth (estados pinctrl BT) |

> Nota de integración futura con `openbluetooth/a23-6.6`: cuando se integre el fragmento de OpenBluetooth sobre `sm6225-samsung-a235m.dts`, OpenBluetooth deberá referenciar `&vreg_l9a`, `&vreg_l16a`, `&vreg_l17a`, `&vreg_l23a` y `&uart3` directamente, evitando redeclarar los nodos `l9`/`l16`/`l17`/`l23` ni duplicar `uart3` en `sm6115.dtsi`.

## 4. Contrato de interfaz con OpenModem y otros subsistemas

- **OpenModem**: `&remoteproc_mpss` (`0x06080000`, PAS 4, `&pil_modem_mem` en `0x49f00000/0x7500000`), `modem_shared_mem@d0000000` (`0x6000000`, `no-map`), `&modem_smp2p_in`/`&modem_smp2p_out`, `&smem_mem`, `&apcs_glb`, `CONFIG_QRTR=y`, `CONFIG_QRTR_SMD=y` (con parche de carrera `announce_servers()`), `CONFIG_QCOM_Q6V5_PAS=m`.
- **ADSP / CDSP / Wi-Fi**: `&remoteproc_adsp` (`&pil_adsp_mem` en `0x53800000/0x3b00000`), `&remoteproc_cdsp` (`&pil_cdsp_mem` en `0x51a00000/0x1e00000`), `&wifi` (`0x0c800000`, `&wlan_msa_mem` en `0x51900000/0x100000`).
- **Almacenamiento / USB / Display / GPU**: `&ufs_mem_hc` + `&ufs_mem_phy` (2 carriles QMP v4), `&sdhc_2` (microSD, GPIO 88), `&usb` + `&usb_hsphy` (SNPS femto 7 nm), `&mdss` + `&mdss_dsi0_phy` (7 nm v4.1) + `&dispcc`, `&gpu` + `&gpucc` (Adreno 610 v2, 320–1114.8 MHz). Todos permanecen en `status = "disabled"` en `sm6225-samsung-a235m.dts` hasta la futura validación física autorizada.
