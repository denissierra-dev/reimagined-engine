# A17-3 — Auditoría CPUFreq / SM6225

**Fecha de corte:** 2026-12-15
**Estado físico A17-3:** `DUT-NO-GO` (el candidato no expuso consola USB; Stock restaurado y 8/8); candidato GCC A17-3 empaquetado y auditado offline. Cotejo físico de frecuencias y coincidencia exacta de LUT siguen pendientes.
**Alcance:** fuentes/dumps de DT existentes, candidato experimental separado y driver Linux 6.6. No se accedió a MMIO ni se modificaron OPPs/voltajes.

## Topología observada en DT Stock

El DT extraído de Stock (`first-boot/mission-7.16/stock-merged.dts`, derivado de la evidencia existente) describe el nodo `qcom,cpufreq-hw` con dos ventanas de 4 KiB: `0x0f521000` (`freq-domain0`) y `0x0f523000` (`freq-domain1`). Declara clocks `xo` y `alternate`, `qcom,no-accumulative-counter`, `qcom,max-lut-entries = <12>` y `#freq-domain-cells = <2>`.

Los ocho CPU nodes asignan CPUs 0–3 al índice de dominio 0 y CPUs 4–7 al índice 1. El DT no contiene los valores de frecuencia/voltaje de cada fila LUT. La captura Stock en sysfs se presenta en la sección siguiente; no permite recuperar los campos binarios de las filas.

## Captura física Stock (ADB solo lectura)

El 2026-12-15, el SM-A235M conectado reportó kernel `4.19.157-perf`, build `samsung/a23ub/a23:11/RP1A.200720.012/A235MUBSFEZB1`, KernelSU root (`uid=0`) y SELinux `Enforcing`. Los ocho CPUs estaban online. Los `physical_package_id` agrupan 0–3 y 4–7; las capacidades observadas son `506` y `1024`, respectivamente. La evidencia ADB íntegra está en `first-boot/mission-a17-3/stock-cpufreq-capture.txt`.

| Política | CPUs relacionados | Driver / governor | Frecuencias disponibles (kHz) | Rango hardware (kHz) | Límites activos (kHz) |
|---|---|---|---|---|---|
| `policy0` | `0 1 2 3` | `qcom-cpufreq-hw` / `schedutil` | `300000 691200 940800 1190400 1516800 1804800 1900800` | `300000–1900800` | `691200–1900800` |
| `policy4` | `4 5 6 7` | `qcom-cpufreq-hw` / `schedutil` | `300000 806400 1056000 1344000 1766400 2208000 2400000` | `300000–2400000` | `1056000–2400000` |

Ambas políticas enumeran `conservative ondemand userspace powersave performance schedutil`. El `cpuinfo_cur_freq` leído en esa captura fue `691200` para policy0 y `2400000` para policy4; es solo una muestra instantánea. `cpuinfo_transition_latency` reporta `0`. No se cambiaron governor ni límites.

Los ficheros `policy{0,4}/stats/{total_trans,time_in_state,trans_table}` no existen en este Stock. En cambio, `/proc/self/time_in_state` sí se leyó y lista las siete frecuencias por cada clúster con contadores pequeños del proceso de captura. Es una muestra de disponibilidad de la interfaz, no una medición bajo carga ni una comparación temporal controlada. Las zonas térmicas `cpu-1-*`, `cpuss-*` y `hepta-cpu-max-step` reportaron aproximadamente `37.0–39.7 °C` durante esta captura; no se aplicó carga ni se alteró governor.

## Driver y compatibilidad

El candidato usa `drivers/cpufreq/qcom-cpufreq-hw.c` de Linux 6.6.163. El driver lee frecuencia desde offset `0x110`, voltaje desde `0x114`, con stride de 32 bytes. Decodifica `src[31:30]`, `L[7:0]`, core-count `[18:16]` y voltaje `[11:0]`; para `src != 0` calcula `xo_rate * L / 1000` kHz y para `src == 0` usa `alternate_rate / 2 / 1000`. El voltaje se convierte a µV multiplicando el campo por 1000. El código upstream usa máximo de 40 filas y no consume `qcom,max-lut-entries`; este detalle debe contrastarse con el hardware y el comportamiento del driver en el DUT antes de declarar aceptación.

`qcom_get_related_cpus()` compara el primer argumento de `qcom,freq-domain` con el índice del dominio. El DT Stock provee dos argumentos; el segundo es ignorado por este driver. Esto es compatible con la selección de dominio que implementa Linux 6.6, pero queda registrado como diferencia respecto de bindings upstream que suelen declarar una sola celda.

El DTB experimental se mantiene separado: `sm6225-samsung-a235m-a17-cpufreq.dts` hereda el DT E8 congelado y solo habilita `&cpufreq_hw`. No introduce OPPs ni tensiones. El DTB congelado y los candidatos previos no se alteraron.

GCC `49467366397` y Clang `49467385056` compilaron el DTB experimental; en ambos artefactos su SHA256 es `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e`. El tree y el símbolo de `CPU_FREQ_TIMES` se verificaron en los dos. Esto valida la compilación del candidato, no su registro ni el contenido físico de los LUT.

## LUT, lectura segura y conclusión

El DT Stock incluye un nodo `qcom,cpufreq-hw-debug`, pero en la captura ADB de esta ronda no hay debugfs montado ni existe `/sys/kernel/debug`; tampoco apareció una interfaz de filas LUT en los sysfs de policy. El DT y sus nodos debug identifican registros/clocks, no sus valores leídos. La captura histórica `first-boot/mission-7.28/live-stock-419/cpufreq-live.txt` solo decía que ADB no encontraba el dispositivo; la evidencia nueva ahora aporta las tablas de frecuencias sysfs.

La captura Stock confirma ambos dominios, frecuencias sysfs, límites, governors disponibles, governor activo y `/proc/self/time_in_state`; no ofrece estadísticas `policy/stats` ni un lector LUT seguro. Esto demuestra las frecuencias originales que exporta el driver Stock, pero no permite reconstruir ni comparar filas LUT, índices, fuentes, multiplicadores o voltajes. No se afirma coincidencia exacta. Después de revisar esta captura, una prueba autorizada del candidato podría cotejar sus frecuencias exportadas con estas tablas; aun así no probaría igualdad eléctrica completa sin interfaz LUT legible. No se hicieron lecturas MMIO directas ni escrituras.

**Resultado:** baseline Stock en sysfs capturado; frecuencia observable disponible para cotejo posterior. No puede afirmarse que las frecuencias decodificadas de las filas LUT coincidan exactamente con Stock porque no existe interfaz de lectura LUT segura. CPUFreq permanece `INCOMPLETE`; no se ha arrancado el DTB experimental.

## Herramientas del candidato y matriz de cotejo

El initramfs A17-3 amplía el de diagnóstico A17-2 y añade `cpufreq_info` (policies `policy0`/`policy4`, driver, governors, límites, siete frecuencias, `/proc/self/time_in_state`) y `cpufreq_load <0|4> <1..30>`. La carga fija temporalmente el proceso PID 1 a CPU0 o CPU4 usando `sched_setaffinity`, limita el bucle a 30 s y restaura la afinidad; no escribe governor, límites, OPPs, voltajes ni MMIO. Debe ejecutarse solo en la sesión física autorizada, inspeccionando thermal/dmesg entre pruebas. `cpufreq_info` ejecutado después da los contadores acumulados del mismo proceso.

| Dominio/política | CPU de carga | Frecuencias Stock (kHz) que se cotejarán contra `scaling_available_frequencies` | Resultado candidato |
|---|---:|---|---|
| `policy0` | 0 | `300000`, `691200`, `940800`, `1190400`, `1516800`, `1804800`, `1900800` | Pendiente en DUT |
| `policy4` | 4 | `300000`, `806400`, `1056000`, `1344000`, `1766400`, `2208000`, `2400000` | Pendiente en DUT |

La carga controlada sirve para observar transiciones y `time_in_state`; no fuerza que el governor visite cada punto ni prueba la LUT eléctrica. No se declara equivalencia LUT exacta.

El paquete usa `Image.gz` GCC del artifact verificado `49467366397` y el DTB experimental separado `sm6225-samsung-a235m-a17-cpufreq.dtb` (SHA256 `8479877a…`). No se compiló de nuevo el kernel.

## Referencias primarias

- [Linux 6.6 CPUFreq](https://docs.kernel.org/6.6/admin-guide/pm/cpufreq.html)
- [ACK Qualcomm CPUFreq HW driver](https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6/drivers/cpufreq/qcom-cpufreq-hw.c)
- [ACK Qualcomm CPUFreq HW DT binding](https://android.googlesource.com/kernel/common/+/refs/heads/upstream-master/Documentation/devicetree/bindings/cpufreq/cpufreq-qcom-hw.yaml)
- Evidencia local: `first-boot/mission-7.16/stock-merged.dts`, `running.dts`, `running.yaml`; candidato `worktrees/linux-6.6-e8-ft7b/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-a17-cpufreq.dts`.


## Resultado físico de A17-3

El candidato no expuso consola diagnóstica tras el reinicio, por lo que CPUFreq no llegó a probarse en el DUT. Stock fue restaurado y pasó 8/8 EXACT MATCH. La causa no está demostrada; consultar `A17_3_FAILURE_ISOLATION.md` para el delta aislado.

## FIX1: prueba de activación y contraste 4.19/6.6

En FIX1, la etapa 1 arrancó usando kernel A17-3 con DTB E8; la etapa 2 conservó el mismo kernel e initramfs A17-2 y solo cambió al DTB que habilita `qcom,cpufreq-hw`. La etapa 2 no enumeró ADB/ACM en 28 s. Esto localiza el disparador observado en habilitar el nodo/driver, pero sin dmesg temprano ni pstore del intento fallido no demuestra si fue initcall/probe, lectura LUT, integración de clocks/OPP o la propia plataforma. No hay evidencia que permita atribuirlo a voltajes o decir que el LUT esté mal.

El código 4.19 Samsung/Qualcomm inspeccionado (`android-msm-redbull-4.19-t-beta-3`) y el driver ACK 6.6 usan para `qcom,cpufreq-hw` la interfaz standard de registros: enable `0x0`, frecuencia LUT `0x110`, voltaje LUT `0x114`, perf state `0x920`, stride de fila 32; la frecuencia se decodifica de XO×L o alternate/2 y el voltaje desde el campo de 12 bits. El DT Stock Qualcomm Khaje declara los mismos dos recursos, relojes `xo`/`alternate`, CPUs 0–3/4–7 y `qcom,no-accumulative-counter`. Es consistencia de interfaz fuente/DT; no constituye lectura ni igualdad comprobada de filas LUT del teléfono.

Hay diferencias de integración que merecen aislarse:

- El driver Samsung 4.19 registra el platform driver con `subsys_initcall`; el ACK 6.6 lo hace con `postcore_initcall`. En 6.6, el probe obtiene ambos relojes, comprueba CPU0, consulta ICC/OPP, mapea todos los dominios, registra clocks de dominio y luego registra CPUFreq. El registro de CPUFreq inicializa cada policy y lee sus LUT. Un orden de inicialización distinto puede cambiar qué proveedores existen cuando ocurre el probe; no se obtuvo log del intento fallido para confirmar defer/error/panic.
- En 4.19, `qcom_resources_init()` itera los CPU nodes, arma el mapa de dominio/CPUs y lee las LUT desde el probe; la inicialización por policy usa ese mapa. El código mantiene lógica de `max_cores`/boost y límites DCVS de esa rama. El 6.6 obtiene los recursos de dominio durante probe y en `cpu_init()` vuelve a leer enable/DCVS y la tabla, crea OPPs dinámicos cuando no hay OPP table DT y trata boost según su propia regla. Esas rutas no son idénticas aunque las bases/offsets standard coincidan.
- La prueba FIX1 cambió el DTB para poner el nodo en servicio. La falla por sí sola no prueba incompatibilidad entre LUT, una frecuencia específica, pines de reloj o el hardware; tampoco sabemos si el probe llegó a ejecutarse.

La captura Stock de referencia sí fija siete valores sysfs por policy (tabla arriba). Son la comparación funcional que se debe hacer si la policy 6.6 llega a registrarse. Aun si coinciden esos catorce valores, no se certifican los índices, la fuente de cada fila, multiplicadores ni voltajes binarios sin un lector LUT documentado/seguro.

### Activación diferida para capturar dmesg

Es técnicamente viable, pero **requiere un kernel de diagnóstico separado**: en el árbol 6.6 `CONFIG_ARM_QCOM_CPUFREQ_HW` es `tristate` y el candidato actual lo tiene `=y`, por lo que el driver se registra desde initcall antes de que PID 1 del initramfs pueda abrir ACM o enviar un snapshot. Cambiarlo a `=m` elimina ese probe automático. Preparé una copia aislada del initramfs A17-3 con la orden `cpufreq_probe_module`, que carga solo `/lib/modules/qcom-cpufreq-hw.ko` vía `finit_module`; el comando es manual y no admite argumentos/rutas. El initramfs fuente alternativo compiló a ELF AArch64 estático con `-Wall -Wextra -Werror` (SHA256 `9d5fcf225db21f45af0f0c3663ea81d0d4188a40db323649bcdc73de67af6166`). No se alteró el initramfs A17-3 normal ni BOOT de GPU.

La secuencia preparada pide al host guardar primero dmesg y el estado de platform devices/drivers; solo luego ordena la carga. La inserción es síncrona: si el probe bloquea o tumba el kernel, el host conservará el snapshot previo pero quizá no pueda recuperar uno posterior por ACM. El Makefile nuevo requiere el `.ko` exacto y lo instala con ruta fija. **El kernel modular y `qcom-cpufreq-hw.ko` no se han compilado y no hay BOOT listo para flash.** Necesita build independiente, `vermagic`/símbolos comprobados y empaquetado/round-trip. Nunca se debe usar `initcall_blacklist` como sustituto: impediría el registro del driver integrado sin ofrecer una vía de registro posterior. Diseño y fuentes: `first-boot/mission-a17-3-fix1/deferred-cpufreq/DEFERRED_PROBE.md`.

## Referencias primarias adicionales

- [Samsung/Qualcomm Linux 4.19 `qcom-cpufreq-hw.c`](https://android.googlesource.com/kernel/msm/+/refs/heads/android-msm-redbull-4.19-t-beta-3/drivers/cpufreq/qcom-cpufreq-hw.c)
- [Qualcomm Khaje DT, rama 4.19](https://android.googlesource.com/kernel/msm-extra/devicetree/+/refs/heads/android-msm-redbull-4.19-android13-qpr2-beta/qcom/khaje.dtsi)
- [ACK Linux 6.6 `qcom-cpufreq-hw.c`](https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6-2025-09/drivers/cpufreq/qcom-cpufreq-hw.c)
- [Linux 6.6 OPP/interconnect probe helper](https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6-2025-09/drivers/opp/of.c)

## Estado Stock después de FIX1

Stock fue recuperado y se completó la comparación fresca **8/8 EXACT MATCH** el 2026-12-15 (BOOT, DTBO y prefijos GPT de `sda`–`sdf`). Evidencia: `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`. El DUT queda en LineageOS 23.2 GSI sobre kernel Stock 4.19.157-perf; no se tocó ABL, SUPER ni userdata.
