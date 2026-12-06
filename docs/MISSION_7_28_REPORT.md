# MISIÓN 7.28 — E6 Stability & SM6225 Core Hardware — Informe Maestro de Preparación

**Fecha de preparación:** 2026-12-06 UTC  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`, actualmente restaurado y verificado en Stock `4.19.157-perf`)  
**Estado de la misión:** **PREPARACIÓN INTEGRAL (FASES A–E) Y VALIDACIÓN OFFLINE COMPLETADAS — LISTO PARA EJECUCIÓN FÍSICA AUTORIZADA EN LA PRÓXIMA SESIÓN**

> [!IMPORTANT]
> **No se ha flasheado ningún candidato** durante esta preparación. Las referencias inmutables **E4 (`14/14`)**, **E5 (`20/20`)**, **E6 (`27/27`)** y los respaldos originales **`4.19.157`** permanecen intactos. No se han habilitado UFS, pantalla, GPU ni módem.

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

## 3. Plan de ejecución integrada de 60 minutos y reglas científicas (pendiente de autorización)

1. **Arranque único autorizado con `E7-TI` + DTBO E3-G** y ejecución inmediata del harness ampliado [`e6_60min_stability_harness.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/harness/e6_60min_stability_harness.py) (`SELF_TEST=PASS`), recogiendo automáticamente en los minutos **`0, 5, 10, 15, 18, 19, 20, 21, 25, 30, 45 y 60`**:
   - Estabilidad USB continua, `UPTIME_LIVE`, eventos del host Fedora y cualquier error `EPROTO (-71)`.
   - Temperaturas de los 16 sensores TSENS (`thermal`, min/max/CPU max °C).
   - Estado de controladores Interconnect (`platform devices`, `dmesg grep interconnect/rpm/tsens`), IRQs `glink-rpm`, clocks y reguladores.
   - Interrupciones `dwc3`, fallos `arm-smmu`, `dmesg errors`, `dmesg tail 40` y `devices_deferred`.
2. **Restricciones estrictas:** Sin pruebas de estrés; no habilitar UFS, GPU, pantalla ni módem.
3. **Criterio científico:**
   - **Si `E7-TI` supera los 60 minutos:** se registra como **validación integrada inicial de los tres subsistemas**, **sin atribuir causalidad individual** a los cambios y **sin asumir compatibilidad completa de Interconnect bajo carga** (Stage I2 `sm6225.c` sigue siendo obligatorio antes de UFS/GPU).
   - **Si `E7-TI` falla:** se utilizan los candidatos independientes preservados (`E6`, `E7-T`, `E7-I`) para aislar la causa, previa autorización explícita.

**Solicitud de autorización:** Se solicita autorización explícita antes de flashear exclusivamente **`BOOT` = `boot-e7ti-integrated-linux-6.6.img`** (`60ebdb89...`) + **`DTBO` = `dtbo-control-e3-g.img`** (`2758b258...`).

Manifiesto completo: [`MISSION_7_28_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/MISSION_7_28_SHA256SUMS.txt).
