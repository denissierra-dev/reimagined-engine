# MISSION_7_38_REPORT — Integración Física OpenDisplay + OpenUFS (**`E8-DU-STABLE` `11/11 PASS` — CONGELADO**)

- **Fecha:** 2026-12-06
- **Dispositivo físico:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, SM6225 / Khaje, serie `R58T43LK9LJ`)
- **Candidato oficial congelado (coexistencia OpenDisplay + OpenUFS RO):** **`E8-DU-STABLE`**
  - `boot-e8-du-stable-linux-6.6.img`: `d3f1e6a37dc10429b54c7e0b67417a73b2d16d5e02bec67cc8ed380c6b124829`
  - `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - `Image.gz` (`6.6.163-00050-gaf82a779478f`, 50 parches): `23388d05541749a3c769b898a2fb379e2c0aaa536eb01e189e3ed872a015e354`
  - `sm6225-samsung-a235m-e8-du-stable-symbols.dtb`: `c4d4a651b51e482aa3cbcb787469e5eb524481bb7399ac2cd8cc56ee3c12f0c9`
  - `initramfs-e6-drm-diag3.cpio.gz` (`6/6` comandos): `b0bb12f47dbc959abda755ef5c54db53cd95f496c281a2843fe08a8328f7be8b`
- **Veredicto final:** **`OPENDISPLAY-OPENUFS-COEX-GO = GO (C1–C11 100 % PASS, E8-DU-STABLE CONGELADO)`**

---

## 1. Cierre oficial de Misión 7.37

- Commit documental independiente `b8928db` en `ci-repo` `main` cerrando OpenDisplay-A23 (`E8-D-DRM-DIAG7`, `10/10 PASS`, congelado).

---

## 2. Resultados físicos verificados de `E8-DU-STABLE` (`C1`–`C11`, 1 único arranque de `907.44 s`)

| Etapa | Prueba física | Evidencia medida en hardware | Veredicto |
|---|---|---|---|
| **C1** | Arranque Linux 6.6 + Dual-ACM + Reguladores | `6.6.163-00050-gaf82a779478f`, Dual-ACM `+1.90 s`; **`l4`: `use=2` (`880 mV`)**, **`l18`: `use=2` (`1104 mV`)**, `l11`: `use=1`, `l24`: `use=0/1` (`auto_hibern8`), `lcd_vddi/vsp/vsn`: `use=1` | **PASS** |
| **C2** | Inicialización completa DRM/KMS | `NT36672C` (`396` líneas) + `msmdrmfb` + `S2DPS01A01` activos; `DSI_ERR=0`, `SMMU_FLT=0` | **PASS** |
| **C3** | Enumeración de 6 LUNs y 78 particiones GPT | `6/6` LUNs (`SAMSUNG KM5P9001DM-B424`), `sysfs_ro=1`, SMMU `SID 0x100`, `0` errores UIC | **PASS** |
| **C4** | Patrón visual `1080×2408 @ 90 Hz` efectivos | `DRM_VBLANK: intervals=180 ok=180 dt_us=1999970` → **`90.001 Hz`**, `0` FIFO | **PASS** |
| **C5** | Verificación SHA-256 UFS con pantalla activa | Ciclo 1: **`18/18` SHA-256 `MATCH`** (`passed=6/6`), latencia LUN 0 Pass 1 = `44.832 ms` | **PASS** |
| **C6** | Animación Tux + lecturas UFS controladas | `drm_penguin`: `335` frames, `dt_us=22344573`, **`14.992 fps`** + Ciclo 2: **`18/18` SHA-256 `MATCH`** (`33.538 ms`) | **PASS** |
| **C7** | Regulación gradual de brillo con UFS operativo | `bl_set 32→64→127→192→255→127` + Ciclo 3: **`18/18` SHA-256 `MATCH`** (`39.202 ms`), `0` errores | **PASS** |
| **C8** | Transiciones Runtime PM / Hibern8 | Ciclo 4 tras pausa Hibern8: **`18/18` SHA-256 `MATCH`** (`42.070 ms`), `0` `host_reset`, `0` UIC | **PASS** |
| **C9** | Estabilidad conjunta `120 s` | Ciclos 5–7 (`90–126` `MATCH` acumulados), `89.960 Hz`, TSENS `32.8–35.1 °C`, `0` errores | **PASS** |
| **C10** | Extensión `+600 s` (`723.50 s` bucle, `907.44 s` uptime) | **`19` ciclos = `342/342` SHA-256 `MATCH`** (objetivo `>= 252`), `0` `MISMATCH`, `C10 mid`: `drm_penguin` `15.000 fps` + `drm_pattern` **`89.999 Hz`**, **`runtime_suspended_time = 869 205 ms` (`94.4 %` en Hibern8)**, TSENS pico `35.1 °C` / final `32.4–33.6 °C` | **PASS** |
| **C11** | Restauración Stock `4.19.157-perf` e integridad | `sys.boot_completed=1`, `BOOT` (`fdf58351...`) y `DTBO` (`9d490f7e...`) **MATCH**, **`6/6` GPT `sda–sdf` MATCH bit-a-bit**, `pstore = 0` | **PASS** |

---

## 3. Métricas estrictamente separadas

- **Frecuencia física del panel (`1080×2408` DSC 1.1):** `90.001 Hz` (`C4`), `89.960 Hz` (`C9`), `89.999 Hz` (`C10 mid`), **`0` `DSI_ERR_STATE_FIFO`**.
- **FPS de animación CPU (`drm_penguin`, 335 frames):** `14.992 fps` (`C6`), `15.000 fps` (`C10 mid`).
- **Runtime PM / Hibern8 (`4804000.ufs`):** `runtime_status = suspended`, `runtime_suspended_time = 869 205 ms` (`869.21 s`, `94.4 %`), `runtime_active_time = 51 537 ms`, `rpm_lvl = 3`, `auto_hibern8 = 150000 µs`, `clkgate_enable = 1`, latencia despertar LUN 0 Pass 1 = `29.064–46.147 ms`, **`0` UIC / `0` `host_reset`**.
- **Seguridad e integridad:** `0` fallos SMMU, `0` DMA/Oops/panic/watchdog, `0` corrupción, `342/342` SHA-256 `MATCH`, `6/6` GPT intactas tras restauración.

---

## 4. Veredictos finales

| Veredicto | Estado |
|---|---|
| **`MISSION-7.37-CLOSURE-GO`** | **`GO`** (`b8928db`, `E8-D-DRM-DIAG7` congelado) |
| **`SHARED-REGULATOR-AUDIT-GO`** | **`GO (VERIFICADO FÍSICAMENTE: L4A use=2, L18A use=2)`** |
| **`DISPLAY-UFS-SMMU-AUDIT-GO`** | **`GO (VERIFICADO FÍSICAMENTE: 0 FALLOS SMMU/ICC)`** |
| **`E8-DU-STABLE-BUILD-GO`** | **`GO`** |
| **`OPENDISPLAY-OPENUFS-COEX-GO`** | **`GO (C1–C11 100 % PASS, 342/342 SHA-256, E8-DU-STABLE CONGELADO)`** |
