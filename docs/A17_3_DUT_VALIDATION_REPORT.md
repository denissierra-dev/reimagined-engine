# A17-3 — Informe de validación en SM-A235M

**Fecha de corte:** 2026-12-15
**Veredicto:** **`DUT-INCOMPLETE`**
**Estado físico de referencia:** SM-A235M confirmado en Stock Samsung `4.19.157-perf`; captura CPUFreq A17-3 en solo lectura completada. El candidato A17-3 no se ha arrancado ni flasheado y sus pruebas de runtime siguen pendientes.

## Seguridad y estado

- ADB identificó `R58T43LK9LJ`, `SM-A235M`, fingerprint Stock `samsung/a23ub/a23:11/RP1A.200720.012/A235MUBSFEZB1`; KernelSU root y SELinux `Enforcing`. La captura Stock de CPUFreq se hizo solo con lecturas de sysfs/proc y logs. No se enviaron escrituras, cargas controladas, reinicio ni flasheo.
- No se escribieron particiones, `userdata` ni `SUPER`; no se alteraron los candidatos congelados.
- UFS en validaciones previas se mantuvo RO. `QCOM_ICE` y `SCSI_UFS_CRYPTO` permanecen fuera de alcance/deshabilitados en candidato A17.
- Se trabajó offline en kernel y CI; la captura ADB solo leyó información. El veredicto no sustituye la validación del kernel candidato.

## Resultado de lectura Stock y límites

Stock muestra `policy0` CPUs `0–3` y `policy4` CPUs `4–7`, ambas con `qcom-cpufreq-hw` y `schedutil`. Frecuencias originales exportadas (kHz): policy0 `300000 691200 940800 1190400 1516800 1804800 1900800`; policy4 `300000 806400 1056000 1344000 1766400 2208000 2400000`. Los límites hardware son `300000–1900800` / `300000–2400000`; los límites scaling activos son `691200–1900800` / `1056000–2400000`. Governors disponibles: `conservative ondemand userspace powersave performance schedutil`.

`/proc/self/time_in_state` existe y enumera ambas tablas; `/sys/.../policy*/stats/*` no existe. No hay debugfs montado ni una interfaz LUT segura disponible. Por eso no puede certificarse coincidencia exacta de filas, fuente de clock, multiplicadores ni voltajes a partir de esta captura. Evidencia sin procesar: `first-boot/mission-a17-3/stock-cpufreq-capture.txt`, SHA256 `13d86795e705f9b374cb4ea302aea28efcdca95b8a71d5a8172a0d5db3d6e795`.

CI GCC `49467366397` y Clang `49467385056` terminaron en éxito sobre `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; sus artifacts, configuraciones, símbolos, módulos y SHA256 se verificaron localmente; el job GCC `devicetree` también pasó. El paso siguiente es revisar el preflight para arrancar el candidato experimental; se requiere autorización expresa antes del flasheo.

## Hallazgo de preflight de almacenamiento

El `boot.img` Stock de respaldo (`fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`) usa un ramdisk cuyo `fstab.default` monta `/data` desde `userdata` sin la opción `ro`; también contiene montajes de `metadata`, `cache`, `persist`, `efs`, `sec_efs` y `carrier` sin modo de solo lectura. La copia extraída y auditada está en `first-boot/mission-a17-3/preflight-stock-boot/fstab.default`, SHA256 `037d222ebbe3b22fb0725cd55e467bcda1af22e2ebaf99f32cbd5cfd51f39148`.

Por tanto, no se debe reutilizar sin cambios el ramdisk Stock en un arranque experimental bajo la restricción UFS RO. El preflight debe usar una ruta de diagnóstico/ramdisk que no monte ni escriba particiones UFS; su capacidad para las pruebas gráficas y tracefs debe quedar comprobada offline. Aún no se generó ni flasheó un BOOT A17-3.

## Plan tras revisión y autorización de flasheo

### CPUFreq experimental

Solo después del preflight y autorización: comprobar registro de ambos dominios y comparar las frecuencias sysfs candidatas con el baseline Stock documentado, transiciones bajo cargas acotadas, governors disponibles, progreso de `/proc/PID/time_in_state`, temperaturas y advertencias de hardware. Las pruebas de governor que requieren escribir sysfs no se ejecutarán sin autorización dentro del plan de pruebas.

### GPU Memory Accounting

Solo después del preflight: montar tracefs de forma temporal, leer `gpu_mem/gpu_mem_total`, probar tamaños GEM conocidos, múltiples contextos/files por PID, DMA-BUF compartido entre procesos, cierres concurrentes, liberación final a cero y consistencia del `pid=0` global único frente a snapshots atribuidos. Ejecutar pruebas Freedreno ES 3.2 y Turnip Vulkan después de comprobar la telemetría.

### Regresión y restauración

Repetir suites existentes de OpenUSB, OpenDisplay, OpenTouch, OpenGPU, GPU DVFS, OpenUFS (solo lectura), OpenPower, `DM_DEFAULT_KEY` y `UID_SYS_STATS`; detener ante la primera regresión crítica. Al final restaurar Stock según procedimiento registrado y verificar `8/8 EXACT MATCH`, SELinux Enforcing y pstore vacío.

## Resultado

La evidencia física A17-3 se limita a la captura Stock de solo lectura. No se ha probado el kernel candidato, GPU memory accounting ni regresiones. El resultado es **`DUT-INCOMPLETE`**, no `DUT-GO` ni `DUT-NO-GO`. Antes de arrancar el candidato se revisará el preflight y se pedirá autorización expresa de flasheo; todavía no se ha tocado `userdata`, SUPER ni candidatos congelados.
