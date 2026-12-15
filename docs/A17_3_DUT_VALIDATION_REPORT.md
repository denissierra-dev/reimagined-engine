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

CI GCC `49467366397` y Clang `49467385056` terminaron en éxito sobre `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; sus artifacts, configuraciones, símbolos, módulos y SHA256 se verificaron localmente; el job GCC `devicetree` también pasó. El kernel no se recompiló. Se preparó el BOOT GCC A17-3 offline y queda pendiente la autorización expresa antes de flashearlo.

## Hallazgo de preflight de almacenamiento

El `boot.img` Stock de respaldo (`fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`) usa un ramdisk cuyo `fstab.default` monta `/data` desde `userdata` sin la opción `ro`; también contiene montajes de `metadata`, `cache`, `persist`, `efs`, `sec_efs` y `carrier` sin modo de solo lectura. La copia extraída y auditada está en `first-boot/mission-a17-3/preflight-stock-boot/fstab.default`, SHA256 `037d222ebbe3b22fb0725cd55e467bcda1af22e2ebaf99f32cbd5cfd51f39148`.

Por tanto, no se reutilizó el ramdisk Stock. El candidato hereda el initramfs diagnóstico validado de A17-2, extraído de `first-boot/mission-a17-2/private-candidate/initramfs-a17-2-dut-validation-private.cpio.xz`; los 27 ficheros heredados distintos de `/init` se compararon byte por byte. El nuevo PID 1 monta solo `devtmpfs`/`tmpfs`, `proc`, `sysfs`, `debugfs`, `tracefs`, `configfs` y `pstore`; el cpio no contiene fstab ni rutas/archivos de userdata, system, vendor o block. UFS permanece sin montar; `ufs_ro_verify` no se ejecuta automáticamente.

BOOT GCC listo: `first-boot/mission-a17-3/private-candidate/boot-a17-3-gcc-cpufreq-experimental-private-linux-6.6.img`, tamaño `26,021,888` bytes (partición BOOT respaldada: `100,663,296` bytes), SHA256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`. Payload: `Image.gz` del artifact GCC `49467366397` (`ecdb577f…`), ramdisk A17-3 XZ (`a6a4e552…`) y DTB experimental CPUFreq (`8479877a…`). `unpack_bootimg` seguido de `cmp` validó exactamente kernel, ramdisk y DTB (`3/3`); offsets conservan header v2, pagesize 4096, base 0, kernel `0x8000`, ramdisk `0x02000000`, tags `0x01e00000` y DTB `0x01f00000`. No se hizo reboot ni flash. El ramdisk GCC de diagnóstico se mantiene separado del candidato Clang; no se volvió a ejecutar CI.

Preflight y hashes: `first-boot/mission-a17-3/preflight-a17-3-boot/`. El candidato no incluye ni modifica DTBO. El procedimiento de recuperación Stock disponible sigue siendo flashear los respaldos `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img` (SHA256 `fdf58351…`) y `dtbo.img` (SHA256 `9d490f7e…`), y después comprobar `8/8 EXACT MATCH`; no se ejecutó porque no hubo flasheo.

## Plan tras revisión y autorización de flasheo

### CPUFreq experimental

Tras autorización: comprobar registro de ambos dominios y cotejar los siete valores por policy con Stock. `cpufreq_load 0 10` y `cpufreq_load 4 10` generan carga acotada fijada por afinidad y permiten observar transiciones y `/proc/self/time_in_state`; la afinidad se restaura automáticamente. No fuerzan frecuencias. Las pruebas de governor que escriben sysfs requieren autorización específica dentro del plan de pruebas.

### GPU Memory Accounting

Tras autorización: `gpu_mem_trace start`, `gpu_mem_account_probe`, lectura de trace y `gpu_mem_trace stop`; luego probar varios procesos, imports DMA-BUF, liberación a cero y snapshots gpuservice. El probe incluido cubre dos archivos DRM/import en un PID, no cierres concurrentes/cross-PID por sí solo. Ejecutar Freedreno ES 3.2 y Turnip Vulkan después de comprobar telemetría.

### Regresión y restauración

Repetir suites existentes de OpenUSB, OpenDisplay, OpenTouch, OpenGPU, GPU DVFS, OpenUFS (solo lectura), OpenPower, `DM_DEFAULT_KEY` y `UID_SYS_STATS`; detener ante la primera regresión crítica. Al final restaurar Stock según procedimiento registrado y verificar `8/8 EXACT MATCH`, SELinux Enforcing y pstore vacío.

## Resultado

La evidencia física A17-3 se limita a la captura Stock de solo lectura. El paquete superó el preflight offline, pero no se ha arrancado ni probado físicamente; LUT exacto, transiciones, accounting GPU en runtime y regresiones siguen pendientes. El resultado es **`DUT-INCOMPLETE`**, no `DUT-GO` ni `DUT-NO-GO`. `userdata`, SUPER, DTBO y candidatos congelados siguen intactos.
