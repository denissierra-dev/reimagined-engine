# Auditoría MIPI DSI y Panel CSO NT36672C 90 Hz — Misión 7.36 (D4)

- **Evidencia física viva (`4.19.157-perf`, `audit/stock_419_display_live.txt`):**
  - `cmdline`: `msm_drm.dsi_display0=ss_dsi_panel_NT36672C_PM6585JB3_FHD: lcd_id=0x4BF240`
  - `/sys/class/lcd/panel/lcd_type`: `CSO_4bf240` (`DA=0x4b, DB=0xf2, DC=0x40`, `Panel_Revision = A 0`)
  - Modo activo DRM en 4.19: `1080x2408x90x187488vidNS`

---

## 1. Controlador DSI0 (`5e94000`) y PHY 7 nm v4.1 (`5e94400`)

| Parámetro | `running.dts` (4.19.157) | Linux `6.6.163` (`sm6225.dtsi` + drivers) | Estado |
|---|---|---|---|
| DSI0 base | `0x5e94000` (`0x400`), `qcom,dsi-ctrl-hw-v2.4` | `0x5e94000` (`0x400`), `dsi_cfg.c:174` (`io_start = 0x5e94000`) | **CONFIRMADO** |
| DSI0 PHY | `0x5e94400`, `qcom,dsi-phy-v4.1` | `qcom,sm6375-dsi-phy-7nm` (`dsi_phy_7nm_6375_cfgs`: `io_start = 0x5e94400`, `DSI_PHY_7NM_QUIRK_V4_1`) | **CONFIRMADO** |
| Lanes / Formato / Modo | 4 lanes (`0 1 2 3`), RGB888, Video Mode + DSC 1.1 | `dsi->lanes = 4`, `MIPI_DSI_FMT_RGB888`, `MIPI_DSI_MODE_VIDEO \| VIDEO_HSE \| LPM \| CLOCK_NON_CONTINUOUS` | **CONFIRMADO** |
| `dsi_opp_table` | `187.488 MHz` byte clock | `19.2`, `164.0`, `187.5 MHz` (`sm6115.dtsi`) | **CUBIERTO** |

---

## 2. Temporizaciones 90 Hz y DSC 1.1 (60 Hz deshabilitado)

| Parámetro | `running.dts` (`fhd` 90 Hz) | `panel-novatek-nt36672c-pm6585jb3.c` | Estado |
|---|---|---|---|
| Resolución activa | `1080 × 2408` (`0x438 × 0x968`) | `hdisplay = 1080`, `vdisplay = 2408` | **EXACTO** |
| Horizontales (`HFP/HSW/HBP`) | `452 / 8 / 20` → `htotal = 1560` | `hsync_start = 1532`, `hsync_end = 1540`, `htotal = 1560` | **EXACTO** |
| Verticales (`VFP/VSW/VBP`) | `54 / 8 / 10` → `vtotal = 2480` | `vsync_start = 2462`, `vsync_end = 2470`, `vtotal = 2480` | **EXACTO** |
| Pixel clock | `1560 × 2480 × 90 = 348 192 kHz` | `mode->clock = 348192` | **EXACTO** |
| DSC 1.1 | `v1.1`, `slice_h = 8`, `slice_w = 540`, `slice_count = 2`, `bpc = 8`, `bpp = 8`, `block_pred = 1` | Idéntico; `dsi_host.c:1826-1839` calcula parámetros RC (`drm_dsc_compute_rc_parameters`) | **EXACTO** |
| Modo 60 Hz | Presente en 4.19 (`1080x2408x60x187488vidNS`) | **Intencionalmente omitido** (exclusivamente 90 Hz) | **CUMPLIDO** |

---

## 3. Dos defectos bloqueantes corregidos en Parche `0044` (`b51e7d249`)

1. **Discrepancia de nombres de reguladores:** El driver solicitaba `"lcd_vddi"`, `"lcd_vsp"`, `"lcd_vsn"`, mientras el DT declaraba `vddi-supply`, `vsp-supply`, `vsn-supply` — lo que habría activado silenciosamente `dummy-regulator` sin conmutar nunca los GPIOs `47/48/49`. **Corregido** a `"vddi"`, `"vsp"`, `"vsn"`.
2. **Omisión de `W 0x11` por espacios iniciales:** La cadena `samsung,mdss_dsi_on_tx_cmds_revA` importada de `running.dts` contiene `"          W 0x11\nDelay 105ms\nW 0x29"`. Sin recorte de espacios iniciales, `nt36672c_send_vendor_on()` saltaba `W 0x11` (`EXIT_SLEEP_MODE`), dejaba `pps_sent = false` y devolvía siempre `-EINVAL`. **Corregido** recortando espacios/tabs iniciales en cada línea.

**Hipótesis pendiente (validación física):** Comprobar en hardware real si `dsi_phy_7nm_6375_cfgs` requiere algún ajuste fino de `t_clk_pre` / `t_clk_post` (`0x1f` / `0x0f` en 4.19) o de la secuencia de reset cuando el panel ya viene encendido por ABL.
