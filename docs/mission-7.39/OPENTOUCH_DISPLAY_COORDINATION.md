# OPENTOUCH_DISPLAY_COORDINATION — Coordinación OpenTouch ↔ OpenDisplay (90 Hz)

- **Misión:** 7.39 — Integración OpenTouch-A23 sobre `E8-DU-STABLE`
- **Fecha:** 2026-12-10
- **Referencia OpenDisplay congelada:** `E8-D-DRM-DIAG7` (`10/10 PASS`) y `E8-DU-STABLE` (`C1–C11 PASS`, `90.001 Hz`, `342/342` SHA-256 UFS)

---

## 1. Propiedad estricta de recursos

| Recurso | Propietario exclusivo | Acceso desde OpenTouch |
|---|---|---|
| `lcd_vddi` (`GPIO47`) | OpenDisplay (`panel-novatek-nt36672c-pm6585jb3.c`) | **Ninguno** |
| `lcd_vsp` (`GPIO48`) | OpenDisplay (`panel-novatek-nt36672c-pm6585jb3.c`) | **Ninguno** |
| `lcd_vsn` (`GPIO49`) | OpenDisplay (`panel-novatek-nt36672c-pm6585jb3.c`) | **Ninguno** |
| Reset físico `GPIO24` | OpenDisplay (`panel-novatek-nt36672c-pm6585jb3.c`) | **Ninguno** (solo resets MCU internos Novatek `0x7fff80` / `0x3f0fe` por SPI) |
| DSI0 / DPU 6.10 / `S2DPS01A01` brillo (`I2C2 @ 0x66`) | OpenDisplay (`0` cambios en `s2dps01a01.c`, tabla 396 líneas, PPS, DCS `0x11`/`0x29`/`0x51`, `90 Hz`) | **Ninguno** |
| QUPv3 SE0 `SPI0` (`GPIO0..3`) y `GPIO34` IRQ | OpenTouch (`novatek-nt36672c-spi.c`) | Exclusivo (`i2c0` deshabilitado) |

---

## 2. Contrato de ciclo de vida (`include/linux/nt36672c-panel-touch.h`)

Parche `0051` añade una cadena bloqueante privada GPL (`BLOCKING_NOTIFIER_HEAD(nt36672c_touch_chain)`) en `panel-novatek-nt36672c-pm6585jb3.c` sin alterar `s2dps01a01.c`, los retardos ni la tabla DSI:

1. **Encendido (`nt36672c_prepare()`):**
   - OpenDisplay habilita `vddi → vsp → vsn`, ejecuta el pulso de reset en `GPIO24`, envía las `396` líneas vendor (con `Delay 105ms`, PPS y DCS `0x11`/`0x29`), marca `ctx->prepared = true`, y **solo entonces** emite `NT36672C_PANEL_POWERED`.
   - Si `novatek-nt36672c-spi` ejecuta `nvt_probe()` **después** de que el panel ya fue preparado (orden de arranque frecuente con `drm_fbdev`), `nt36672c_panel_touch_register()` reproduce `NT36672C_PANEL_POWERED` exclusivamente al `notifier_block` recién registrado (`nb->notifier_call(nb, NT36672C_PANEL_POWERED, NULL)`), corrigiendo la doble notificación a oyentes previos detectada en T5.
   - Si falla la identificación o descarga de firmware (p. ej. ausencia de firmware en initramfs), `nvt_panel_event()` devuelve `NOTIFY_BAD`, el panel registra un `pr_warn` no fatal y **la pantalla a 90 Hz permanece totalmente operativa** con la IRQ táctil enmascarada.
2. **Apagado (`nt36672c_unprepare()`):**
   - OpenDisplay emite `NT36672C_PANEL_POWERING_OFF` **antes** de enviar DCS `0x28` (display-off), `0x10` (sleep-in), bajar `GPIO24` o apagar `vsn/vsp/vddi`.
   - OpenTouch marca `suspended = true`, suelta todos los contactos MT Type B y ejecuta `disable_irq(spi->irq)` fuera de `ts->lock`, garantizando que no queda ningún hilo IRQ ni transacción SPI en vuelo antes de cortar energía.
3. **Jerarquía de locks (libre de deadlock):**
   - Camino de ciclo de vida: `nt36672c_touch_chain_lock` → `ts->lifecycle_lock` → `ts->lock` → SPI sync.
   - Camino de interrupción: `nvt_irq_thread` solo toma `ts->lock` y nunca llama a DRM ni al notifier.
   - `disable_irq()` se invoca fuera de `ts->lock`, permitiendo drenar `nvt_irq_thread()` limpiamente.

---

## 3. Verificación de no regresión sobre `E8-DU-STABLE`

- `drivers/video/backlight/s2dps01a01.c`: **0 bytes modificados** (se preservó el prototipo `W=1` que el commit T4 `85f881753` había eliminado por error).
- `panel-novatek-nt36672c-pm6585jb3.c`: `prepare_prev_first = true`, tabla de 396 líneas, modos `1080×2408 @ 90 Hz` y control DCS `0x51` permanecen idénticos bit-a-bit a `E8-DU-STABLE`.
- `E8-DUT-FT1` hereda exactamente `mdss`, `mdp`, `mdss_dsi0`, `panel0`, `mdss_dsi0_phy`, `dispcc`, `i2c2`, `display_backlight`, `ufs_mem_hc` y `ufs_mem_phy` de `E8-DU-STABLE`.
