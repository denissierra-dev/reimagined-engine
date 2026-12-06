# MISIÓN 7.28 — E6 Stability & SM6225 Core Hardware — Informe Maestro de Preparación

**Fecha de ejecución física:** 2026-12-06 UTC (`15:53Z` – `16:56Z`)  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`, **restaurado posteriormente a Stock `4.19.157-perf` a las `17:07Z` por solicitud del propietario**)  
**Estado de la misión:** **VALIDACIÓN INTEGRADA INICIAL DE 60 MINUTOS SUPERADA (`PASS`) — `E7-TI` (E6 + TSENS + INTERCONNECT BIMC/CNOC/SNOC) COMPLETADO SIN DESCONEXIONES NI ERRORES; STOCK `4.19.157-perf` RESTAURADO PARA MAPEO**

> [!IMPORTANT]
> Las referencias inmutables **E4 (`14/14`)**, **E5 (`20/20`)**, **E6 (`27/27`)**, los candidatos independientes **`E7-T`** y **`E7-I`**, y los respaldos originales **`4.19.157`** permanecen intactos. No se habilitaron UFS, pantalla, GPU ni módem, ni se realizaron pruebas de estrés. Conforme al protocolo, este resultado se registra como **validación integrada inicial de los tres subsistemas**, sin atribuir causalidad individual a los cambios ni declarar Interconnect completamente validado bajo carga.

---

## 1. Resumen por fases (Fases A–E)

1. **Fase A — Estabilidad prolongada de E6 (60 minutos):**
   - Desarrollado y autoprobadado (`SELF_TEST=PASS`) el harness automatizado de solo lectura [`e6_60min_stability_harness.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/harness/e6_60min_stability_harness.py).
   - Captura flujo continuo `/dev/ttyACM0`, eventos USB del host Fedora (`journalctl -k`) y snapshots interactivos automáticos en `/dev/ttyACM1` exactamente en los minutos **`0, 5, 10, 15, 18, 19, 20, 21, 25, 30, 45 y 60`** (`uptime`, CPUs online, memoria, IRQs `dwc3` y `arm-smmu`, `udc`, `dmesg`, `clks`, `regulators`). Sin pruebas de estrés.
   - Protocolo completo en [`E6_EXTENDED_STABILITY_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/E6_EXTENDED_STABILITY_REPORT.md).
2. **Fase B — Auditoría USB `EPROTO (-71)`:**
   - Contrastado con [`Documentation/driver-api/usb/error-codes.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/driver-api/usb/error-codes.rst), [`Documentation/power/runtime_pm.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/power/runtime_pm.rst), Samsung `4.19.157` (`running.dts:7060-7152`) y capturas vivas E6.
   - Confirmado `pm_runtime_forbid(dev)` en `dwc3-qcom.c:945`, clocks USB y reguladores `L4=880 mV`/`L12=1704 mV`/`L15=3056 mV` sanos; identificadas 3 diferencias reales frente a Stock (`qcom,param-override-seq = <0xe7 0x6c 0xcb 0x70 0x16 0x74>` ausente en `phy-qcom-snps-femto-v2`, `snps,disable-clk-gating` ausente, ausencia de voto de Interconnect/control térmico).
   - **Decisión:** **No se crea candidato `E7-U`** hasta confirmar en la corrida de 60 minutos de E6 si `EPROTO (-71)` se reproduce. Detalle en [`USB_EPROTO_ROOT_CAUSE_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/USB_EPROTO_ROOT_CAUSE_REPORT.md).
3. **Fase C — Adaptación térmica SM6225 (`E7-T`):**
   - Contrastado con [`Documentation/driver-api/thermal/sysfs-api.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/driver-api/thermal/sysfs-api.rst), `tsens.c`, `tsens-v2.c` y Stock `running.dts`.
   - Verificado que **`tsens0@4411000`** (16/16 sensores idénticos a Stock, `CONFIG_QCOM_TSENS=y` built-in, precalibrado por XBL/TZ, cero escrituras en SROT en `VER_2_X`) requiere enrutar sus IRQs directamente a GICv3 (`SPI 275` uplow, `SPI 190` critical, idéntico a Stock `running.dts:5341`) porque `&mpm` está deshabilitado.
   - Auditados también `spmi_bus` (`0x1c40000`, 5/5 regiones idénticas), `pm6125_adc`, `pm6125_adc_tm`, `pm6125_temp` y `cpufreq_hw` (`0xf521000`/`0xf523000`) para Stages T2 y T3 posteriores. Detalle en [`SM6225_THERMAL_AUDIT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/SM6225_THERMAL_AUDIT.md).
4. **Fase D — Interconnect SM6225 (`E7-I`):**
   - Contrastado con [`Documentation/driver-api/interconnect.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/driver-api/interconnect.rst), `sm6115.c` y Stock `running.dts:7244-8325`.
   - Confirmadas las brechas exactas de SM6225 frente a `sm6115.c`: faltan `MASTER_UFS_MEM (167)`, `SLAVE_QHS_UFS_MEM_CFG (262)`, el fabric `fab_gpu_vert` (`165`/`266`) y corrección de `slv_bimc_snoc.buswidth` (`8` vs `16`).
   - Plan escalonado: **Stage I1 (`E7-I` solo DTB con `qnoc-sm6115`, `ap_owned=false`)** para validar RPM interconnect y aislar H2 en hardware real; **Stage I2 (driver dedicado `sm6225.c` + `qcom,sm6225.h`)** antes de habilitar UFS o GPU. Detalle en [`SM6225_INTERCONNECT_AUDIT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/SM6225_INTERCONNECT_AUDIT.md).
5. **Fase E — Candidatos incrementales independientes y validación offline:**
   - Worktree independiente creado: [`/home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e7`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e7) (rama `khaje-core/sm6225-6.6-e7`, commit `458843a89`).
   - Ambos candidatos conservan **idénticos byte-a-byte** el `Image.gz` E5/E6 (`f70b1aa6...`), el initramfs interactivo E6 (`00c207b9...`), el DTBO E3-G (`2758b258...`) y el `cmdline`, modificando únicamente su subsistema aislado.

---

## 2. Estrategia actualizada: Candidato integrado `E7-TI` y referencias independientes

Para optimizar tiempo, cuota y número de flasheos, se ha preparado el candidato integrado **`E7-TI`** combinando en un único arranque de 60 minutos:
- **E6:** entorno interactivo Dual-ACM (`/dev/ttyACM0` telemetría + `/dev/ttyACM1` consola restringida) y monitorización USB.
- **`E7-T`:** habilitación de `&tsens0` (`16` sensores on-die, IRQs directas GICv3 `SPI 275`/`190`).
- **`E7-I`:** habilitación de `&bimc`, `&config_noc` y `&system_noc` (`qnoc-sm6115`, `ap_owned=false`, `0` escrituras QoS MMIO).

### Auditoría previa de conflictos `E7-T` ∩ `E7-I` ([`e7ti-conflict-audit.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/audit/e7ti-conflict-audit.txt))
- **Regiones MMIO activas en `/soc@0` (`18` auditadas):** **`0` solapamientos** (`system_noc` `0x01880000..0x018e01ff`, `config_noc` `0x01900000..0x019081ff`, `tsens0` `0x04410000..0x04410007` + `0x04411000..0x044111fe`, `bimc` `0x04480000..0x044fffff`).
- **Interrupciones GICv3:** `SPI 275 (0x113)` y `SPI 190 (0xbe)` pertenecen exclusivamente a `thermal-sensor@4411000`; los nodos Interconnect no usan IRQs. **`0` colisiones.**
- **Clocks, reguladores y consumidores:** `tsens0` no consume clocks ni reguladores; `system_noc`/`config_noc` comparten clocks `gcc` refcounted de forma estándar (`usb_axi`) y no tienen consumidores `interconnects = <...>` activos en este DTB (`Active interconnect consumers: []`). **`0` conflictos de dependencias.**
- **Mapa físico ABL y `libufdt` (4 motores):** `BOOT` `14 725 120 B` (`14.04 MiB` / `96 MiB`), DTB fusionado `76 455 B` (`used=72 585 B`, **margen `+3 870 B`**, `0` líneas diff DTS en `libufdt 780c3b0f`, Android 12, Android 15 y `fdtoverlay`), `kernel` y `ramdisk` idénticos byte-a-byte a E6 (`cmp` PASS).

### Tabla completa de candidatos validados offline (4/4 motores ABL/`libufdt` PASS)

| Candidato | Rol | Archivo BOOT (`14 725 120 B`) | SHA256 | Validación `libufdt` |
|---|---|---|---|---|
| **`E7-TI` (Integrado — Primario)** | **E6 + `E7-T` (TSENS) + `E7-I` (BIMC/CNOC/SNOC)** | [`boot-e7ti-integrated-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/candidates/boot-e7ti-integrated-linux-6.6.img) | **`60ebdb890c3c5bd5c86e019ec3adf33339f4c04184657e83648067e01cbb667c`** | **PASS (`+3 870 B` slack, `0` diff DTS)** |
| **E6 (Referencia independiente)** | Recuperación y aislamiento base | [`boot-e6-diag-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.27/candidate/boot-e6-diag-linux-6.6.img) | `b3fc0deb1ba151d17b80beef98a394fc434821bc785e66bc5528869b4f3bb9fe` | PASS físico (M7.27), `+3 870 B` slack |
| **`E7-T` (Referencia independiente)** | Aislamiento causal térmico (solo `&tsens0`) | [`boot-e7t-thermal-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/candidates/boot-e7t-thermal-linux-6.6.img) | `256245f73e1149257604065f835ad6c3bc3191e597e597265977f09bdf6316af` | **PASS (`+3 870 B` slack, `0` diff DTS)** |
| **`E7-I` (Referencia independiente)** | Aislamiento causal Interconnect (solo NoC) | [`boot-e7i-interconnect-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/candidates/boot-e7i-interconnect-linux-6.6.img) | `e794a8e6dfc42cfd70f44f1b5386ba90e4be5e84ce7583934286ca5795a4cd49` | **PASS (`+3 870 B` slack, `0` diff DTS)** |
| **`E7-U`** | *Condicional — NO creado* | — | — | Solo si la corrida de 60 min demuestra defecto USB |
| **DTBO (compartido)** | E3-G validado físicamente | [`dtbo-control-e3-g.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | Validado físicamente (M7.24–M7.27) |

---

## 3. Resultados de la prueba física integrada de 60 minutos (`E7-TI`, 2026-12-06 UTC)

Tras el preflight vivo (`HASH_PREFLIGHT=PASS`, batería **`83 %`**, `4.174 V`, `33.4 °C`, TSENS stock `38.2–40.9 °C`) y flasheo exclusivo de **`BOOT` = `boot-e7ti-integrated-linux-6.6.img`** (`60ebdb89...`) + **`DTBO` = `dtbo-control-e3-g.img`** (`2758b258...`) (`15:53:57Z` → `15:54:02Z`, `rc=0`), **`E7-TI` completó los 60 minutos integrados sin un solo incidente** ([`E6_EXTENDED_STABILITY_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/E6_EXTENDED_STABILITY_REPORT.md)):

- **Estabilidad USB y uptime real:** `Bus 003 Device 015` (`1d6b:0104`, `bcd=6.06`, `480 Mbps`) continuo durante **`61 min 50 s`** (`UPTIME_LIVE = 3 710.09 s`), **`0` desconexiones**, **`0` errores `EPROTO (-71)`** (superada limpiamente la ventana crítica `min 18–21`), **`35 997` IRQs `dwc3`**, **`701` tramas dinámicas** + `59` cabeceras estáticas en `/dev/ttyACM0`, `12/12` snapshots completos en `/dev/ttyACM1`.
- **Evolución térmica TSENS (`16/16` zonas):** Lecturas plausibles y frías durante toda la hora: **`34.7–36.6 °C`** (`min 0`) → **`32.8–34.7 °C`** (`min 15–21`) → **`34.7–36.3 °C`** (`min 60`, `CPU max = 36.3 °C`, `0` interrupciones térmicas en GICv3 `307`/`222`).
- **Interconnect (`BIMC`, `CNOC`, `SNOC`) y RPM:** `6/6` proveedores (`4480000.interconnect`, `1880000.interconnect`, `1900000.interconnect`, `interconnect-clk`, `interconnect-mmrt`, `interconnect-mmnrt`) enlazados a `qnoc-sm6115` (`rc=0`), **`glink-rpm = 215` IRQs** (vs `45` en E6), **`0` errores fatales NOC/XPU**, **`arm-smmu` faults = `0+0`**, **`0` dispositivos diferidos**. Se registró el parpadeo esperado del splash continuo de ABL (`mmrt_virt` bajo `icc_sync_state` con `mdss` deshabilitado) sin impacto en la estabilidad.
- **Memoria, clocks, reguladores y `dmesg`:** `MemAvailable = 3 435 596 kB` constante durante los 60 min (`0 B` de deriva), reguladores `l4=880 mV`/`l12=1704 mV`/`l15=3056 mV` constantes, y **`0` líneas de diferencia en `dmesg`** entre `min 0` y `min 60`.
- **Alcance y límites científicos:**
  - Registrado como **validación integrada inicial de E6 + TSENS + BIMC/CNOC/SNOC**, **sin atribuir causalidad individual** a ninguna modificación.
  - **No se declara Interconnect completamente funcional bajo carga:** el driver específico **Stage I2 (`sm6225.c` + `qcom,sm6225.h` con `MASTER_UFS_MEM=167`, `SLAVE_QHS_UFS_MEM_CFG=262`, `fab_gpu_vert 165/266` y `slv_bimc_snoc bw=8`)** sigue siendo obligatorio antes de habilitar UFS o GPU.
  - **No se crea `E7-U`** al no reproducirse `EPROTO (-71)`.
- **Estado posterior del dispositivo (`2026-12-06T17:07Z`):** Tras conservar `E7-TI` activo hasta la entrega de resultados (`16:59Z`, >64 min continuos en `Bus 003 Device 015`), y por instrucción explícita del propietario para realizar mapeo adicional en stock, se restauraron exclusivamente los respaldos originales **`4.19.157`** (`BOOT` `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` + `DTBO` `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b`, `heimdall flash` `rc=0`, `17:07:21Z`–`17:07:33Z`). Arranque verificado por ADB (`R58T43LK9LJ`, `4.19.157-perf #1 SMP PREEMPT aarch64`, batería `83 %`, `4.127 V`, `32.6 °C`).

Manifiestos verificados: [`MISSION_7_28_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/MISSION_7_28_SHA256SUMS.txt) y [`E7TI_60MIN_EVIDENCE_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e7ti-linux-6.6-test-2026-12-06/E7TI_60MIN_EVIDENCE_SHA256SUMS.txt).
