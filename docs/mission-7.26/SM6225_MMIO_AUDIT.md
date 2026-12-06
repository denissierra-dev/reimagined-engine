# Auditoría MMIO y de Accesos Protegidos — SM6225 (SM-A235M)

**Misión:** 7.26 — E5: SM6225 Hardware Bring-up  
**Artefactos de respaldo generados:**
- [`e4-vs-stock-mmio.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-vs-stock-mmio.txt) — Cruce automatizado de todos los nodos `/soc@0` habilitados en E4 frente a `running.dts`
- [`e4-driver-matches.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-driver-matches.txt) — Cruce binario de los 80 `compatible` habilitados en E4 frente a la imagen `Image` descomprimida
- [`e4-initcalls-filtered.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-initcalls-filtered.txt) — Orden exacto de initcalls desde `System.map` de E4
- [`live-hw-snapshot.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/live-device/live-hw-snapshot.txt) — `/proc/iomem`, `/sys/bus/platform/devices` y `/sys/class/regulator` reales del SM-A235M

---

## 1. Mapa MMIO completo de nodos habilitados en E4 vs Stock y Estado en E5

| Rango físico MMIO | Tamaño | Nodo E4 (`compatible`) | Estado en Stock 4.19 (`running.dts` / `/proc/iomem`) | Driver built-in en `Image` E4 | Riesgo XPU/NoC | Estado en E5 Stage 0 |
|---|---|---|---|---|---|---|
| `0x00340000` | `0x20000` | `hwlock@340000` (`qcom,tcsr-mutex`) | Match exacto (`syscon@00340000`) | Sí (`qcom_hwspinlock`, L2) | Ninguno (requerido por SMEM) | **HABILITADO** |
| `0x003c0000` | `0x40000` | `syscon@3c0000` (`qcom,sm6115-tcsr`) | Stock solo mapea `0x3d3000+0x4` (`tcsr-boot-misc-detect`) y `0x3ed000` (`cx_ipeak`) | Sí (`syscon`); usado por `&scm` `dload-mode` (desactivado por defecto) | Bajo-Medio (evitar armar dload 900E) | **DESHABILITADO** (`dload-mode` eliminado de `&scm`) |
| `0x00500000` / `0x00900000` / `0x00d00000` | `0x400000` × 3 | `pinctrl@500000` (`qcom,sm6115-tlmm`) | Dentro de `0x00400000+0xc00000` (`pinctrl@400000`), traducción exacta de tiles WEST/SOUTH/EAST | **Sí (`pinctrl-sm6115`, L3 `arch_initcall`)** | **CRÍTICO EN E4:** lectura de `0x0050E000`–`0x00511000` (GPIO 14–17 TZ/XPU) | **HABILITADO + CORREGIDO** (`gpio-reserved-ranges = <14 4>;`) |
| `0x01400000` | `0x1f0000` | `clock-controller@1400000` (`qcom,sm6225-gcc`) | Match exacto (`01400000-015effff : cc_base`); 164/164 offsets idénticos | Sí (`gcc-sm6225`, L4 `subsys_initcall`) | Ninguno | **HABILITADO** |
| `0x01613000` | `0x110` | `phy@1613000` (`qcom,usb-snps-hs-7nm-phy`) | Match exacto (`hsphy@1613000`) | Sí (`phy-qcom-snps-femto-v2`, L6) | **MEDIO EN E4:** faltaba clock `"cfg_ahb"` (`GCC_AHB2PHY_USB_CLK`) | **HABILITADO + CORREGIDO** (`clock-names = "ref", "cfg_ahb"`) |
| `0x01880000` | `0x60200` | `interconnect@1880000` (`qcom,sm6115-snoc` + 3 virt) | Match exacto (`ad-hoc-bus` `sys_noc-base`) | Sí (`qnoc-sm6115`, L1 `core_initcall`) | Medio (togleo de `RPM_SMD_IPA_CLK`/AXI + `icc_sync_state`; sin escrituras QoS MMIO) | **DESHABILITADO** (Stage 4) |
| `0x01900000` | `0x8200` | `interconnect@1900000` (`qcom,sm6115-cnoc`) | Match exacto (`ad-hoc-bus` `config_noc-base`) | Sí (`qnoc-sm6115`, L1) | Medio (`icc_sync_state`) | **DESHABILITADO** (Stage 4) |
| `0x01b04000` | `0x24000` | `dma-controller@1b04000` (`qcom,bam-v1.7.0`) | Match en `qcedev`/`qcrypto` (`qcom,ce-hw-shared`, voto NoC requerido) | **Sí (`bam_dma`, L6)** | **ALTO:** lee `0x01b05000`/`0x01b05008` sin voto NoC en CE0 compartido con TZ | **DESHABILITADO** |
| `0x01b3a000` | `0x6000` | `crypto@1b3a000` (`qcom,sm6115-qce`) | Dentro de `0x1b20000+0x20000` | No (`NO_DRIVER_IN_IMAGE`) | Alto si se carga módulo | **DESHABILITADO** |
| `0x01b40000` | `0x7000` | `qfprom@1b40000` (`qcom,qfprom`) | Match exacto (`01b40000-01b46fff : qfprom@1b40000`) | Sí (`nvmem_qfprom`, L6) | Bajo (solo lectura bajo demanda) | **DESHABILITADO** (Stage 3) |
| `0x01b53000` | `0x1000` | `rng@1b53000` (`qcom,prng-ee`) | Match exacto (`qrng@1b53000`) | No (`NO_DRIVER_IN_IMAGE`) | Bajo | **DESHABILITADO** |
| `0x01c40000` (+4) | `0x1100`..`0x2000000` | `spmi@1c40000` (`qcom,spmi-pmic-arb`) + PM6125 | Match exacto en las 5 regiones (`running.dts:6044`) | Sí (`spmi-pmic-arb`, L6) | Bajo (no necesario para RPM regulators) | **DESHABILITADO** (Stage 2) |
| `0x04410000` / `0x04411000` | `0x8` / `0x1ff` | `thermal-sensor@4411000` (`qcom,tsens-v2`) | Match exacto (`running.dts:5337`) | Sí (`qcom_tsens`, L6) | Bajo | **DESHABILITADO** (Stage 1) |
| `0x04480000` | `0x80000` | `interconnect@4480000` (`qcom,sm6115-bimc`) | Match exacto (`ad-hoc-bus` `bimc-base`) | Sí (`qnoc-sm6115`, L1) | Medio (`icc_sync_state`) | **DESHABILITADO** (Stage 4) |
| `0x045f0000` | `0x7000` | `sram@45f0000` (`qcom,rpm-msg-ram`) | Match exacto (`memory@045f0000`) | Sí (`glink-rpm`, L4) | Ninguno (requerido por RPM) | **HABILITADO** |
| `0x045f01b8` | `0x48` | `interrupt-controller@45f01b8` (`qcom,mpm`) | Dentro de `wake-gic` (`0x45f01b8+0x1000`) | Sí (`irq-qcom-mpm`, L6) | Bajo (solo usado por SPMI/TSENS) | **DESHABILITADO** (Stage 2) |
| `0x04690000` | `0x10000` | `sram@4690000` (`qcom,rpm-stats`) | **NO COINCIDE:** Stock usa `0x4600000+0x1000` y `0x4690014+0x4` | No (`NO_DRIVER_IN_IMAGE`) | Alto si se habilita `CONFIG_QCOM_STATS` sin corregir | **DESHABILITADO** (Stage 6) |
| `0x04ac0000` / `0x04a90000` | `0x2000` / `0x4000` | `geniqup@4ac0000` + `serial@4a90000` | Match exacto (`4ac0000`, `4a90000`, `iommus=0xe3`) | Sí (`qcom-geni-se`, `qcom_geni_serial`, L6) | Bajo (sin UART físico; ABL fija `console=null`) | **DESHABILITADO** (Stage 2) |
| `0x04ef8800` / `0x04e00000` | `0x400` / `0xcd00` | `usb@4ef8800` + `usb@4e00000` (`dwc3`) | Match exacto (`ssusb@4e00000`, `dwc3@4e00000`, `iommus=0x120`) | Sí (`dwc3-qcom`, `dwc3`, L6) | Ninguno (canal diagnóstico primario) | **HABILITADO** |
| `0x0596a000` | `0x30000` | `gmu@596a000` (`qcom,adreno-gmu-wrapper`) | Dentro de `kgsl-3d0@5900000` | No (`NO_DRIVER_IN_IMAGE`) | Medio si sin GPUCC | **DESHABILITADO** (Stage 6) |
| `0x05990000` | `0x9000` | `clock-controller@5990000` (`qcom,sm6225-gpucc`) | Match exacto (`05990000-05998fff`) | No (`NO_DRIVER_IN_IMAGE`) | Bajo | **DESHABILITADO** (Stage 6) |
| `0x059a0000` | `0x10000` | `iommu@59a0000` (`qcom,adreno-smmu`) | Match exacto (`kgsl-smmu@0x59a0000`, 9 IRQs) | Sí (`arm_smmu`, deferido sin `gpucc`) | Alto si `gpu_cx_gdsc` apagado | **DESHABILITADO** (Stage 6) |
| `0x05f00000` | `0x20000` | `clock-controller@5f00000` (`qcom,sm6225-dispcc`) | Match exacto (`05f00000-05f1ffff`) | No (`NO_DRIVER_IN_IMAGE`) | Bajo | **DESHABILITADO** (Stage 6) |
| `0x0c600000` | `0x80000` | `iommu@c600000` (`qcom,sm6115-smmu-500`) | Match exacto (`0c600000-0c67ffff`, 65 IRQs) | Sí (`arm_smmu`, L6) | Bajo-Medio (validado con `qcom_smmu_500_impl` + `bypass_quirk`; requerido por USB `0x120`) | **HABILITADO** |
| `0x0f017000` | `0x1000` | `watchdog@f017000` (`qcom,kpss-wdt`) | Match exacto (`0f017000-0f017fff : msm-watchdog`) | Sí (`qcom_wdt`, L6) | Bajo | **DESHABILITADO** (Stage 1) |
| `0x0f111000` | `0x1000` | `mailbox@f111000` (`apcs_glb`) | Match exacto (`0f111000-0f111fff`) | Sí (`qcom-apcs-ipc-mailbox`, L2) | Ninguno (requerido por RPM) | **HABILITADO** |
| `0x0f120000` | `0x1000` | `timer@f120000` (`arm,armv7-timer-mem`) | Match exacto | Sí (core) | Ninguno | **HABILITADO** |
| `0x0f200000` / `0x0f300000` | `0x10000` / `0x100000` | `interrupt-controller@f200000` (`arm,gic-v3`) | Match exacto | Sí (core) | Ninguno | **HABILITADO** |
| `0x0f521000` / `0x0f523000` | `0x1000` × 2 | `cpufreq@f521000` (`qcom,cpufreq-hw`) | Match exacto (`freq-domain0/1`) | Sí (`qcom-cpufreq-hw`, L2) | Bajo | **DESHABILITADO** (Stage 1) |

---

## 2. Reconstrucción forense del punto exacto de fallo en E4

Combinando [`System.map`](file:///home/denissierra/KhajeCore-A23/first-boot/diag-candidate-7.4/ci-artifact/a235m-first-boot-diag-7.4-983ba461d9faef031eb89d021e1e9079280a8b72/System.map), [`drivers/of/platform.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/of/platform.c), [`drivers/gpio/gpiolib.c:868-886`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/gpio/gpiolib.c#L868-L886) y [`drivers/pinctrl/qcom/pinctrl-msm.c:607-619`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/pinctrl/qcom/pinctrl-msm.c#L607-L619):

1. `smp_init()` enciende los 8 núcleos (`CPU0..CPU7 [Running]`, confirmado en `RWC=141, 142, 143, 146, 147`).
2. `do_initcalls()` registra en niveles 1–3: `qnoc_driver_init` (`L1`), `ramoops_init` (`L2`), `qcom_apcs_ipc_init` (`L2`), `qcom_hwspinlock_init` (`L2`), y **`sm6115_tlmm_init` (`L3`, `0xffff800081e6af14`)**.
3. En nivel `3s` (`arch_initcall_sync`, `0xffff800081e6afd0`), `of_platform_default_populate_init()` puebla:
   - `/reserved-memory/ramoops@78c00000` y `/reserved-memory/memory@46000000` (`smem`).
   - `/soc@0` en orden del DTB: `hwlock@340000` → `syscon@3c0000` → **`pinctrl@500000`**.
4. Al crearse el `platform_device` de `pinctrl@500000`, el driver `sm6115-tlmm` (ya registrado en L3) ejecuta sincrónicamente `sm6115_tlmm_probe()` → `msm_pinctrl_probe()` → `msm_gpio_init()` → `gpiochip_add_data()`.
5. Como E4 omitió `gpio-reserved-ranges`, `gc->valid_mask` tiene los 114 bits activos (`0..113`). El bucle `for (i = 0; i < gc->ngpio; i++)` en `gpiolib.c:876` llama a `msm_gpio_get_direction(gc, 14)` → **`readl(0x00500000 + 0x1000 * 14) = readl(0x0050E000)`**.
6. En el SM-A235M con `CONFIG_FINGERPRINT_SECURE=y`, los registros TLMM `0x0050E000`, `0x0050F000`, `0x00510000`, `0x00511000` (GPIOs 14–17, QUPv3 SE5 SPI) están protegidos por TrustZone XPU. La lectura dispara inmediatamente **`TZBSP_ERR_FATAL_XPU_VIOLATION`** (3/5 arranques E4) o **`TZBSP_ERR_FATAL_NOC_ERROR`** (2/5 arranques E4), deteniendo el SoC antes de `subsys_initcall` (`gcc_sm6225`, `qcom_scm`, `glink_rpm`, `arm_smmu`, `dwc3_qcom` y `/init` nunca se ejecutaron en E4).

---

## 3. Auditoría de initcalls independientes del Device Tree en `Image` E4

Se auditaron todos los initcalls compilados en `Image` E4 ([`e4-initcalls-filtered.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-initcalls-filtered.txt)):

| Initcall | Nivel | ¿Accede MMIO sin nodo DT? | Resultado de auditoría |
|---|---|---|---|
| `arm64_efi_rt_init`, `efipostcore_init`, `efisubsys_init`, `efivarfs_init` | 1, 2, 4, 6 | No | Guardados por `efi_enabled(EFI_RUNTIME_SERVICES)` (falso en arranque DT sin mapa UEFI RT). |
| `arm_dmi_init` | 1 | No | Retorna si no hay tabla SMBIOS/EFI. |
| `cpufreq_dt_platdev_init` | 1 | No | Lista [`cpufreq-dt-platdev.c:160`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/cpufreq/cpufreq-dt-platdev.c#L160) contiene `qcom,sm6115`, **NO** `qcom,sm6225` (nuestro root compatible es `"samsung,a235m", "qcom,sm6225"`). |
| `qcom_cpufreq_init` (`qcom-cpufreq-nvmem`) | 6 | No | Solo crea dispositivo si `of_machine_is_compatible()` coincide con SoCs listados (no incluye `qcom,sm6225`). |
| `arm_pmu_hp_init`, `register_l2_cache_pmu_driver`, `register_qcom_l3_cache_pmu_driver` | 4, 6 | No | Requieren nodos DT (`/pmu` está eliminado en `sm6225.dtsi`). |
| `qcom_irq_combiner_probe_init` | 6 | No | Solo ACPI (`ACPI_DECLARE_IRQCHIP`). |
| `clk_disable_unused` / `genpd_power_off_unused` | `7s` | Solo en proveedores activos | **Mitigado en E5:** añadidos `clk_ignore_unused pd_ignore_unused` en bootargs para evitar apagar clocks/GDSCs heredados de ABL mientras periféricos de Stages 1–6 están deshabilitados. |

**Conclusión:** Ningún initcall built-in independiente del Device Tree en `Image` E4 ejecuta accesos MMIO peligrosos en SM6225. Por ello **no es necesario recompilar `Image` E4** ni modificar `drivers/of/platform.c`.
