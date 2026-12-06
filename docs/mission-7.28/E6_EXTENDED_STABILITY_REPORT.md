# Informe de Estabilidad Prolongada de E6 (60 Minutos) — Preparación y Protocolo (Fase A)

**Misión:** 7.28 — E6 Stability & SM6225 Core Hardware  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Candidato integrado primario (estrategia actualizada):** **`E7-TI`** (`boot-e7ti-integrated-linux-6.6.img`, SHA256 `60ebdb890c3c5bd5c86e019ec3adf33339f4c04184657e83648067e01cbb667c` + `dtbo-control-e3-g.img` `2758b258...`, combinando E6 + `E7-T` TSENS + `E7-I` BIMC/CNOC/SNOC)  
**Candidato base de aislamiento preservado:** E6 (`boot-e6-diag-linux-6.6.img`, SHA256 `b3fc0deb1ba151d17b80beef98a394fc434821bc785e66bc5528869b4f3bb9fe`)  
**Estado:** **HARNESS INTEGRADO DE 60 MINUTOS AMPLIADO Y AUTOPROBADO (`E7TI_60MIN_HARNESS_SELF_TEST=PASS`) — PENDIENTE DE EJECUCIÓN FÍSICA AUTORIZADA**

> [!IMPORTANT]
> Este informe documenta la línea base ya observada en M7.27, el protocolo exacto de supervisión de 60 minutos y la herramienta automatizada lista para ejecutarse en cuanto se autorice el arranque físico de E6. **Ningún dato de los minutos 10–60 se ha simulado ni fabricado.**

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

## 3. Tabla de hitos planificados (a completar tras ejecución física)

| Minuto | `UPTIME_LIVE` | CPUs online | `MemAvailable` | IRQs `dwc3` | Faults `SMMU` | Estado UDC | Errores `dmesg` | `devnum` / Host USB | Estado |
|---:|---|---|---|---|---|---|---|---|---|
| `0` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Por ejecutar |
| `5` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Por ejecutar |
| `10` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Por ejecutar |
| `15` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Por ejecutar |
| `18` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Ventana pre-anomalía E5 |
| `19` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Ventana anomalía E5 (`19m26s`) |
| `20` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Ventana re-enum E5 |
| `21` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Ventana `EPROTO -71` E5 (`21m21s`) |
| `25` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Post-ventana crítica |
| `30` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Hito medio |
| `45` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Estabilidad extendida |
| `60` | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | *pendiente* | Cierre 60 min |
