# Auditoría DRM/KMS y Transición Continuous Splash (ABL → Linux 6.6) — Misión 7.36 (D6)

---

## 1. Región de memoria reservada de Continuous Splash

Verificada 1:1 contra el dispositivo vivo (`/proc/device-tree/reserved-memory/cont_splash_region@5c000000`) y `sm6225-samsung-a235m.dts:140-150`:

- `cont_splash_memory: splash_region@5c000000`: `reg = <0x0 0x5c000000 0x0 0x00f00000>` (`15 MiB`, `no-map;`).
- `dfps_data_memory: dfps_data_region@5cf00000`: `reg = <0x0 0x5cf00000 0x0 0x00100000>` (`1 MiB`, `no-map;`).
- Al estar marcadas `no-map;`, el kernel Linux nunca asigna páginas de RAM normal sobre el framebuffer heredado de ABL, evitando corrupción visual o fallos SMMU durante el arranque temprano.

---

## 2. Prevención de conflictos framebuffer heredado / `simpledrm` / `msm` DRM

Verificado en `.config` (y reforzado en el Kconfig audit de CI):
- `CONFIG_DRM_SIMPLEDRM` = **deshabilitado** (`is not set`).
- `CONFIG_FB_SIMPLE` = **deshabilitado** (`is not set`).
- `CONFIG_DRM_MSM=y`, `CONFIG_DRM_MSM_DPU=y`, `CONFIG_DRM_MSM_DSI=y`, `CONFIG_DRM_MSM_DSI_7NM_PHY=y`, `CONFIG_DRM_PANEL_NOVATEK_NT36672C_PM6585JB3=y`, `CONFIG_BACKLIGHT_S2DPS01A01=y`, `CONFIG_DRM_FBDEV_EMULATION=y`.
- `CONFIG_DRM_MSM` es el **único propietario DRM/KMS** del hardware de pantalla.

---

## 3. Grafo de endpoints Device Tree y separación de GPU Adreno 610

Cadena de endpoints verificada:
`&mdp` (`dpu_intf1_out`, `port@0`) ↔ `&mdss_dsi0` (`mdss_dsi0_in`, `port@0` → `mdss_dsi0_out`, `port@1`, `data-lanes = <0 1 2 3>`) ↔ `panel0: panel@0` (`panel_in`).

Interconnects MDSS (`qnoc-sm6225`, AP-owned verificado en `sm6225.c`):
- `mdp0-mem`: `<&mmrt_virt MASTER_MDP_PORT0 RPM_ALWAYS_TAG &bimc SLAVE_EBI_CH0 RPM_ALWAYS_TAG>`
- `cpu-cfg`: `<&bimc MASTER_AMPSS_M0 RPM_ALWAYS_TAG &config_noc SLAVE_DISPLAY_CFG RPM_ALWAYS_TAG>`

Separación de GPU 3D:
- En `E8-D` y `E8-DU`, `&gpu { status = "disabled"; };` mantiene Adreno 610 completamente aislado de la validación DRM/KMS de pantalla.

---

## 4. Riesgo documentado para la futura prueba física (transición ABL → DPU)

En Linux `6.6.163` upstream, `drm/msm` no implementa un handoff "seamless" sin parpadeo del splash de ABL (a diferencia del driver downstream SDE 4.19 con `is_cont_splash_enabled`). Al inicializar `drm/msm`, DPU reprogramará el CTL/INTF/DSI PHY y ejecutará `nt36672c_prepare()` (reset GPIO 24 + secuencia CSO de 396 comandos + DSC PPS + `0x11` + `0x29`).
- **Mitigación aplicada:** `regulator-boot-on` en `lcd_vddi/vsp/vsn` + `clk_ignore_unused pd_ignore_unused` en cmdline evitan caídas prematuras de rieles/clocks antes de que `drm/msm` tome control.
- **Pendiente de verificación física:** Observar en `E8-D` si la transición de ABL → `drm/msm` completa `drm_fbdev_generic_setup` sin timeout de DSI ni fallos SMMU (`0x420`).
