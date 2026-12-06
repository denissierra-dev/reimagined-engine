# Informe de Estabilidad Prolongada — Referencia Funcional E5 Linux 6.6 (Fase A)

**Misión:** 7.27 — E6: Interactive Diagnostic Environment  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Candidato bajo observación:** E5 Minimal Linux `6.6.163-00026-gd9399bbfbb82` (`BOOT` `66147477...` + `DTBO` E3-G `2758b258...`)  
**Inicio de ejecución E5 (primera enumeración USB):** `2026-12-06T04:38:46Z` (`22:38:46` local)  
**Veredicto Fase A:** **ESTABLE SIN ERRORES DURANTE `19 min 26 s` CONTINUOS; ANOMALÍA DE ENLACE USB REGISTRADA ENTRE `19 min 26 s` Y `21 min 21 s` (`error -71 EPROTO`, PÉRDIDA DE ENUMERACIÓN A LAS `05:00:09Z` — VENTANA DE 30 MIN NO COMPLETADA DE FORMA CONTINUA)**

> [!IMPORTANT]
> La baliza `initramfs-khaje-diag-v2` de E5 formatea el bloque `KHAJE_CORE_FIRST_BOOT` una sola vez al arrancar (`UPTIME=0.77 5.29`) y lo retransmite sin releer `/proc/uptime`. Por tanto, **todas las duraciones de este informe se miden exclusivamente contra el reloj del host y los eventos del kernel USB del host (`xhci_hcd` / `cdc_acm`)**, nunca interpretando `UPTIME=0.77 5.29` como tiempo activo actualizado.

---

## 1. Cronología verificada de la observación prolongada (UTC / Local `-06:00`)

Fuentes primarias: [`host-usb-journal-complete.log`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e5-extended-stability/host-usb-journal-complete.log), [`e5-extended-usb.log`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e5-extended-stability/e5-extended-usb.log), [`e5-extended-usb-v2.log`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/e5-extended-stability/e5-extended-usb-v2.log).

| Tramo (UTC) | Tiempo desde arranque E5 | Dispositivo USB (`usb 3-3`) | Evento observado |
|---|---:|---|---|
| `04:38:46Z` – `04:58:12Z` | **`00m 00s` – `19m 26s`** | `Bus 003 Device 075` (`1d6b:0104`, `bcd=6.06`, `480 Mbps`) | **Estabilidad continua total.** `0` desconexiones, `0` errores USB. Durante la monitorización activa `04:49:30Z`–`04:58:12Z` se recibieron **`104` tramas ACM consecutivas** (`51 272 B`, cadencia exacta `5.0 s`, `max_gap_s=5.49 s`), adicionales a las `16` tramas de M7.26. |
| `04:58:12Z` → `04:58:13Z` | `+19m 26s` | `dev 75` → `full-speed 80` → `high-speed 81` | **Desconexión #1 y re-enumeración en `<1 s`** (`KhajeCore6.6`, `KHAJE66DIAG`, `ttyACM0` recreado por `udev` con `0660`). |
| `04:58:19Z` | `+19m 33s` | `dev 81` → `high-speed 82` | **Desconexión #2 y re-enumeración en `<1 s`** (`1d6b:0104`, `bcd=6.06`). |
| `04:59:12Z` → `04:59:13Z` | `+20m 26s` | `dev 82` → `high-speed 83` | **Desconexión #3 y re-enumeración en `<1 s`** (`1d6b:0104`, `bcd=6.06`). |
| `04:59:14Z` | `+20m 28s` | `dev 83` → `high-speed 84` | **Desconexión #4 y re-enumeración en `<1 s`** (`1d6b:0104`, `bcd=6.06`). |
| `05:00:07Z` → `05:00:09Z` | **`+21m 21s`** | `dev 84` → intentos `full-speed 85, 86, 87, 88` → perdido | **Desconexión #5 sin recuperación:** `device descriptor read/64, error -71` (`EPROTO`), `usb usb3-port3: attempt power cycle`, `Device not responding to setup address`, `device not accepting address 87/88, error -71`, `usb usb3-port3: unable to enumerate USB device`. |
| `05:00:09Z` → `05:01:35Z`+ | `>21m 23s` | Ausente en `lsusb` | El puerto `usb3-port3` no volvió a enumerar automáticamente; el monitor `e5_extended_monitor_v2.py` permanece a la escucha sin tocar el dispositivo. |

---

## 2. Resumen cuantitativo

- **Duración continua sin ningún incidente:** **`19 min 26 s`** (`1 166 s`, `dev 75` inmutable).
- **Duración total con enumeración `1d6b:0104` activa (incluyendo 4 re-enumeraciones `<1 s`):** **`21 min 21 s`** (`1 281 s`).
- **Desconexiones registradas:** `5` (`4` recuperadas en `<1 s`, `1` final con `error -71` / fallo de enumeración).
- **Cambios de número de dispositivo (`devnum`):** `75 → (80) → 81 → 82 → 83 → 84 → (85/86/87/88 fallidos)`.
- **Errores USB del host:** `error -71` (`EPROTO`) en `device descriptor read/64` y `SET_ADDRESS` (`dev 85..88`), `WARN: invalid context state for evaluate context command`, `unable to enumerate USB device`.

---

## 3. Análisis técnico: Hechos observados vs Hipótesis abiertas

### Hechos confirmados
1. **Las 4 primeras caídas (`04:58:12Z`–`04:59:14Z`) NO fueron reinicios completos del teléfono:** Un ciclo completo de reinicio XBL + ABL + Linux 6.6 + `/init` dura `~11 s` (medido físicamente en `04:38:35Z` → `04:38:46Z`). Las 4 re-enumeraciones ocurrieron en **`<1 s`** con aparición inmediata de `KhajeCore6.6`, confirmando que el kernel seguía vivo durante esa ventana.
2. **En el fallo final (`05:00:07Z`–`05:00:09Z`), el pull-up D+ seguía activo:** El host `xhci_hcd` detectó presencia de dispositivo `new full-speed USB device` en 4 intentos consecutivos (`85, 86, 87, 88`), pero el extremo dispositivo no completó el handshake High-Speed ni respondió al paquete `GET_DESCRIPTOR` / `SET_ADDRESS` (`-71 EPROTO`).

### Confirmación física directa del propietario (`2026-12-06T05:05Z`, `+26m 20s`)
- **El dispositivo no fue tocado ni movido** durante toda la observación, y **la pantalla permanece encendida en el logo de Samsung** (normal en E5 al estar deshabilitado `mdss`/`dispcc`, lo que confirma además que el equipo **no se apagó por batería agotada**).
- Esto **descarta** manipulación humana del cable como disparador de las caídas de `04:58:12Z`–`05:00:07Z` y confirma que se trata de un **fenómeno real de hardware/driver/energía/USB-PHY en E5 Minimal alrededor de los ~19–21 minutos**.

### Hipótesis activas (priorizadas para investigar con E6)
1. **Degradación de USB HS PHY / DWC3 LPM / rieles PM6125 (`L4`/`L12`/`L15`) / temperatura tras ~20 min en E5 Minimal:** En E5 Minimal están deshabilitados el cargador PMIC, `tsens` térmico y el escalado de frecuencia, mientras `usb_dwc3` mantiene `snps,has-lpm-erratum`; una deriva de riel, temperatura o transición LPM del PHY puede explicar la caída progresiva a `full-speed` y `error -71 (EPROTO)`.
2. **Bloqueo tardío de CPU / IRQ de `dwc3` / `EP0` manteniendo `DWC3_DCTL_RUN_STOP` retenido:** Con la pantalla aún encendida y el pull-up D+ activo en `full-speed`, si el extremo dispositivo deja de atender paquetes `SETUP` en `EP0`, el host registra exactamente `Device not responding to setup address, error -71`.
3. **Interferencia eléctrica/de bus USB en el host:** A evaluar comparando los logs de `dmesg` de Linux 6.6 en E6 frente a `xhci_hcd` del host.

**Conclusión operativa:** Este hallazgo convierte al **entorno diagnóstico interactivo E6** (`UPTIME_LIVE`, `dmesg`, `clk_summary`, `regulator_summary`, `interrupts`, `pstore`) en la herramienta exacta para observar internamente a Linux 6.6 desde el minuto 0 hasta el minuto 20+ e identificar la causa real. No se reinicia ni flashea el dispositivo sin autorización explícita del propietario.
