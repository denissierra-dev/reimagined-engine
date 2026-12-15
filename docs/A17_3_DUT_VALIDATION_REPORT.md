# A17-3 — Informe de validación en SM-A235M

**Fecha de corte:** 2026-12-15
**Veredicto:** **`DUT-NO-GO` para el candidato GCC A17-3** (sin consola USB diagnóstica tras el flash; pruebas funcionales detenidas; Stock restaurado).
**Estado físico actual:** SM-A235M arranca LineageOS 23.2 GSI sobre kernel Stock Samsung `4.19.157-perf`; `boot_completed=1`, SELinux Enforcing, pstore vacío y verificación restaurada **8/8 EXACT MATCH**. A17-3-FIX1 etapa 1 pasó y etapa 2 falló; la etapa 3 no se flasheó.

## Seguridad y estado

- ADB identificó `R58T43LK9LJ`, `SM-A235M`, fingerprint Stock `samsung/a23ub/a23:11/RP1A.200720.012/A235MUBSFEZB1`; KernelSU root y SELinux `Enforcing`. La captura Stock de CPUFreq se hizo solo con lecturas de sysfs/proc y logs. No se enviaron escrituras, cargas controladas, reinicio ni flasheo.
- Se escribieron únicamente BOOT/DTBO experimentales y después se restauraron los respaldos Stock. No se escribieron `userdata`, SUPER ni ABL/bootloader; candidatos congelados intactos.
- UFS en validaciones previas se mantuvo RO. `QCOM_ICE` y `SCSI_UFS_CRYPTO` permanecen fuera de alcance/deshabilitados en candidato A17.
- Se trabajó offline en kernel y CI; la captura ADB solo leyó información. El veredicto no sustituye la validación del kernel candidato.

## Resultado de lectura Stock y límites

Stock muestra `policy0` CPUs `0–3` y `policy4` CPUs `4–7`, ambas con `qcom-cpufreq-hw` y `schedutil`. Frecuencias originales exportadas (kHz): policy0 `300000 691200 940800 1190400 1516800 1804800 1900800`; policy4 `300000 806400 1056000 1344000 1766400 2208000 2400000`. Los límites hardware son `300000–1900800` / `300000–2400000`; los límites scaling activos son `691200–1900800` / `1056000–2400000`. Governors disponibles: `conservative ondemand userspace powersave performance schedutil`.

`/proc/self/time_in_state` existe y enumera ambas tablas; `/sys/.../policy*/stats/*` no existe. No hay debugfs montado ni una interfaz LUT segura disponible. Por eso no puede certificarse coincidencia exacta de filas, fuente de clock, multiplicadores ni voltajes a partir de esta captura. Evidencia sin procesar: `first-boot/mission-a17-3/stock-cpufreq-capture.txt`, SHA256 `13d86795e705f9b374cb4ea302aea28efcdca95b8a71d5a8172a0d5db3d6e795`.

CI GCC `49467366397` y Clang `49467385056` terminaron en éxito sobre `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; sus artifacts, configuraciones, símbolos, módulos y SHA256 se verificaron localmente; el job GCC `devicetree` también pasó. El kernel no se recompiló. Se preparó el BOOT GCC A17-3 offline y queda pendiente la autorización expresa antes de flashearlo.

## Hallazgo de preflight de almacenamiento

El `boot.img` Stock de respaldo (`fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`) usa un ramdisk cuyo `fstab.default` monta `/data` desde `userdata` sin la opción `ro`; también contiene montajes de `metadata`, `cache`, `persist`, `efs`, `sec_efs` y `carrier` sin modo de solo lectura. La copia extraída y auditada está en `first-boot/mission-a17-3/preflight-stock-boot/fstab.default`, SHA256 `037d222ebbe3b22fb0725cd55e467bcda1af22e2ebaf99f32cbd5cfd51f39148`.

Por tanto, no se reutilizó el ramdisk Stock. El candidato hereda el initramfs diagnóstico validado de A17-2, extraído de `first-boot/mission-a17-2/private-candidate/initramfs-a17-2-dut-validation-private.cpio.xz`; los 27 ficheros heredados distintos de `/init` se compararon byte por byte. El nuevo PID 1 monta solo `devtmpfs`/`tmpfs`, `proc`, `sysfs`, `debugfs`, `tracefs`, `configfs` y `pstore`; el cpio no contiene fstab ni rutas/archivos de userdata, system, vendor o block. UFS permanece sin montar; `ufs_ro_verify` no se ejecuta automáticamente.

BOOT GCC preparado: `first-boot/mission-a17-3/private-candidate/boot-a17-3-gcc-cpufreq-experimental-private-linux-6.6.img`, tamaño `26,021,888` bytes, SHA256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`. `/proc/partitions` leído en Stock dio BOOT `96 MiB` (sda25, `100,663,296` B) y DTBO `8 MiB` (sda33, `8,388,608` B); los respaldos Stock tienen esos tamaños y hashes conocidos. El round-trip del BOOT pasó `3/3 cmp`, pero el gate de compatibilidad DTBO **falló** y por eso no se flasheó.

El último hash vivo registrado para DTBO (`9d490f7e…`, exacto al respaldo) es de 2026-12-12; no se pudo releer el bloque en esta sesión porque SELinux denegó el acceso desde el dominio KernelSU. Los logs previos muestran `androidboot.dtbo_idx=1`. El overlay Entry 1 del respaldo tiene `qcom,msm-id=<0x206 0x10000>` y `qcom,board-id=<0x10022 0x09>`, iguales a los IDs del DTB candidato, pero contiene fixups externos a `bolero`. El DTB autorizado carece de `/__symbols__`; `fdtoverlay` falla con `FDT_ERR_BADOFFSET`. Un DTB temporal del mismo DTS compilado con `-@` tampoco define el nodo/símbolo `bolero` y falla con `FDT_ERR_NOTFOUND`. Como control, el mismo overlay sí se aplica al DTB del respaldo Stock, que contiene el símbolo y nodo `bolero`. Evidencia: `first-boot/mission-a17-3/preflight-physical/dtbo-compatibility.log`. **La base DTB candidata es incompatible con DTBO Entry 1; el flash quedó bloqueado.**

El Stock actual observado tenía `/data`, `metadata`, `cache`, `persist` y `efs` montados RW. SELinux también negó la lectura de los flags `ro` de los dispositivos de bloque; no se cambió SELinux ni se alteraron montajes. El initramfs A17-3 no monta particiones físicas, pero aún no se probó en el DUT. El teléfono se desconectó de ADB antes de finalizar el gate. No hubo flash, reboot ni escrituras.

Preflight y hashes: `first-boot/mission-a17-3/preflight-a17-3-boot/`. El candidato no incluye ni modifica DTBO. El procedimiento de recuperación Stock disponible sigue siendo flashear los respaldos `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img` (SHA256 `fdf58351…`) y `dtbo.img` (SHA256 `9d490f7e…`), y después comprobar `8/8 EXACT MATCH`; no se ejecutó porque no hubo flasheo.

## Plan tras revisión y autorización de flasheo

### CPUFreq experimental

Tras autorización: comprobar registro de ambos dominios y cotejar los siete valores por policy con Stock. `cpufreq_load 0 10` y `cpufreq_load 4 10` generan carga acotada fijada por afinidad y permiten observar transiciones y `/proc/self/time_in_state`; la afinidad se restaura automáticamente. No fuerzan frecuencias. Las pruebas de governor que escriben sysfs requieren autorización específica dentro del plan de pruebas.

### GPU Memory Accounting

Tras autorización: `gpu_mem_trace start`, `gpu_mem_account_probe`, lectura de trace y `gpu_mem_trace stop`; luego probar varios procesos, imports DMA-BUF, liberación a cero y snapshots gpuservice. El probe incluido cubre dos archivos DRM/import en un PID, no cierres concurrentes/cross-PID por sí solo. Ejecutar Freedreno ES 3.2 y Turnip Vulkan después de comprobar telemetría.

### Regresión y restauración

Repetir suites existentes de OpenUSB, OpenDisplay, OpenTouch, OpenGPU, GPU DVFS, OpenUFS (solo lectura), OpenPower, `DM_DEFAULT_KEY` y `UID_SYS_STATS`; detener ante la primera regresión crítica. Al final restaurar Stock según procedimiento registrado y verificar `8/8 EXACT MATCH`, SELinux Enforcing y pstore vacío.

## Resultado

El candidato GCC A17-3 no proporcionó ADB ni consola ACM después del reinicio. Se detuvieron CPUFreq, GPU accounting y todas las suites de regresión. Se restauraron BOOT/DTBO Stock; el dispositivo arrancó 4.19.157-perf. **Veredicto: `DUT-NO-GO` para este candidato**. La comparación actual está en `first-boot/mission-a17-3/logs/dut-gcc-e3-g/stock-8of8-comparison.txt` y da `8/8 EXACT MATCH`; `boot_completed=1`, SELinux Enforcing y pstore vacío. La causa del fallo experimental no queda demostrada. El análisis está en `docs/A17_3_FAILURE_ISOLATION.md`.

## Actualización tras FIX1 y preparación de variante GPU (2026-12-15)

FIX1 etapa 1 (kernel GCC A17-3 + DTB E8 + initramfs A17-2) arrancó y pasó las comprobaciones básicas. Etapa 2 cambió solo el DTB para habilitar qcom-cpufreq-hw y no enumeró ADB/ACM tras 28 s; etapa 3 no se flasheó. Esto aísla el disparador observado a la activación del DTB CPUFreq o su interacción con el kernel, pero no prueba la causa interna ni proporciona dmesg del fallo. Stock se restauró y **la verificación completa 8/8 se repitió** después: `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`.

Para probar GPU accounting independientemente de esa activación se preparó BOOT `first-boot/mission-a17-3-fix1/gpu-accounting-e8dtb-a17-3ramdisk/boot.img`, SHA256 `ad822a5d11888f2882f66739f6b45f20a84b247b3bd641cae0d6a669f477e9ae`. Mantiene kernel A17-3 y DTB E8 de etapa 1, cambia únicamente al initramfs A17-3. Empaquetado verificado `3/3 cmp`; sin rebuild ni flash. Su validación física queda pendiente de autorización. No se modificó UFS; no se tocaron ABL, SUPER ni userdata.

## Addendum: preflight simplificado con DTBO E3-G de control (2026-12-15)

La incompatibilidad observada era específica del DTBO Stock Entry 1, que requiere `bolero`. A petición del propietario se probó el DTBO E3-G de control previamente validado, sin alterar su artefacto congelado. La Entry 1 extraída del contenedor Android DTBO coincide con el candidato en `compatible` (`samsung,a235m`, `qcom,sm6225`), MSM ID (`0x206/0x10000`) y board ID (`0x10022/0x09`); no contiene fixups externos. `fdtoverlay` la aplica al DTB GCC A17-3 y el resultado es idéntico byte por byte al DTB embebido. **Compatibilidad básica PASS para el par propuesto**; esto no sustituye la comprobación del selector activo en el DUT ni autoriza por sí mismo una escritura.

Par propuesto en esa etapa histórica: BOOT GCC A17-3 SHA-256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41` y DTBO E3-G control SHA-256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`. Ese BOOT se probó y su delta de DTB CPUFreq quedó aislado en FIX1; no volver a flashear ese BOOT. El 8/8 del 2026-12-12 quedó reemplazado por la verificación completa del 2026-12-15 documentada en `mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`.

## Incidente de arranque A17-3 — situación antes de restaurar (2026-12-15)

Con autorización expresa se flashearon únicamente BOOT GCC A17-3 (`26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`) y DTBO E3-G de control (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`). PIT confirmó BOOT 24,576 bloques (96 MiB) y DTBO 2,048 bloques (8 MiB). Heimdall confirmó `BOOT upload successful`, `DTBO upload successful` y reinició el DUT.

Después del reinicio, durante más de 30 s ADB no enumeró el SM-A235M, `lsusb` no mostró dispositivo Samsung y no aparecieron `/dev/ttyACM0/1`; por ello no fue posible iniciar la consola diagnóstica. Se detuvieron las pruebas antes de ejecutar cargas de CPU/GPU o regresiones. No se tocaron SUPER ni userdata. Stock tenía montajes `/data`, `/metadata` y `/cache` RW; no se accedió a ellos desde la sesión experimental.

**Estado en ese momento:** `DUT-INCOMPLETE`; no hubo consola de diagnóstico. La restauración posterior y el resultado actual están documentados abajo. Evidencias: `first-boot/mission-a17-3/logs/dut-gcc-e3-g/`.


## Recuperación Stock y aislamiento (2026-12-15)

La restauración limitada a BOOT/DTBO Stock pasó `8/8 EXACT MATCH`; el sistema reporta `boot_completed=1`, `4.19.157-perf`, SELinux Enforcing y pstore vacío. No se tocaron ABL/bootloader, SUPER ni userdata. A17-3 no entregó consola diagnóstica y sus pruebas no se ejecutaron. Ver [A17_3_FAILURE_ISOLATION.md](A17_3_FAILURE_ISOLATION.md) para el delta CPUFreq/GPU/initramfs y los límites de atribución causal.

## Reintento aislado GPU y estado de recuperación (2026-12-15)

El candidato `ad822a5d…` (kernel A17-3 + DTB E8 + initramfs A17-3) se flasheó junto al DTBO E3-G con autorización. El teléfono mostró el splash de Linux, pero no aparecieron ADB, el gadget USB Linux ni puertos ACM; no se obtuvo consola y se detuvieron las pruebas antes de ejecutar cargas. Se restauraron BOOT/DTBO de respaldo: sus SHA locales coincidieron con los valores Stock y Heimdall reportó ambas subidas exitosas. ADB confirmó `boot_completed=1`, `4.19.157-perf`, LineageOS 23.2 GSI, SELinux Enforcing y pstore vacío.

No se pudo repetir readback de los bloques para un nuevo 8/8: SELinux denegó su lectura aun con KernelSU root. Se mantuvo SELinux sin cambios. El último 8/8 completo previo sigue en `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`; la restauración más reciente se acredita por los artefactos de entrada exactos, Heimdall y el arranque Stock, no por un nuevo readback 8/8. No hubo escrituras a GPT, ABL, SUPER ni userdata. Logs: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/`.

El nuevo candidato para reintentar GPU accounting mantiene el kernel y DTB anteriores, pero vuelve al rootfs e init USB A17-2 validados y agrega solo comandos GPU manuales. BOOT `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57`; **no flasheado ni validado en DUT**. Host suite 107/107; el guard impide montar tracefs antes de Dual-ACM.

## Resultado DUT de la variante fdce2089 (2026-12-15)

La variante se flasheó con autorización junto al DTBO E3-G. Dual-ACM apareció; `gpu_tracefs_mount` se ejecutó manualmente y pasó; `gpu_mem_total` estaba accesible y la captura inició/detuvo correctamente. `gpu_info` confirmó Adreno 610, DRM/MSM minor 0, firmware cargado y runtime activo. El probe conocido falló en `GEM allocation ioctl` y tracefs registró 0 entradas. Se detuvieron las pruebas en ese primer fallo; no se intentaron otros tamaños, import/export, varios contextos, Freedreno, Turnip ni regresiones.

Stock BOOT/DTBO se restauraron desde los respaldos después de validar hashes y Heimdall confirmó ambas escrituras. Android volvió con `boot_completed=1`, kernel `4.19.157-perf`, LineageOS 23.2 GSI y SELinux Enforcing. No se hizo readback 8/8 posterior porque el acceso raw a bloques está bloqueado por SELinux; no se cambió la política. No se escribieron GPT, ABL, SUPER ni userdata. Evidencia completa: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/attempt-fdce2089-result.txt` y logs vecinos.

## A17-3-FIX1 — secuencia incremental preparada (2026-12-15)

Tres BOOT GCC se prepararon sin recompilar kernel, con E3-G constante: (1) kernel A17-3 + DTB E8 extraído del BOOT A17-2 físicamente probado + initramfs A17-2 validado, SHA b327c508…; (2) mismo kernel/initramfs y DTB CPUFreq A17-3, SHA b58a1eee…; (3) kernel + DTB CPUFreq + initramfs A17-3, SHA 26f078f4…. La tercera imagen reproduce el candidato que no expuso consola. Los tres paquetes pasaron desempaquetado y cmp exacto 3/3. No se flashearon. Preflight completo: first-boot/mission-a17-3-fix1/PREFLIGHT.md.

La recuperación Stock sigue limitada a BOOT/DTBO y al control 8/8. El initramfs diagnóstico deniega reboot; entre etapas que arranquen se requiere Download Mode físico para aplicar el siguiente BOOT. Se solicita autorización para ejecutar esta secuencia escalonada, detenerse ante la primera falla y restaurar Stock.

## A17-3-FIX1 — resultado físico (2026-12-15)

La etapa 1 (kernel GCC A17-3 + DTB E8 conocido + initramfs A17-2) pasó enumeración y comprobaciones básicas. La etapa 2 cambió solo el DTB al CPUFreq A17-3 y no expuso ADB/ACM tras 28 s; se detuvo la secuencia y no se flasheó etapa 3. Esto aísla el disparador al DTB CPUFreq habilitado o su interacción con el kernel, sin identificar el mecanismo. Se restauraron BOOT/DTBO y ADB verificó LineageOS 23.2 GSI sobre kernel 4.19.157-perf; después se completó una verificación nueva **8/8 EXACT MATCH**. Informe: docs/A17_3_FIX1_REPORT.md.


---

## Actualización Final — Aislamiento CPUFreq, GPU Accounting PASS y Congelación `a17-3-backports-dut-go` (2026-12-15)

1. **GPU Memory Accounting (`6b5b97c2...`) — PASS completo en silicio:**
   - Causa raíz de `fdce2089`: `cmd_gpu_mem_account_probe` pasaba `flags=0` a `DRM_IOCTL_MSM_GEM_NEW`, rechazado con `-EINVAL` (`-22`) en `msm_gem_new_impl()` (`msm_gem.c:1358-1370`); `msm_gem_open()` no tenía fallo.
   - Tras corregir a `G_MSM_BO_WC` sin recompilar el kernel (`6b5b97c2...`): `gpu_probe_submit` (`12` eventos `0→12288→0`), `gpu_mem_account_probe` (`8` eventos, export/import PRIME sin doble conteo `0→4096→12288→8192→0`), Freedreno ES 3.2 `gpu_3d_test` (`144` eventos, pico `29 843 456 B`) y Turnip Vulkan `gpu_vk_test` (`20` eventos `0→176128→0`) pasaron con `0` fallos SMMU. Logs: `first-boot/mission-a17-3-fix1/logs/gpu-accounting-v2/`.
2. **Aislamiento de la falla de arranque CPUFreq y descarte de la variante modular (`=m`):**
   - `/proc/last_kmsg` tras `44b64ff0...` demostró que el fallo de `44b64ff0` (y de A17-3 `26f078f4` / FIX1 Etapa 2 `b58a1eee`) ocurrió **dentro de ABL (`Error: Dtb overlay failed`)** porque `sm6225-samsung-a235m-a17-cpufreq.dtb` (`8479877a...`, `62 693 B`) había sido compilado sin `-@` (`/__symbols__`).
   - Recompilado exclusivamente el DTB con `DTC_FLAGS="-@"` (`628d395e...`, `81 506 B`, `276` símbolos `/__symbols__`, `0` diferencias funcionales; `libufdt 780c3b0f` + `E3-G` PASS con `+3 870 B` slack) y corregido el workflow CI (`e9b352f` en `ci/a17-3-cpufreq-module-diagnostic`).
   - **Pruebas de aislamiento:**
     - `1c16145d...` (kernel modular `=m` + DTB `-@`) y **Candidato A** (`d67dc4b0...`, kernel modular `=m` + DTB `E8`): ambos superaron ABL (`Apply Overlay` + `Exit EBS`), pero **no enumeraron Dual-ACM** tras 45 s; falla aislada en el build modular `CONFIG_ARM_QCOM_CPUFREQ_HW=m`.
     - **Candidato B** (`42802314...`, kernel GCC integrado `=y` `ecdb577f...` + DTB CPUFreq `-@` `628d395e...` + initramfs GPU v2 `35df9288...`): **ARRANQUE Y VALIDACIÓN PASS** (`Dual-ACM` `23 s`, `deferred: 0`, `0` fallos SMMU/NOC/XPU).
3. **Validación CPUFreq (`14/14` frecuencias Stock) y `4/4` backports en Candidato B (`42802314...`):**
   - `policy0` (`0–3`, `qcom-cpufreq-hw`, `schedutil`): `300000 691200 940800 1190400 1516800 1804800 1900800` (**7/7 exacto a Stock**).
   - `policy4` (`4–7`, `qcom-cpufreq-hw`, `schedutil`): `300000 806400 1056000 1344000 1766400 2208000 2400000` (**7/7 exacto a Stock**).
   - `CPU_FREQ_TIMES_TEST: PASS` (`/proc/self/time_in_state` y `policy*/stats/time_in_state` activos bajo carga en `cpu0` y `cpu4`), junto con `DM_DEFAULT_KEY_TEST: PASS`, `UID_SYS_STATS_TEST: PASS` y `TRACE_GPU_MEM_TEST: EVENT_PRESENT`.
   - Logs: `first-boot/mission-a17-3-fix1/logs/cpufreq-isolation/candB/`.
4. **Congelación y Restauración Stock:**
   - Candidato B congelado como etiqueta **`a17-3-backports-dut-go`** en `first-boot/mission-a17-3-backports-dut-go/` (`chmod 0444`, SHA-256 `42802314...`) y en Git (kernel `2cf39cf8c`, CI `04fd343`).
   - Stock `4.19.157-perf` (`fdf58351...` / `9d490f7e...`) restaurado y verificado por ADB (`SELinux Enforcing`).
   - **Pendientes declarados honestamente:** regresión conjunta completa sobre `42802314...` (OpenDisplay 90 Hz, OpenTouch, GPU DVFS 6/6, OpenUFS RO, OpenPower), validación física de Clang/LLVM (`49467385056`) e integración Android 17 con `OpenAndroid-A23` ([A17_3_OPENANDROID_A23_HANDOFF.md](A17_3_OPENANDROID_A23_HANDOFF.md)).
