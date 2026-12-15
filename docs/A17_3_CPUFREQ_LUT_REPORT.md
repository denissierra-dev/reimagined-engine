# A17-3 — Auditoría CPUFreq / SM6225

**Fecha de corte:** 2026-12-15
**Estado:** `DUT-INCOMPLETE`; auditoría estática y compilación CI completadas, lectura física de Stock y comparación exacta de LUT pendientes.
**Alcance:** fuentes/dumps de DT existentes, candidato experimental separado y driver Linux 6.6. No se accedió a MMIO ni se modificaron OPPs/voltajes.

## Topología observada en DT Stock

El DT extraído de Stock (`first-boot/mission-7.16/stock-merged.dts`, derivado de la evidencia existente) describe el nodo `qcom,cpufreq-hw` con dos ventanas de 4 KiB: `0x0f521000` (`freq-domain0`) y `0x0f523000` (`freq-domain1`). Declara clocks `xo` y `alternate`, `qcom,no-accumulative-counter`, `qcom,max-lut-entries = <12>` y `#freq-domain-cells = <2>`.

Los ocho CPU nodes asignan CPUs 0–3 al índice de dominio 0 y CPUs 4–7 al índice 1. La evidencia disponible no contiene los valores de frecuencia/voltaje de cada fila ni capturas de `scaling_available_frequencies`, límites, governor o `time_in_state` tomadas del kernel Stock. Por tanto, no se inventan esos valores.

## Driver y compatibilidad

El candidato usa `drivers/cpufreq/qcom-cpufreq-hw.c` de Linux 6.6.163. El driver lee frecuencia desde offset `0x110`, voltaje desde `0x114`, con stride de 32 bytes. Decodifica `src[31:30]`, `L[7:0]`, core-count `[18:16]` y voltaje `[11:0]`; para `src != 0` calcula `xo_rate * L / 1000` kHz y para `src == 0` usa `alternate_rate / 2 / 1000`. El voltaje se convierte a µV multiplicando el campo por 1000. El código upstream usa máximo de 40 filas y no consume `qcom,max-lut-entries`; este detalle debe contrastarse con el hardware y el comportamiento del driver en el DUT antes de declarar aceptación.

`qcom_get_related_cpus()` compara el primer argumento de `qcom,freq-domain` con el índice del dominio. El DT Stock provee dos argumentos; el segundo es ignorado por este driver. Esto es compatible con la selección de dominio que implementa Linux 6.6, pero queda registrado como diferencia respecto de bindings upstream que suelen declarar una sola celda.

El DTB experimental se mantiene separado: `sm6225-samsung-a235m-a17-cpufreq.dts` hereda el DT E8 congelado y solo habilita `&cpufreq_hw`. No introduce OPPs ni tensiones. El DTB congelado y los candidatos previos no se alteraron.

GCC `49467366397` y Clang `49467385056` compilaron el DTB experimental; en ambos artefactos su SHA256 es `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e`. El tree y el símbolo de `CPU_FREQ_TIMES` se verificaron en los dos. Esto valida la compilación del candidato, no su registro ni el contenido físico de los LUT.

## LUT, lectura segura y conclusión

El DT Stock incluye un nodo `qcom,cpufreq-hw-debug`, pero los artefactos guardados no incluyen una salida runtime de ese nodo ni una interfaz segura que exponga las filas LUT completas. Los archivos de DT solo identifican registros y clocks: no son una lectura de sus valores. El intento histórico de captura Stock `first-boot/mission-7.28/live-stock-419/cpufreq-live.txt` contiene únicamente `adb: device 'R58T43LK9LJ' not found`, por tanto no aporta frecuencias ni estadísticas.

La verificación física exigida —dos políticas, frecuencias disponibles y máximas/mínimas, governors, estadísticas por política y `/proc/*/time_in_state`— requiere conectar el teléfono en Stock. No se harán lecturas MMIO directas ni escrituras. Si Stock solo expone frecuencias por sysfs, se compararán esas frecuencias observables con las del candidato y se documentará que eso no demuestra igualdad byte a byte de índices, fuentes, multiplicadores ni voltajes de las LUT.

**Resultado:** no puede afirmarse que las frecuencias extraídas de la LUT coincidan exactamente con Stock. Hasta recopilar evidencia en modo de solo lectura, CPUFreq queda `INCOMPLETE` y no se autoriza su validación física con el candidato.

## Referencias primarias

- [Linux 6.6 CPUFreq](https://docs.kernel.org/6.6/admin-guide/pm/cpufreq.html)
- [ACK Qualcomm CPUFreq HW driver](https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6/drivers/cpufreq/qcom-cpufreq-hw.c)
- [ACK Qualcomm CPUFreq HW DT binding](https://android.googlesource.com/kernel/common/+/refs/heads/upstream-master/Documentation/devicetree/bindings/cpufreq/cpufreq-qcom-hw.yaml)
- Evidencia local: `first-boot/mission-7.16/stock-merged.dts`, `running.dts`, `running.yaml`; candidato `worktrees/linux-6.6-e8-ft7b/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-a17-cpufreq.dts`.
