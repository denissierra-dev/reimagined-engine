# A17-3 — Informe de validación en SM-A235M

**Fecha de corte:** 2026-12-15
**Veredicto:** **`DUT-INCOMPLETE`**
**Estado físico de referencia:** última evidencia heredada indica Stock Samsung `4.19.157-perf` restaurado y `8/8 EXACT MATCH`; no se ha iniciado ninguna prueba A17-3 en DUT durante esta fase.

## Seguridad y estado

- El teléfono aún no se ha conectado para esta ronda. No se han ejecutado lecturas Stock en vivo, reinicios ni flasheos.
- No se escribieron particiones, `userdata` ni `SUPER`; no se alteraron los candidatos congelados.
- UFS en validaciones previas se mantuvo RO. `QCOM_ICE` y `SCSI_UFS_CRYPTO` permanecen fuera de alcance/deshabilitados en candidato A17.
- Se trabajó offline en kernel, documentación y CI. La conectividad del DUT se solicitará únicamente cuando ambos CI, artefactos y preflight estén revisados.

## Prerrequisitos que aún bloquean el preflight físico

1. CI GCC `49467366397` y Clang `49467385056` ya terminaron en éxito sobre `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; ambos artifacts/configuraciones, símbolos, módulos y SHA256 se verificaron localmente. El job GCC `devicetree` también pasó.
2. Falta la captura en Stock, solo lectura, de ambos dominios CPUFreq, políticas, frecuencias, límites, governors y estadísticas. No hay evidencia LUT segura guardada, así que sysfs por sí solo no permite declarar coincidencia exacta de las filas LUT.
3. Tras esa captura se revisará el preflight de la prueba experimental. No se realizará flash automáticamente; se pedirá autorización expresa con un resultado revisable antes de cualquier flasheo.

## Plan tras autorización

### Lectura Stock en solo lectura

Recoger dominios/policies, CPUs relacionadas, frecuencias disponibles/mínimas/máximas, governors, estadísticas, `time_in_state`, temperaturas y `dmesg`. Usar únicamente interfaces sysfs/proc/debugfs de solo lectura. No realizar MMIO directo. Si no hay un lector seguro de LUT, informar esa limitación y no afirmar coincidencia exacta.

### CPUFreq experimental

Solo después del preflight: comprobar registro de ambos dominios y correspondencia de frecuencias con Stock, transiciones bajo cargas acotadas, governors disponibles, progreso coherente de `/proc/PID/time_in_state`, temperaturas y advertencias de hardware.

### GPU Memory Accounting

Solo después del preflight: montar tracefs de forma temporal, leer `gpu_mem/gpu_mem_total`, probar tamaños GEM conocidos, múltiples contextos/files por PID, DMA-BUF compartido entre procesos, cierres concurrentes, liberación final a cero y consistencia del `pid=0` global único frente a snapshots atribuidos. Ejecutar pruebas Freedreno ES 3.2 y Turnip Vulkan después de comprobar la telemetría.

### Regresión y restauración

Repetir suites existentes de OpenUSB, OpenDisplay, OpenTouch, OpenGPU, GPU DVFS, OpenUFS (solo lectura), OpenPower, `DM_DEFAULT_KEY` y `UID_SYS_STATS`; detener ante la primera regresión crítica. Al final restaurar Stock según procedimiento registrado y verificar `8/8 EXACT MATCH`, SELinux Enforcing y pstore vacío.

## Resultado

No hay evidencia física A17-3. El resultado es **`DUT-INCOMPLETE`**, no `DUT-GO` ni `DUT-NO-GO`. CI está cerrado y validado; el siguiente paso es pedir al usuario que conecte el teléfono para adquirir Stock en modo de solo lectura. El flasheo requiere autorización separada tras revisar el preflight.
