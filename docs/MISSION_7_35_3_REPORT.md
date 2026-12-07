# MISIÓN 7.35.3 — Validación Física de Estabilización OpenUFS (`E8-U5-RO`)

- **Fecha:** 2026-12-06
- **Dispositivo físico:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje, serial `R58T43LK9LJ`)
- **Kernel validado:** `Linux 6.6.163-00041-g660740a487d2 #1 SMP PREEMPT` (parche `0041`, CI run `47720357934`)
- **Candidato BOOT:** `boot-e8-u5-ro-linux-6.6.img` (`28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a`)
- **Candidato DTBO:** `dtbo-control-e3-g.img` (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)

---

## 1. Resumen ejecutivo — Hito Histórico OpenUFS Estable

La validación física prolongada de **`E8-U5-RO`** en el `SM-A235M` confirma que el parche `0041` (`drivers/ufs/host/ufs-qcom.c`) **elimina completamente** los errores UIC recurrentes `saved_err=0x4 saved_uic_err=0x42`, los fallos `hibern8 exit failed -110` y los `26` `host_reset` observados en `E8-U4-RO`:

| Métrica | `E8-U4-RO` (Misión 7.35.1) | **`E8-U5-RO` (Misión 7.35.3)** | Mejora |
|---|---|---|---|
| Tiempo continuo de ejecución | `720.54 s` | **`734.91 s`** (`12 min 15 s`) | `+14.37 s`, `0` abortos |
| Verificaciones SHA-256 (`O_RDONLY`, `ro=1`) | `216/216` `MATCH` (`12` ciclos) | **`252/252` `MATCH` (`14` ciclos)** | `100 %` integridad bit-a-bit |
| Transiciones Hibern8/RPM verificadas | `hibern8_exit_cnt=1` (0 salidas limpias) | **`runtime_status = suspended` (100 %), `runtime_suspended_time = 695 439 ms` (`695.44 s`)** | **Transiciones limpias verificadas** |
| Errores UIC (`saved_uic_err=0x42` / `pa_err` / `dl_err`) | `13` ciclos (`pa_err=84`, `dl_err=70`) | **`0` (`0` en `ACM0`, `0` en `ACM1`, `0` en `dmesg`)** | **-100 %** |
| `host_reset` inesperados | `26` | **`0`** | **-100 %** |
| Latencia LUN 0 Pass 1 tras inactividad | `113.8 – 726.9 ms` (prom. `196.9 ms`) | **`51.6 – 85.9 ms` (prom. `77.0 ms`)** | **-60.9 % prom. / -88.2 % pico (8.46×)** |
| Temperatura TSENS (16 zonas) | `32.8 – 42.0 °C` | **`30.8 – 35.9 °C` (prom. `32.71 °C`, final `31.2–32.0 °C`)** | **-6.1 °C en pico térmico** |
| Fallos SMMU / DMA / Oops / Panic / Escrituras | `0` | **`0`** | Sin regresiones |
| Recuperación Stock `4.19.157-perf` | PASS (`6/6` GPT) | **PASS (`18 s`, `BOOT`/`DTBO` exactos, `MPON`, `pstore=0`, `6/6` GPT)** | 100 % reversible |

---

## 2. Veredictos independientes (S1–S4 y `OPENUFS-STABLE-GO`)

| Etapa / Veredicto | Resultado | Evidencia verificada |
|---|---|---|
| **S1 — Arranque y enumeración** | **PASS** | `6.6.163-00041-g660740a487d2`, Dual-ACM (`+11.72 s`), 8/8 CPUs (`uptime 734.91 5844.17`), 6/6 `qnoc-sm6225`, SMMU `c600000.iommu` + `4804000.ufs` en `iommu group 1` (SID `0x100`), 6/6 LUNs `SAMSUNG KM5P9001DM-B424 rev 0002`, `78` particiones GPT, `sysfs_ro=1`. |
| **S2 — Validación inicial (`0–120 s`)** | **PASS** | `4/4` ciclos (`72/72` SHA-256 `MATCH`), `runtime_status = suspended` (`41 562 → 84 143 → 106 506 ms`), `0` errores UIC, `0` `host_reset`, latencia Pass 1 `51.6–74.9 ms`, TSENS `33.2–35.9 °C`. |
| **S3 — Estabilidad extendida (`+600 s`, total `734.91 s`)** | **PASS** | `14/14` ciclos (`252/252` SHA-256 `MATCH`, `>= 216`), `runtime_suspended_time = 695 439 ms` (`~57.3 s/min` en `HIBERN8`), `0` errores UIC/PA/DL, `0` `host_reset`, `0` SMMU/DMA, TSENS `30.8–35.9 °C`. |
| **S4 — Recuperación Stock** | **PASS** | Restaurados exclusivamente `BOOT` (`fdf58351...`) y `DTBO` (`9d490f7e...`), `4.19.157-perf` arrancó en `18 s`, `sys.boot_completed=1`, `MPON`, `pstore=0`, `6/6` regiones GPT idénticas bit-a-bit a la referencia `4.19.157`. |
| **`OPENUFS-STABLE-GO`** | **GO (MODO SOLO LECTURA)** | **`E8-U5-RO` congelado como primera referencia estable oficial de OpenUFS en modo de solo lectura.** |

---

## 3. Límites honestos de alcance

Esta prueba valida exclusivamente **OpenUFS en modo de solo lectura controlado (`O_RDONLY`, `ro=1`, regiones GPT autorizadas)**. No declara validadas:
- operaciones de escritura, descarte (`TRIM`/`UNMAP`) ni montaje de sistemas de archivos,
- rendimiento máximo sostenido (`throughput`/`IOPS`),
- cifrado en línea (ICE permanece deshabilitado),
- ni estabilidad de producción multi-subsistema.

---

## 4. Congelación y entrega a OpenDisplay

- **`E8-U5-RO` (`6.6.163-00041-g660740a487d2`, `28c450c2...`)** queda congelado como referencia física estable de OpenUFS RO (preservando también `E8-U4-RO` y respaldos Stock).
- Se incluye [`OPENDISPLAY_HANDOFF_REPORT.md`](OPENDISPLAY_HANDOFF_REPORT.md) como informe de entrega. **OpenDisplay NO se ha iniciado automáticamente.**
