# MISSION_7_37_REPORT — OpenDisplay-A23 First Light (`E8-D-DRM-DIAG7`, `10/10 PASS`)

- **Fecha:** 2026-12-06
- **Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, SM6225 / Khaje, `R58T43LK9LJ`)
- **Kernel congelado:** `Linux 6.6.163-00050-gaf82a779478f` (CI run `47743130230`: `build: success`, `devicetree: success`, `8/8` `dt_binding_check`, `6/6` `dtbs_check`, `0` warnings `W=1`)
- **Candidato oficial congelado:** `boot-e8-d-drm-diag7-linux-6.6.img` (`51c5f1e3e2ed247bea02179b76eb61f0b7bac4167a0628bcda0edf272967c1ef`) + `dtbo-control-e3-g.img` (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)
- **Veredicto:** **`OPENDISPLAY-A23-FIRST-LIGHT-GO = GO (10/10 PASS)`**

## Evolución diagnóstica (`DIAG1 → DIAG7`)

| Candidato | Parches | Hallazgo / Resultado físico |
|---|---|---|
| `DIAG1–DIAG3` | `0045` + DTB | Habilitados `&dispcc`, `&qupv3_id_0`, `&gpi_dma0`; aislado `SETCRTC -119` (1-LM/1-DSC/1-INTF). |
| `DIAG4` | `+0046` | Resuelto `SETCRTC -119`; medido `48.481 Hz` + `dsi_err_worker: status=4` + pantalla negra. Auditoría forense demostró `INTF_1` sin compresión horizontal (`hsync_period=1560`) y ausencia de `DCS 0x51`. |
| `DIAG5` | `+0047, 0048` | **`90.000 Hz` exactos y `0` errores FIFO**; descubierto que `lcd_vddi/vsp/vsn` tenían `use=0` por `kstrtouint("105ms")` → `-EINVAL`. |
| `DIAG6` | `+0049` | El registro por línea atrapó `vendor init line 1 (cmd #0 0xff len=2) failed: -22` (`!msm_host->power_on`). |
| **`DIAG7`** | **`+0050`** | **`ctx->panel.prepare_prev_first = true;` → FIRST LIGHT `10/10 PASS`**: 8 Tux `fbcon` en `1.66 s`, `drm_pattern` a `90.000 Hz` (`dt_us=1999982`, `180` vblanks, `0` FIFO), `drm_penguin` (`335` frames, `14.115 fps`), barrido físico de brillo `32→64→127→192→255→127` confirmado visualmente por Denis, estabilidad térmica `120 s` (`35.5–37.8 °C`), Stock `4.19.157` restaurado con `6/6` GPT intactas. |

Ver informe detallado en [OPENDISPLAY_FIRST_LIGHT_FINAL_REPORT.md](file:///mnt/khaje-linux/home/KhajeCore-A23/ci-repo/docs/mission-7.37/OPENDISPLAY_FIRST_LIGHT_FINAL_REPORT.md) y auditoría forense de `DIAG4` en [OPENDISPLAY_DIAG4_FORENSIC_AUDIT.md](file:///mnt/khaje-linux/home/KhajeCore-A23/ci-repo/docs/mission-7.37/OPENDISPLAY_DIAG4_FORENSIC_AUDIT.md).
