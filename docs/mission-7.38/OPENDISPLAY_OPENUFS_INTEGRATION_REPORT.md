# OPENDISPLAY_OPENUFS_INTEGRATION_REPORT — Integración `E8-DU-STABLE`

- **Fecha:** 2026-12-06
- **Candidato:** `E8-DU-STABLE` (`boot-e8-du-stable-linux-6.6.img` + `dtbo-control-e3-g.img`)
- **Base:** Derivado limpio de **`E8-D-DRM-DIAG7`** (OpenDisplay-A23 congelado, `10/10 PASS`) + nodos UFS validados de **`E8-U5-RO`** (OpenUFS-A23 RO congelado, `252/252` SHA-256 `MATCH`, `OPENUFS-STABLE-GO = GO`). **No reutiliza el antiguo `E8-DU` de la Misión 7.36.**

---

## 1. Arquitectura integrada (`E8-DU-STABLE`)

| Componente | Origen exacto | Validación previa |
|---|---|---|
| **Kernel** | `Image.gz` `6.6.163-00050-gaf82a779478f` (CI run `47743130230`, los 50 parches `0001`–`0050`) | Incluye `0037`–`0041` (OpenUFS `E8-U5-RO`) + `0042`–`0050` (OpenDisplay `DIAG7`). `0` warnings `W=1`. |
| **Device Tree** | `sm6225-samsung-a235m-e8-du-stable-symbols.dtb` | Diff mínimo exacto de **5 líneas** sobre `DIAG7`: `model`, `ufs@4804000` (`status = "okay"` + `interconnects` `"ufs-ddr"`, `"cpu-ufs"`), `phy@4807000` (`status = "okay"`). Validado con `fdtoverlay` + `libufdt` A12 + `libufdt` A15 (`PASS`). |
| **DTBO** | `dtbo-control-e3-g.img` (`2758b258...`) | Intacto, verificado en `E8-U5-RO` y `DIAG7`. |
| **Initramfs** | `initramfs-e6-drm-diag3.cpio.gz` (`b0bb12f4...`) | Verificados `6/6` comandos compilados en `/init`: `drm_info`, `drm_pattern`, `drm_penguin`, `bl_set`, `ufs_ro_info`, `ufs_ro_verify` (`ufs_ro.c` idéntico bit-a-bit a `E8-U5-RO`, `O_RDONLY`, allowlist inmutable de 6 regiones GPT, `49/49` tests host PASS). |

**Subsistemas mantenidos estrictamente deshabilitados:** GPU (`gpu@5900000`, `gpucc`, `adreno_smmu`), ICE (`qcom,ice` no instanciado), Bluetooth, MPSS (`remoteproc@6080000`), Wi-Fi, SDHC2, OpenTouch, audio y cámara.

---

## 2. Contraste con documentación oficial de Linux `6.6` y código fuente local

1. **DRM/KMS (`https://docs.kernel.org/6.6/gpu/drm-kms.html`):**
   - `drm_panel_bridge` con `ctx->panel.prepare_prev_first = true` garantiza el orden de bridges `DSI host pre_enable (PHY + LP11)` → `panel prepare (396 líneas, PPS, DCS 0x11/0x29)` → `enable` → `backlight DCS 0x51 + S2DPS01A01`.
   - El scanout DPU `6.10.0` (`1-LM / 1-DSC / 1-INTF`, `timing->width = 360`, `hsync_period = 840`) opera de forma independiente a UFS mediante `apps_smmu` (`SID 0x420/0x421`) y `mmrt_virt:MASTER_MDP_PORT0 → bimc:SLAVE_EBI1`.
2. **UFS (`https://docs.kernel.org/6.6/scsi/ufs.html`):**
   - `ufshcd` en modo estrictamente solo lectura desde userspace (`O_RDONLY`, `sysfs_ro = 1`), `CLK_GATING` + `HIBERN8_WITH_CLK_GATING` + `auto_hibern8 = 150 ms`, `rpm_lvl = 3`, `apps_smmu` (`SID 0x100`) y `system_noc:MASTER_UFS_MEM → bimc:SLAVE_EBI1`.
   - Parche `0041` (`42ea7f40d`) evita `phy_power_off(phy)` en `UIC_LINK_HIBERN8_STATE`, eliminando el `100 %` de los `SW_RESET` y errores UIC PA/DL.
3. **Runtime PM (`https://docs.kernel.org/6.6/power/runtime_pm.html`):**
   - El conteo de referencias `runtime_pm` de `4804000.ufs` (`ufs_mem_hc`) es ortogonal al pipeline DRM (`5e00000.display-subsystem`).
   - El arbitraje de reguladores compartidos (`L4A`, `L18A`) en `drivers/regulator/core.c` y de ancho de banda en `drivers/interconnect/core.c` (`icc_set_bw()`) garantiza que la suspensión en Hibern8 de UFS **nunca** apague `vreg_l4a`/`vreg_l18a` ni reduzca el voto DDR `"mdp0-mem"` mientras Display permanece activo.

---

## 3. Hechos demostrados físicamente vs Hipótesis a validar

- **Demostrado físicamente por separado:**
  - `E8-U5-RO`: `734.91 s`, `252/252` SHA-256 `MATCH`, `695.44 s` en Hibern8, `0` UIC/SMMU/`host_reset`, TSENS `30.8–35.9 °C`.
  - `E8-D-DRM-DIAG7`: `10/10 PASS`, `90.000 Hz`, `0` DSI FIFO/SMMU, `335` frames Tux (`14.115 fps`), brillo físico confirmado, `120 s` TSENS `35.5–37.8 °C`.
- **Hipótesis pendientes de demostración física conjunta (`E8-DU-STABLE`):**
  - **H-COEX-1:** Arranque y enumeración simultánea de `fb0: msmdrmfb` (`90 Hz`) + `6` LUNs UFS (`78` particiones GPT) sin contención de `probe` ni fallos SMMU (`0x100`, `0x420/0x421`, `0xf6`, `0xe3`, `0x120`).
  - **H-COEX-2:** Cero errores `DSI_ERR_STATE_FIFO` y `0` errores UIC/PA/DL durante lecturas simultáneas `ufs_ro_verify` + `drm_pattern` / `drm_penguin` + barrido `bl_set`.
  - **H-COEX-3:** Estabilidad térmica y de Runtime PM/Hibern8 durante `120 s` + extensión `600 s` (`720 s` acumulados) con `>= 252` lecturas SHA-256 `MATCH`.

**Veredicto de integración offline:** **`INTEGRATION-AUDIT-GO = GO (OFFLINE)`**
