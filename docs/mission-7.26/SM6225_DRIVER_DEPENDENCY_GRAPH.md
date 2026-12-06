# Grafo de Dependencias de Controladores y Plan de Reintroducción Incremental — SM6225 (SM-A235M)

**Misión:** 7.26 — E5: SM6225 Hardware Bring-up  
**Referencia oficial Linux 6.6:** [Device Tree Usage Model](https://docs.kernel.org/6.6/devicetree/usage-model.html), [PINCTRL API](https://docs.kernel.org/6.6/driver-api/pin-control.html), [Interconnect API](https://docs.kernel.org/6.6/driver-api/interconnect.html)

---

## 1. Grafo de dependencias de E5 Stage 0 (Minimal Hardware Bring-up + USB ACM)

```mermaid
flowchart TD
    ABL["Samsung ABL + DTBO E3-G"] --> CORE["ARM64 Core: CPUs 0-7 + PSCI + GICv3 + Arch Timer + /memory + reserved-memory"]
    CORE --> RAMOOPS["ramoops@78c00000 (pstore/console/pmsg, L2/L3s)"]
    CORE --> TLMM["tlmm: pinctrl@500000 (qcom,sm6115-tlmm, L3)\nFIXED: gpio-reserved-ranges = 14..17"]

    CORE --> HWLOCK["tcsr_mutex: hwlock@340000 (L2)"]
    HWLOCK --> SMEM["smem@46000000 (L3)"]
    CORE --> APCS["apcs_glb: mailbox@f111000 (L2)"]
    CORE --> MSGRAM["rpm_msg_ram: sram@45f0000"]

    SMEM --> GLINK["glink-rpm (L4)"]
    APCS --> GLINK
    MSGRAM --> GLINK
    GLINK --> RPMREQ["rpm-requests (qcom,rpm-sm6115, L3)"]

    XO["xo-board 19.2 MHz + sleep-clk 32.764 kHz"] --> RPMCC["rpmcc (qcom,rpmcc-sm6225, L1)"]
    RPMREQ --> RPMCC
    RPMREQ --> RPMPD["rpmpd (qcom,sm6115-rpmpd, L1)"]
    RPMREQ --> RPMREG["regulators-0 (qcom,rpm-pm6125-regulators, L4)\nFIXED: L4=0.88V, L12>=1.704V, L15>=3.050V"]

    XO --> GCC["gcc@1400000 (qcom,sm6225-gcc, L4)"]
    RPMCC --> GCC

    CORE --> SCM["firmware/scm (qcom,scm, L4)\nNO qcom,dload-mode"]
    SCM --> SMMU["apps_smmu@c600000 (qcom,sm6115-smmu-500, L6)"]

    RPMCC --> HSPHY["usb_hsphy@1613000 (qcom,usb-snps-hs-7nm-phy, L6)\nFIXED: clocks = ref + cfg_ahb (GCC_AHB2PHY_USB_CLK)"]
    GCC --> HSPHY
    RPMREG --> HSPHY

    GCC --> USBQCOM["usb@4ef8800 (qcom,dwc3, L6)\n6 GCC clks + BCR + USB30_PRIM_GDSC + 4 wake IRQs"]
    HSPHY --> DWC3["usb_dwc3@4e00000 (snps,dwc3, L6)\ndr_mode=peripheral, high-speed, iommus=0x120"]
    SMMU --> DWC3
    USBQCOM --> DWC3

    DWC3 --> INIT["initramfs-khaje-diag-v2 (/init)\nConfigFS USB Gadget ACM 1d6b:0104 KhajeCore6.6"]
```

---

## 2. Verificación de ausencia de dependencias rotas en E5 Stage 0

Cada nodo deshabilitado en [`sm6225-samsung-a235m-e5-minimal.dts`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-e5-minimal.dts) fue contrastado contra todos los consumidores habilitados:

| Nodo(s) deshabilitados en Stage 0 | ¿Algún nodo habilitado en Stage 0 depende de él? | Comportamiento verificado en código 6.6 |
|---|---|---|
| `system_noc`, `config_noc`, `bimc` (+ 3 virt) | **No.** `usb@4ef8800` no declara `interconnects`; `dwc3_qcom_interconnect_init()` recibe `NULL` y retorna `0`. | Sin deferrals ni errores. |
| `cryptobam`, `crypto`, `rng` | **No.** Sin consumidores habilitados. | Evita acceso MMIO a `0x1b05000` (CE0 compartido con TZ). |
| `adreno_smmu`, `gpucc`, `dispcc`, `gmu_wrapper`, `gpu`, `mdss` | **No.** Sin consumidores habilitados. | Evita deferrals y accesos a dominios gráficos/display. |
| `qfprom`, `sram@4690000`, `master-stats` | **No.** `usb_hsphy` ya elimina `nvmem-cells` en `sm6225.dtsi:248`. | Sin impacto. |
| `spmi_bus`, `pm6125@0/1`, `gpio-keys`, `mpm`, `tsens0` | **No.** Los reguladores L4/L12/L15 son **RPM SMD** (`&rpm_requests`), no SPMI. Las zonas térmicas omiten sensores deshabilitados sin panic. | Sin impacto en USB ni en arranque. |
| `qupv3_id_0`, `uart4` | **No.** `/chosen/stdout-path` falla silenciosamente si `serial0` está deshabilitado; ABL además sobreescribe `console=null`. | Sin impacto. |
| `watchdog@f017000`, `cpufreq_hw`, `smp2p-*`, `tcsr_regs` | **No.** `CPU0..7` operan a la frecuencia inicial dejada por el bootloader si `cpufreq_hw` está deshabilitado; `&scm` elimina `qcom,dload-mode`. | Sin impacto. |

---

## 3. Método de reintroducción incremental (Stages 0 → 6)

Una vez que **Stage 0 (E5)** demuestre arranque estable sin errores NOC/XPU y evidencia directa de userspace por USB ACM (`1d6b:0104`, `/dev/ttyACM0`, `KHAJE_CORE_FIRST_BOOT=OK`), los subsistemas restantes se reintroducirán estrictamente de uno en uno, capturando `dmesg` completo vía `/dev/ttyACM0` en cada etapa:

| Stage | Subsistemas a reintroducir | Objetivo de verificación | Base para proyectos futuros |
|---|---|---|---|
| **Stage 0 (E5 actual)** | Core ARM64 + `ramoops` + `tlmm` (`gpio-reserved-ranges = <14 4>`) + `gcc` + `rpm`/`rpmcc`/`rpmpd`/`regulators-0` + `scm` + `apps_smmu` + `usb_hsphy` (`ref`+`cfg_ahb`) + `usb`/`dwc3` | **0 errores NOC/XPU**, estabilidad sostenida, enumeración `1d6b:0104`, captura de `UNAME`, `DT_MODEL`, `CPU_COUNT=8`, `UPTIME`. | Base estable + **OpenUSB** |
| **Stage 1** | `tsens0` + `thermal-zones` + `cpufreq_hw` + `watchdog@f017000` | Control térmico pasivo (95 °C), escalado OPP Kryo 260, APSS WDT funcional. | Estabilidad térmica y energética |
| **Stage 2** | `mpm` + `spmi_bus` (`pm6125` PON/keys/ADC5/GPIO) + `qupv3_id_0` (`uart4`, `uart3` listo) | Teclas físicas, ADC PM6125, wrapper QUPv3 (IOMMU `0xe3`). | **OpenBluetooth** (UART3 + rails PM6125) |
| **Stage 3** | `qfprom@1b40000` + `ufs_mem_phy` + `ufs_mem_hc` + `sdhc_2` | Acceso a almacenamiento UFS 2.2 (2 lanes QMP v4) y microSD. | Almacenamiento / OpenUFS / rootfs |
| **Stage 4** | `system_noc`, `config_noc`, `bimc` (`qnoc-sm6115` + extensión SM6225 para `MASTER_UFS_MEM=167`, `SLAVE_QHS_UFS_MEM_CFG=262`, `fab_gpu_vert`) | Escalado real de ancho de banda NoC y retirada progresiva de `clk_ignore_unused pd_ignore_unused`. | Rendimiento UFS/USB/Display |
| **Stage 5** | `smp2p-mpss`, `smp2p-adsp`, `smp2p-cdsp` + remoteprocs PAS (uno a uno) | Arranque controlado de subsistemas remotos evitando carreras PAS concurrentes en TZ. | **OpenModem** + **OpenBluetooth** (WCN3950) |
| **Stage 6** | `dispcc`, `gpucc`, `adreno_smmu`, `gmu_wrapper`, `gpu`, `mdss`, `rpm-stats` (corregido a `0x4600000`) | Pantalla, GPU Adreno 610 y estadísticas RPM (requiere módulos o compilación de `dispcc-sm6225`/`gpucc-sm6225`). | UI / Gráficos completos |
