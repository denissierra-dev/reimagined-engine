# Informe de Estabilidad Prolongada de E6 (60 Minutos) — Preparación y Protocolo (Fase A)

**Misión:** 7.28 — E6 Stability & SM6225 Core Hardware  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Candidato integrado ejecutado:** **`E7-TI`** (`boot-e7ti-integrated-linux-6.6.img`, SHA256 `60ebdb890c3c5bd5c86e019ec3adf33339f4c04184657e83648067e01cbb667c` + `dtbo-control-e3-g.img` `2758b258...`, combinando E6 + `E7-T` TSENS + `E7-I` BIMC/CNOC/SNOC)  
**Candidato base de aislamiento preservado:** E6 (`boot-e6-diag-linux-6.6.img`, SHA256 `b3fc0deb1ba151d17b80beef98a394fc434821bc785e66bc5528869b4f3bb9fe`)  
**Estado:** **PASS FÍSICO INTEGRADO — 60 MINUTOS COMPLETADOS (`UPTIME_LIVE = 3 710.09 s = 61m 50s`), `0` DESCONEXIONES USB, `0` ERRORES `EPROTO (-71)`, `16/16` SENSORES TSENS EN `32.8–36.6 °C`, `6/6` INTERCONNECTS ENLAZADOS, `E7-TI` CONSERVADO ACTIVO**

> [!IMPORTANT]
> Todos los datos de la Sección 3 fueron capturados físicamente sobre el Samsung Galaxy A23 4G (`SM-A235M`, `rev09`) el `2026-12-06` (`15:54:17Z` → `16:56:08Z`). Conforme al rigor científico de la misión, este resultado se registra como **validación integrada inicial de los tres subsistemas**, sin atribuir causalidad individual a cada cambio ni asumir compatibilidad completa de Interconnect bajo carga.

---

## 1. Línea base real heredada de M7.26 / M7.27

- **Referencia E5 (M7.26 / M7.27 Fase A):** Estable sin incidentes durante **`19m 26s`** (`Bus 003 Device 075`, `0` desconexiones), seguida de 4 re-enumeraciones `<1 s` (`19m 26s`–`20m 28s`) y pérdida USB definitiva con `error -71 (EPROTO)` / `Device not responding to setup address` a los **`21m 21s`** sin manipulación del cable y con pantalla aún encendida.
- **Referencia E6 (M7.27):** Arranque Dual-ACM en `+8 s` (`Bus 003 Device 094`, `/dev/ttyACM0` + `/dev/ttyACM1`), estable durante **`9m 17s`** continuos (`05:07:53Z` → `05:17:10Z`, `0` desconexiones, `0` errores reales de probe en `1 926` líneas de `dmesg`, `arm-smmu` faults = `0+0`, `0` dispositivos diferidos) hasta el paso manual del propietario a Download Mode para restaurar `4.19.157`.

---

## 2. Harness automatizado de 60 minutos listo para ejecución

Script reproducible: [`e6_60min_stability_harness.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/harness/e6_60min_stability_harness.py) (autoprueba offline verificada: **`E6_60MIN_HARNESS_SELF_TEST=PASS`**).

### Capacidades implementadas
1. **Supervisión continua sin interferencias (`/dev/ttyACM0` + sysfs USB + `journalctl -k`):**
   - Registra el flujo continuo de telemetría dinámica (`UPTIME_LIVE`, `CPU_ONLINE`, `MEM_LIVE`, `USB_STATE`, `KMSG_STATS`, `PLATFORM_STATE`) en `ttyACM0-stream.log`.
   - Monitoriza `busnum`, `devnum`, `speed`, `bcdDevice`, `power/runtime_status` en `/sys/bus/usb/devices/*` cada `0.25 s`.
   - Ante **cualquier desconexión o cambio de enumeración**, captura automáticamente las últimas `80` líneas de `journalctl -k` en `events/disconnect-XX.log` y emite recordatorio operativo de comprobar **cable físico, conector USB-C y temperatura superficial del dispositivo** antes de asumir un kernel panic.
2. **Snapshots interactivos automáticos de solo lectura (`/dev/ttyACM1`) en minutos exactos:**
   - Minutos objetivo: **`0 (línea base), 5, 10, 15, 18, 19, 20, 21, 25, 30, 45 y 60`**.
   - En cada hito ejecuta y guarda por separado en `snapshots/min-XX/`: `telemetry`, `uptime`, `meminfo`, **`thermal`** (todos los sensores TSENS con extracción `min/max/CPU max °C`), **`platform devices`** (conteo de proveedores Interconnect enlazados), **`deferred`** (`devices_deferred`), `interrupts` (`dwc3`, `glink-rpm`, `tsens`, `arm-smmu global/context fault`), `udc`, `dmesg errors`, `dmesg tail 40`, `clks`, `regulators` y `host-journal-tail.log`. En los hitos `0` y `60` captura además `static`, `dmesg grep interconnect/rpm/tsens` y `dmesg` completo.
   - Consolida una tabla cronológica en `stability-summary.csv` para comparación minuto a minuto (especialmente la ventana crítica `min 18 → 19 → 20 → 21`).
3. **Política de seguridad:** **Cero pruebas de estrés**, y sin habilitar UFS, GPU, pantalla ni módem.

### Comando de ejecución para la próxima sesión (tras arranque autorizado de `E7-TI` y `sudo chmod 666 /dev/ttyACM0 /dev/ttyACM1`)
```bash
python3 /home/denissierra/KhajeCore-A23/first-boot/mission-7.28/harness/e6_60min_stability_harness.py \
  --outdir /home/denissierra/KhajeCore-A23/first-boot/mission-7.28/e7ti-60min-run \
  --duration-min 60
```

---

## 3. Resultados físicos verificados de la corrida integrada de 60 minutos (`2026-12-06`, `15:54:17Z` → `16:56:08Z`)

Fuentes primarias: [`stability-summary.csv`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/e7ti-60min-run/stability-summary.csv), [`usb-events.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/e7ti-60min-run/usb-events.log), [`host-usb33-complete-60min.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/e7ti-60min-run/host-usb33-complete-60min.log), [`ttyACM0-stream.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/e7ti-60min-run/ttyACM0-stream.log) (`478 146 B`, **`701` tramas dinámicas + `59` cabeceras estáticas**).

- **Preflight vivo previo al flasheo (`15:53Z`):** Batería **`83 %`** (`Good`, `4.174 V`, `33.4 °C`), TSENS stock `38.2–40.9 °C`, `BOOT`/`DTBO` originales verificados byte-a-byte ([`preflight-live/`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/preflight-live/hashes-pre.txt)).
- **Flasheo exclusivo (`15:53:57Z` → `15:54:02Z`, `rc=0`) y arranque Dual-ACM (`15:54:17Z`, `+15 s`):** `Bus 003 Device 015` (`1d6b:0104`, `bcd=6.06`, `480 Mbps`, `/dev/ttyACM0` + `/dev/ttyACM1`).

| Minuto | UTC | `UPTIME_LIVE` (s) | CPUs | `MemAvailable` | TSENS (`16` zonas, min–max / CPU max) | `ICC` | `Def` | IRQs `dwc3` | `RPM` | `SMMU` | `dmesg` err | `devnum` / Disc |
|---:|---|---:|---|---:|---|---:|---:|---:|---:|---|---:|---|
| `0` | `15:56:07Z` | `109.90` | `0-7 (8)` | `3 435 596 kB` | `34.7–36.6 °C` (`CPU 36.3 °C`) | `6` | `0` | `5 001` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `5` | `16:01:06Z` | `410.12` | `0-7 (8)` | `3 435 596 kB` | `33.9–35.5 °C` (`CPU 35.5 °C`) | `6` | `0` | `12 352` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `10` | `16:06:07Z` | `710.19` | `0-7 (8)` | `3 435 596 kB` | `33.6–35.5 °C` (`CPU 35.1 °C`) | `6` | `0` | `16 025` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `15` | `16:11:06Z` | `1 010.25` | `0-7 (8)` | `3 435 596 kB` | `32.8–34.7 °C` (`CPU 34.7 °C`) | `6` | `0` | `18 259` | `215` | `0+0` | `9`* | `15` / **`0`** |
| **`18`** | `16:14:06Z` | `1 190.06` | `0-7 (8)` | `3 435 596 kB` | `32.8–34.7 °C` (`CPU 34.3 °C`) | `6` | `0` | `19 588` | `215` | `0+0` | `9`* | `15` / **`0`** |
| **`19`** | `16:15:07Z` | `1 250.28` | `0-7 (8)` | `3 435 596 kB` | `33.2–34.7 °C` (`CPU 34.7 °C`) | `6` | `0` | `20 297` | `215` | `0+0` | `9`* | `15` / **`0`** |
| **`20`** | `16:16:06Z` | `1 310.14` | `0-7 (8)` | `3 435 596 kB` | `33.2–34.7 °C` (`CPU 34.7 °C`) | `6` | `0` | `20 929` | `215` | `0+0` | `9`* | `15` / **`0`** |
| **`21`** | `16:17:06Z` | `1 369.79` | `0-7 (8)` | `3 435 596 kB` | `33.2–34.7 °C` (`CPU 34.3 °C`) | `6` | `0` | `21 648` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `25` | `16:21:07Z` | `1 610.28` | `0-7 (8)` | `3 435 596 kB` | `33.2–35.1 °C` (`CPU 34.3 °C`) | `6` | `0` | `23 304` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `30` | `16:26:06Z` | `1 910.20` | `0-7 (8)` | `3 435 596 kB` | `33.2–34.7 °C` (`CPU 34.7 °C`) | `6` | `0` | `25 248` | `215` | `0+0` | `9`* | `15` / **`0`** |
| `45` | `16:41:06Z` | `2 810.05` | `0-7 (8)` | `3 435 596 kB` | `34.3–36.3 °C` (`CPU 35.9 °C`) | `6` | `0` | `30 684` | `215` | `0+0` | `9`* | `15` / **`0`** |
| **`60`** | `16:56:08Z` | **`3 710.09`** | `0-7 (8)` | `3 435 596 kB` | `34.7–36.3 °C` (`CPU 36.3 °C`) | `6` | `0` | `35 997` | `215` | `0+0` | `9`* | `15` / **`0`** |

*\*Las 9 líneas reportadas por `dmesg errors` son exclusivamente benignas de arranque (`6` initcalls con `"panic"` en el nombre retornando `0`, `clk_ignore_unused`, `pd_ignore_unused` y `unable to open an initial console` por `console=null` de ABL). El diff completo entre `min-00/dmesg-full.txt` y `min-60/dmesg-full.txt` es de **`0` líneas**: el kernel no emitió ni un solo aviso ni error en 60 minutos.*

### Observaciones clave de la corrida integrada
1. **Estabilidad USB y memoria:** `Bus 003 Device 015` inmutable durante **`61 min 50 s`** de uptime real (`0` desconexiones, `0` errores `EPROTO -71`, `0` eventos de bus en `usb 3-3`, `35 997` IRQs `dwc3`, `0 B` de deriva en `MemAvailable`).
2. **Evolución térmica TSENS (`16/16` zonas):** Completamente estable y fría entre **`32.8 °C` y `36.6 °C`** (`0` interrupciones térmicas en GICv3 `307`/`222`).
3. **Interconnect y efecto visual del framebuffer ABL:** Los `6` proveedores (`BIMC`, `CNOC`, `SNOC`, `clk`, `mmrt`, `mmnrt`) enlazaron limpiamente (`glink-rpm = 215` IRQs vs `45` en E6). Se observó parpadeo visual entre pantalla gris y logo Samsung atribuible a `icc_sync_state` reduciendo el voto del bus `mmrt_virt` sobre el splash continuo de ABL (al estar `mdss` deshabilitado), sin impacto alguno en la estabilidad del kernel, USB o térmica.
4. **Reguladores en `min 60`:** `l4 = 880 mV`, `l12 = 1704 mV`, `l15 = 3056 mV` sin cambios. **`E7-TI` permanece activo en el dispositivo.**
