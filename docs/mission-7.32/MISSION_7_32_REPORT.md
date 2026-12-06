# MISIÓN 7.32 — Validación física de `E8-BASE2` y `E8-U2` — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `R58T43LK9LJ`, Qualcomm SM6225 / Khaje)  
**Kernel validado:** `Linux 6.6.163-00038-ga3d3f55a2373` (Run GitHub Actions [`47703172899`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47703172899))

---

## 1. Resumen ejecutivo y veredictos independientes

| Fase / Etapa | Veredicto | Evidencia principal |
|---|---|---|
| **Procedencia y Preflight** | **PASS** | `18/18` sumas SHA-256 de M7.31.1 verificadas; `qnoc-sm6115`+`qnoc-sm6225` en `Image`; `cbz x21` antes de `ldr [x21, #8]` verificado con `aarch64-linux-gnu-objdump` en `vmlinux`; initramfs E6 intacto (`00c207b9...`). |
| **Fase 1 — `E8-BASE2` (Control)** | **PASS** | `uptime 199.01 s`, `8/8 CPUs`, `3 536 152 kB RAM`, TSENS `36.6–38.2 °C`, `0` `-EEXIST`, **`6/6` proveedores `qnoc-sm6225` en `rc=0`**, **`deferred: 0`**, `0` Oops/panic/SMMU; restauración Stock `4.19.157` verificada con KernelSU (`MPON`, `pstore=0`). |
| **Fase 2 — `E8-U2` / U1 (Arranque)** | **PASS** | `Linux 6.6.163-00038-ga3d3f55a2373`, `8/8 CPUs`, `3 536 156 kB RAM`, Dual-ACM `120 s` (`uptime 160.71 s`), TSENS `38.6–39.7 °C`, `0` Oops/panic/watchdog. |
| **Fase 2 — `E8-U2` / U2 (Interconnect)** | **PARCIAL** | **PASS** binding `6/6` proveedores `qnoc-sm6225` (`rc=0`, `0` `-EEXIST`, `deferred=0`); **FAIL** voting RPM-SMD en `mas 167` (`xm_ufs_mem`) y `slv 262` (`qhs_ufs_mem_cfg`) → `-ENXIO (-6)` por ser nodos `qcom,ap-owned;` (deben llevar `mas_rpm_id = -1` / `slv_rpm_id = -1` como `xm_usb3_0`/`qhs_usb3` en `sm6115.c`). |
| **Fase 2 — `E8-U2` / U3 (PHY y Host UFS)** | **PARCIAL** | **PASS** `4807000.phy` (`rc=0`, `2 745 µs`) y **PASS** eliminación total del Oops en `ufs_qcom_setup_clocks()`; **FAIL** init HCI `4804000.ufs` (`failed to set bandwidth request: -6 (-ENXIO)`). |
| **Fase 2 — `E8-U2` / U4 (DMA y SCSI)** | **NOT VERIFIED** | `0` fallos SMMU/DMA (`c600000.iommu` OK); bloqueado por aborto temprano en U3. Referencia `4.19.157` (`KM5P9001DM-B424`, 6 LUNs `sda–sdf`, `4096 B`) capturada vía KernelSU. |
| **Fase 2 — `E8-U2` / U5 (GPT y lectura)** | **NOT VERIFIED** | `0` escrituras, restricciones userspace intactas, lecturas SHA-256 repetidas `NOT VERIFIED`. |
| **Recuperación post `E8-U2`** | **PASS** | Stock `4.19.157-perf`, `sys.boot_completed=1`, `/dev/block/by-name/boot` (`fdf58351...`) y `dtbo` (`9d490f7e...`) verificados bit-a-bit vía KernelSU, `reset_reason=MPON`, `pstore=0`. |

---

## 2. Causa raíz aislada para `E8-U3` (2 líneas en `sm6225.c`)

En [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1206-L1225), `xm_ufs_mem` (`mas_rpm_id = 167`) y `qhs_ufs_mem_cfg` (`slv_rpm_id = 262`) corresponden a nodos **`qcom,ap-owned;`** en [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7714-L7729) y [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L8113-L8122). Siguiendo el patrón exacto de upstream Linux `6.6.163` (`sm6115.c` para `xm_usb3_0` y `qhs_usb3`), los nodos `ap-owned` deben declarar `.mas_rpm_id = -1` y `.slv_rpm_id = -1` para no enviar peticiones RPM-SMD inexistentes al firmware RPM (que devuelve `-ENXIO`), dejando el voting RPM-SMD en los saltos `slv_anoc_snoc` → `bimc`/`ebi` y `mas_snoc_cnoc`.
