# Informe de Integración General E8 — Khaje Core A23 (Linux 6.6.163)

**Worktree exclusivo:** [`/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8)  
**Rama:** `khaje-core/sm6225-6.6-e8` (`HEAD = 8de0bead646af7250716d3c17cee1d88b8fcb740`, `tree = 1c2a8fcf39058c68fe6432825e68bf7f2a59b7f0`)  
**Base congelada:** Linux `v6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`) + `E7-TI` (`a7cf92be5`)

---

## 1. Protección del entorno e inventario de repositorios

- Espacio libre verificado antes de integrar: `21 GiB` en `/mnt/khaje-linux` (`59 %`), `16 GiB` en `/` (`65 %`).
- Se reutilizó el almacén de objetos Git de [`/mnt/khaje-linux/home/linux-6.6`](file:///mnt/khaje-linux/home/linux-6.6) mediante `git worktree add`, evitando clones duplicados.
- **Worktrees y ramas preservados intactos (0 modificaciones):**
  - `linux-6.6` (`linux-6.6.y`, `e2bb30811`)
  - `KhajeCore-A23/worktrees/linux-6.6-e7` (`khaje-core/sm6225-6.6-e7`, `a7cf92be5` — referencia física `E7-TI`)
  - `KhajeCore-A23/worktrees/linux-6.6-e5` (`khaje-core/sm6225-6.6-e5`, `ddd50f15e`)
  - `KhajeCore-A23/ci-repo` (`main`, `286727b`)
  - `a23-6.6-integration` (`openpower-a23-p3`, `47c24552f`) y `linux-6.6-openpower-p3` (`d6e7f0836`)
  - `OpenUFS-A23/worktrees/{linux-6.6,a23-build-handoff}` (`488a2272a`)
  - `OpenUSB-A23/worktrees/linux-6.6` (`800c19cf0`), `OpenBluetooth-A23/worktrees/linux-6.6` (`ae6a2b627`), `A23-Integration/worktrees/linux-6.6` (`564a4228c`), `OpenModem/workspace/a23_open_modem` (`5038b0a`).

---

## 2. Subsistemas integrados y trazabilidad de commits (36 commits sobre `v6.6.163`)

| Bloque | Origen integrado | Commits en `khaje-core/sm6225-6.6-e8` | Estado en DT principal |
|---|---|---|---|
| **Khaje Core + E7-TI** | `khaje-core/sm6225-6.6-e7` (`a7cf92be5`, 16 commits) | `a6fa9d1eb..a7cf92be5` (intactos) | Base preservada (`TLMM <14 4>`, `USB`, `TSENS`, `BIMC/CNOC/SNOC`) |
| **OpenModem** | `a23-6.6-integration` (`3236f8e39`, `569d8c009`) | `7a5278c5d`, `494e9a06e` | `remoteproc_mpss` deshabilitado; sin nodo IPA |
| **OpenBluetooth** | `a23-6.6-integration` (`d9e89d590`, `bb17705db`, `eada13d35`) | `e5c2653ce`, `43b8831d6`, `38f7406bb` | `uart3` y nodo BT `disabled` |
| **OpenUSB + Diag** | `a23-6.6-integration` (`0ac93b19b`, `29263be0d`, `6eb351e0c`, `ad4e86ebe`) | `5aefa80c2`, `edff495dd`, `1b48fd82c`, `49e06efe0` | USB HS peripheral `okay` (Dual-ACM + FunctionFS built-in; sin duplicar `03e47f31b`) |
| **OpenUFS U0–U4** | `a23-6.6-integration` (`2aa40ec95`..`58ac6f1e1`, tip `ce0d4aa49`) | `638b648ef`, `c12c14c3f`, `9389034f8`, `a4b0b8ba8`, `bf66d02f5`, `e924b0489` | `disabled` en `sm6225-samsung-a235m.dts` y `E8-BASE`; `okay` solo en `E8-U` y `openufs-a23-experimental.dts` |
| **OpenPower P3** | `openpower-a23-p3` (`719d7ecef`, `640769ebc`, `75698d94c`, `d6e7f0836`) | `765f4d61a` | PM6125 dual-USID integrado; boundaries Samsung (`=m`) no activados en DT |
| **OpenDisplay D3–D5.1** | `a23-6.6-integration` (`995f25fe1`, `5d50d1643`, `482e89b81`, `12df21748`) | `0e08dbc9e` | `i2c2`, `display_backlight`, `mdss`, `mdp`, `mdss_dsi0`, `mdss_dsi0_phy`, `panel@0` en `disabled` |
| **SM6225 Stage I2 ICC** | `SM6225_INTERCONNECT_AUDIT.md` + `running.dts` (`interconnect-exact-matrix.txt`) | `02bdec4a7` | `qnoc-sm6225` built-in junto a `qnoc-sm6115`; activo en `E8-U` |
| **Candidatos E8 + Fixes** | Nuevos DTS `E8-BASE`/`E8-U` + correcciones `W=1` | `5f739e9a0`, `8de0bead6` | `E8-BASE` (= E7-TI) y `E8-U` (+ OpenUFS + Stage I2 ICC) |

---

## 3. Conflictos técnicos detectados y resueltos durante la integración

1. **Duplicación de `MFD_S2MU106` en OpenPower P3 (`640769ebc`/`d6e7f0836`):** `drivers/mfd/Kconfig` y `drivers/mfd/Makefile` contenían dos definiciones idénticas de `MFD_S2MU106`. Se deduplicaron en `765f4d61a`.
2. **Colisión de propietario I²C `0x66` (`s2dps01a01,display_backlight`) entre OpenPower y OpenDisplay:** `drivers/mfd/openpower-a23-aux.c` y `drivers/video/backlight/s2dps01a01.c` declaraban exactamente el mismo compatible. Se restringió `openpower-a23-aux.c` exclusivamente a `samsung,s2mpb03`, dejando `s2dps01a01,display_backlight` únicamente al driver de backlight de OpenDisplay (aún `disabled` en DT).
3. **Desfase numérico de IDs DISPCC entre `qcom,sm6225-dispcc.h` y `sm6115.dtsi` (crítico):** OpenDisplay `5d50d1643` cambió `dispcc-sm6225.c` a `qcom,sm6225-dispcc.h` (`DISP_CC_MDSS_AHB_CLK = 1`, `MDP = 9`, `PCLK0 = 13`), mientras `sm6115.dtsi` seguía expandiendo `qcom,sm6115-dispcc.h` (`AHB = 2`, `MDP = 10`, `PCLK0 = 14`). Se añadieron macros prefijados `SM6225_DISP_CC_*` en `include/dt-bindings/clock/qcom,sm6225-dispcc.h` (protegiendo los no prefijados con `#ifndef _DT_BINDINGS_CLK_QCOM_DISP_CC_SM6115_H`) y se sobrescribieron los `clocks`/`assigned-clocks` de `&mdss`, `&mdp`, `&mdss_dsi0` y `&mdss_dsi0_phy` en `sm6225.dtsi` (`0e08dbc9e`).
4. **Símbolos Kconfig `bool` mal declarados como `=m` en OpenDisplay (`482e89b81`):** `CONFIG_DRM_MSM_DPU`, `CONFIG_DRM_MSM_DSI` y `CONFIG_DRM_MSM_DSI_7NM_PHY` son `bool` en Linux 6.6 `drivers/gpu/drm/msm/Kconfig`. Se corrigieron a `=y` en `khaje-core-a235m.config`.
5. **API privada no exportada en panel CSO PM6585JB3 (`12df21748`):** `panel-novatek-nt36672c-pm6585jb3.c` llamaba a `mipi_dsi_device_transfer()`, función `static` interna en `drivers/gpu/drm/drm_mipi_dsi.c` de Linux 6.6.163. Se reemplazó por `nt36672c_dsi_transfer()` invocando `dsi->host->ops->transfer(dsi->host, msg)` directamente (`8de0bead6`), preservando el formato exacto `MIPI_DSI_DCS_SHORT_WRITE` / `MIPI_DSI_GENERIC_LONG_WRITE` + `MIPI_DSI_MSG_USE_LPM` y la tabla vendor exacta de 396 registros.
6. **Warning `-Wmissing-prototypes` en `s2dps01a01.c`:** Añadido prototipo previo para `s2dps01a01_configure()` (`8de0bead6`).
7. **Preservación de Dual-ACM E7-TI en OpenUSB:** `openusb-a235m.config` original habilitaba solo FunctionFS (`CONFIG_USB_CONFIGFS_F_FS=y`); se añadió `CONFIG_USB_CONFIGFS_ACM=y` (`49e06efe0`) para preservar íntegramente el entorno diagnóstico Dual-ACM validado 60 minutos en `E7-TI`.
8. **Seguridad de `&i2c2` en `sm6225-samsung-a235m.dts`:** OpenDisplay `482e89b81` había puesto `&i2c2` en `status = "okay"`; se mantuvo en `status = "disabled"` en la placa base hasta resolver los bloqueos de pantalla.
9. **Commits duplicados evitados:** `c600df488` (`/memory` stock-shaped) y los cambios de placa USB de `0ac93b19b` ya estaban presentes y verificados físicamente en `03e47f31b` (`E7-TI`), por lo que no se duplicaron.

---

## 4. Infraestructura común SM6225 — Interconnect nativo Stage I2 (`02bdec4a7`)

Implementado [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c) + [`include/dt-bindings/interconnect/qcom,sm6225.h`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/include/dt-bindings/interconnect/qcom,sm6225.h) contrastando exclusivamente contra `running.dts` stock SM-A235M (`SM6225_INTERCONNECT_AUDIT.md`, `interconnect-exact-matrix.txt`):

- **`SM6225_MASTER_UFS_MEM` (`xm_ufs_mem`):** `mas_rpm_id = 167` (`0xa7`), `buswidth = 8`, en `sys_noc` → `slv_anoc_snoc`.
- **`SM6225_SLAVE_UFS_MEM_CFG` (`qhs_ufs_mem_cfg`):** `slv_rpm_id = 262` (`0x106`), `buswidth = 4`, en `config_noc` (enlazado desde `mas_snoc_cnoc`).
- **`slv_bimc_snoc.buswidth`:** corregido de `16` (`sm6115.c`) a `8` (verificado en stock `running.dts`).
- **`gpu_vert` (`qcom,sm6225-gpu-vert`):** `slv_gpu_cdsp_bimc` (`slv_rpm_id = 266`, `bw = 32`) → `mas_gpu_cdsp_bimc` (`mas_rpm_id = 165`, `bw = 32` en `bimc`).
- **Política de seguridad:** `ap_owned = false` en todos los nodos (`0` escrituras MMIO de QoS, igual que `E7-TI`), y `qnoc-sm6115` preservado built-in en paralelo para compatibilidad total con `E7-TI` y `E8-BASE`.
