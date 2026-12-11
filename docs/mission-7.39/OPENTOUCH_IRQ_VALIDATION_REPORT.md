# OPENTOUCH_IRQ_VALIDATION_REPORT — Auditoría de `GPIO34` IRQ y Modelo de Interrupción

- **Misión:** 7.39 — Integración OpenTouch-A23
- **Fecha:** 2026-12-10
- **Pin físico:** TLMM `GPIO34` (`PINGROUP(34, EAST, ...)` en `pinctrl-sm6115.c:781`)

---

## 1. Evidencia confirmada de `GPIO34`

| Parámetro | Fuente Samsung `4.19.157` (`stock-merged.dts` + `nt36xxx.h`) | Configuración Linux `6.6.163` (`E8-DUT-FT1`) | Estado |
|---|---|---|---|
| **Pin TLMM** | `novatek,irq-gpio = <&tlmm 0x22 0x2002>` (`0x22 = 34`) | `interrupt-parent = <&tlmm>; interrupts = <34 IRQ_TYPE_EDGE_FALLING>;` | **Confirmado** |
| **Tipo de disparo** | `INT_TRIGGER_TYPE = IRQ_TYPE_EDGE_FALLING` (`0x2`) + `IRQF_ONESHOT` (`0x2000`) → `0x2002` | `IRQ_TYPE_EDGE_FALLING` en DTS + `IRQF_ONESHOT \| IRQF_NO_AUTOEN` en driver | **Confirmado por fuente** |
| **Runtime Stock ADB** | `/proc/interrupts`: `msmgpio 34 Edge NVT-ts` (registrado en T0/T1) | Pendiente de captura física en FT8 bajo Linux 6.6 | **Edge confirmado; polaridad eléctrica pendiente de medición física** |
| **Pinctrl activo** | `nt36523_tsp_int_active` (`0x413`): `gpio34`, `function="gpio"`, `bias-disable`, `input-enable`, `drive-strength=<8>` | `nt_touch_irq_active`: idéntico parámetro a parámetro | **Confirmado** |
| **Pinctrl sleep** | `nt36523_tsp_int_sleep` (`0x416`): `gpio34`, `function="gpio"`, `bias-pull-down`, `input-enable`, `drive-strength=<2>` | `nt_touch_irq_sleep`: idéntico parámetro a parámetro | **Confirmado** |
| **Reset hardware táctil** | `NVT_TOUCH_SUPPORT_HW_RST = 0` (sin GPIO reset dedicado al táctil; solo reset interno MCU `0x3f0fe` / `0x7fff80`) | Sin `reset-gpios` en nodo táctil; OpenDisplay conserva `GPIO24` en exclusiva | **Confirmado** |

---

## 2. Corrección de carrera de IRQ identificada en auditoría T5

- En el código original OpenTouch T4 (`novatek-nt36672c-spi.c:548-553`), `nvt_probe()` llamaba a:
  ```c
  devm_request_threaded_irq(dev, spi->irq, NULL, nvt_irq_thread, IRQF_ONESHOT, ...);
  disable_irq(spi->irq);
  ```
- Entre `devm_request_threaded_irq()` y `disable_irq()` existía una ventana de carrera en la que un flanco espurio en `GPIO34` (antes de completar `prepare()` del panel o descargar el firmware a SRAM) podía disparar `nvt_irq_thread()`.
- **Corrección aplicada en parche `0053`:**
  - Se usa **`IRQF_ONESHOT | IRQF_NO_AUTOEN`** (API estándar de Linux `6.6`). La línea IRQ nace enmascarada desde el registro en TLMM/GICv3 y únicamente se desenmascara en `nvt_start_io()` tras completar con éxito `trim ID + descarga SRAM + verificación HW CRC + boot-ready`.
  - Al recibir `NT36672C_PANEL_POWERING_OFF` o `nvt_suspend()`, `nvt_stop_io()` marca `ts->suspended = true`, libera los 10 slots MT bajo `ts->lock`, libera `ts->lock` y ejecuta `disable_irq(ts->spi->irq)` fuera del mutex de I/O para drenar síncronamente cualquier hilo IRQ activo sin riesgo de deadlock.

---

## 3. Verificación pendiente en hardware (FT8)

1. Confirmar que el contador de `GPIO34` en `/proc/interrupts` permanece en `0` antes del primer toque físico (sin tormenta de interrupciones por polaridad invertida o pin flotante).
2. Confirmar incrementos monotónicos proporcionales al contacto físico mediante `touch_info`, `touch_events` y `touch_test` (~120–180 Hz de reporte típico durante arrastre continuo).
3. Confirmar `0` interrupciones tras `NT36672C_PANEL_POWERING_OFF` (FT11).
