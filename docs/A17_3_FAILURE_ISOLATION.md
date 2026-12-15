# A17-3 — recuperación y aislamiento del fallo físico

**Fecha:** 2026-12-15 · **DUT:** SM-A235M R58T43LK9LJ

## Recuperación comprobada

El flash A17-3 completó las subidas de BOOT y DTBO, pero el DUT no volvió a enumerar como ADB ni mostró los tty ACM de diagnóstico. Se detuvieron las pruebas. La restauración escribió únicamente BOOT y DTBO Stock. Luego ADB confirmó SM-A235M, boot_completed=1, Linux 4.19.157-perf, SELinux Enforcing y pstore vacío.

Se repitió la verificación de los ocho hashes: BOOT, DTBO y el prefijo de 24 KiB de cada dispositivo sda–sdf; los ocho coinciden exactamente con first-boot/mission-7.39.19/logs/stock_post_restore_verify.txt. Evidencia: first-boot/mission-a17-3/logs/dut-gcc-e3-g/stock-8of8-verification.txt, stock-8of8-comparison.txt y heimdall-stock-restore.log.

No se flashearon ABL/bootloader, SUPER ni userdata. La recuperación satisfactoria de Download Mode y el arranque Stock no aportan evidencia para atribuir la incidencia a ABL. Tampoco identifican qué parte del kernel experimental impidió la consola USB.

## Delta A17-3 aislado respecto del A17-2 probado físicamente

La base física A17-2 fue GCC CI 49386472931, kernel 6.6.163-00085-gb4005532f5a0, con los parches 9201–9207. El A17-3 GCC se compiló sobre tree a0168fdea5540240994c7a77ab189ed3b8f03036, HEAD 2cf39cf8c08809d0fdd91086d956e6a7e86231d3. El contraste de informes A17-2, .config y la serie de commits deja este delta:

| Área | Estado A17-2 probado | Delta nuevo/activo en A17-3 |
|---|---|---|
| CPU_FREQ_TIMES | El backport y CONFIG_CPU_FREQ_TIMES=y ya estaban presentes; el driver QCOM estaba compilado, pero no se registró política porque el DT E8 mantenía cpufreq_hw deshabilitado. /proc/self/time_in_state era 0 B. | Commit e26cbd7f6 / patch 9209 añade DTB A17 separado que habilita &cpufreq_hw. El código CPU_FREQ_TIMES no es una modificación nueva del kernel frente a A17-2; su ruta pasa a tener una policy activa. No añade OPP ni voltajes. |
| GPU Memory Accounting | TRACE_GPU_MEM estaba y; FTRACE no estaba configurado y no había productor DRM/MSM. No existía evento usable. | CONFIG_FTRACE/CONFIG_TRACING pasan a y; 1d58146bb / patch 9208 añade producer/hooks MSM; 56dc142b7 / 9210 agrega snapshots por PID; ad57ee02b / 9211 reserva bajo demanda; 96070ec81 / 9212 deduplica identidad DMA-BUF; 2cf39cf8c / 9213 ignora close no emparejado. Es el delta de código GPU principal respecto del A17-2 probado. |
| Tracefs en initramfs | No se montaba tracefs. | /init añade mount de tracefs antes de setup_usb_acm_gadget(); almacena rc_tracefs pero no aborta por error. |
| Herramientas initramfs | Diagnóstico A17-2. | Añade comandos manuales cpufreq_info/load, gpu_mem_trace y gpu_mem_account_probe; no se invocan durante el arranque. Los otros 27 ficheros heredados son iguales. |
| DTBO | Control E3-G ya validado en A17-2. | Se reutilizó el mismo artefacto E3-G. En la prueba offline el overlay fusionado no alteró los bytes del DTB embebido. |

Por lo tanto, CPU_FREQ_TIMES ya había superado la ruta de kernel básica en A17-2; lo que no se había probado era su uso con el driver CPUFreq activo en el DUT. El riesgo de arranque nuevo de CPUFreq se concentra en activar temprano qcom-cpufreq-hw mediante DT. El riesgo GPU sí incluye producer/hook nuevo y FTRACE habilitado.

El accounting GPU reside en callbacks msm_gem_open/close. Su probe manual no se ejecuta antes de la consola USB. La inicialización del driver DRM añade listas/mutex, pero no hay logs del kernel experimental que demuestren que el driver llegó a probe o que un handle GEM se abrió. Por estática, GPU accounting tiene menor relación directa con la ausencia de tty ACM que una falla temprana de kernel/DT o del montaje USB; no se descarta una interacción de DRM probe.

El GCC .config A17-3 contiene CONFIG_ARM_QCOM_CPUFREQ_HW=y, CONFIG_CPU_FREQ_TIMES=y, CONFIG_FTRACE=y, CONFIG_TRACING=y y CONFIG_TRACE_GPU_MEM=y. En el .config A17-2, CONFIG_CPU_FREQ_TIMES=y, CONFIG_ARM_QCOM_CPUFREQ_HW=y y CONFIG_TRACE_GPU_MEM=y, pero CONFIG_FTRACE no estaba configurado. Esta diferencia confirma que el driver CPUFreq solo cambió de habilitación por DT, mientras el stack trace GPU cambió tanto por tracing como por su productor.

## Límite de causalidad y resultado

No se obtuvo dmesg del kernel experimental ni registro pstore del intento fallido; el pstore vacío se observó después de restaurar Stock y no demuestra ausencia de panic previo. Por tanto, no se puede afirmar que la causa fuera CPUFreq, GPU accounting, tracefs, DTBO, USB gadget o ABL. La evidencia solo establece que después del flash del par experimental no se observó ADB/ACM, y que al restaurar únicamente BOOT/DTBO Stock el teléfono completó el arranque y pasó 8/8.

**Veredicto del candidato GCC A17-3:** DUT-NO-GO para aceptación física; CPUFreq, CPU_FREQ_TIMES, GPU accounting y regresiones no llegaron a probarse. Stock está restaurado y 8/8 EXACT MATCH actual. No se reintentará el flash. Cualquier bisección futura debe mantener E3-G constante y producir variantes independientes que habiliten por separado (1) tracefs/initramfs, (2) CPUFreq DT y CPU_FREQ_TIMES, y (3) GPU accounting; no inferir causalidad de la compilación CI.

## A17-3-FIX1 — secuencia incremental preparada (2026-12-15)

Tres BOOT GCC se prepararon sin recompilar kernel, con E3-G constante: (1) kernel A17-3 + DTB E8 extraído del BOOT A17-2 físicamente probado + initramfs A17-2 validado, SHA b327c508…; (2) mismo kernel/initramfs y DTB CPUFreq A17-3, SHA b58a1eee…; (3) kernel + DTB CPUFreq + initramfs A17-3, SHA 26f078f4…. La tercera imagen reproduce el candidato que no expuso consola. Los tres paquetes pasaron desempaquetado y cmp exacto 3/3. No se flashearon. Preflight completo: first-boot/mission-a17-3-fix1/PREFLIGHT.md.

La recuperación Stock sigue limitada a BOOT/DTBO y al control 8/8. El initramfs diagnóstico deniega reboot; entre etapas que arranquen se requiere Download Mode físico para aplicar el siguiente BOOT. Se solicita autorización para ejecutar esta secuencia escalonada, detenerse ante la primera falla y restaurar Stock.

## A17-3-FIX1 — resultado físico (2026-12-15)

La etapa 1 (kernel GCC A17-3 + DTB E8 conocido + initramfs A17-2) pasó enumeración y comprobaciones básicas. La etapa 2 cambió solo el DTB al CPUFreq A17-3 y no expuso ADB/ACM tras 28 s; se detuvo la secuencia y no se flasheó etapa 3. Esto aísla la falla al DTB CPUFreq habilitado o su interacción con el kernel. Se restauraron BOOT/DTBO y ADB verificó LineageOS 23.2 GSI sobre kernel 4.19.157-perf; la comparación 8/8 completa se repitió después, con PASS. Informe: docs/A17_3_FIX1_REPORT.md.

## Estado actualizado después de la secuencia (2026-12-15)

La verificación Stock 8/8 pendiente se completó después de FIX1: BOOT, DTBO y prefijos GPT sda–sdf dieron EXACT MATCH; `boot_completed=1`, SELinux Enforcing, pstore vacío. Evidencia vigente: `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`. Esto reemplaza las frases anteriores que decían “no se repitió 8/8”.

La etapa 1 queda preservada como base de arranque validada. Se preparó, sin flashear, BOOT con kernel A17-3 + el mismo DTB E8 + initramfs A17-3 para separar GPU accounting de la activación CPUFreq: SHA256 `ad822a5d11888f2882f66739f6b45f20a84b247b3bd641cae0d6a669f477e9ae`. No hay nueva evidencia DUT para accounting.

La comparación del driver Samsung/Qualcomm 4.19 y ACK 6.6 está en `A17_3_CPUFREQ_LUT_REPORT.md`. El delta de initcall/probe es real, pero la ausencia de dmesg impide identificar la causa del fallo; el resultado observado se mantiene limitado al DTB que activa `qcom-cpufreq-hw` o su interacción. Una captura previa al probe requiere una variante kernel separada con `CONFIG_ARM_QCOM_CPUFREQ_HW=m` y carga manual después de que ACM esté activo; el candidato actual usa `=y`. No se reconstruyó ni flasheó esa variante modular.

## Intento aislado GPU y corrección de consola (2026-12-15)

El BOOT `ad822a5d…` mantuvo kernel A17-3 y DTB E8, cambiando solo al initramfs A17-3. Después del flash, la pantalla mostró el splash Linux pero no enumeró ADB, gadget USB ni ttyACM. La secuencia de initramfs A17-3 sí difiere de A17-2 en que PID 1 monta tracefs antes de configurar Dual-ACM; dado que no hubo consola, no se pudo comprobar si esa diferencia causó el fallo. No se declara causalidad. No se ejecutaron pruebas GPU. Stock BOOT/DTBO se restauraron desde respaldos cuyos hashes locales se comprobaron y Heimdall confirmó ambas subidas; el sistema volvió con `boot_completed=1` y kernel `4.19.157-perf`.

La última lectura física de BOOT/DTBO/GPT fue bloqueada por SELinux (sin cambios a política), así que el estado de recuperación actual no se etiqueta como un nuevo readback `8/8`; el control completo previo se conserva en `stock-final-8of8-comparison.txt`. Detalle del intento y restauración: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/`.

Se preparó, sin flashear, `gpu-accounting-a17-2usb-initramfs/boot.img`, SHA256 `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57`. La nueva variante conserva byte por byte `init_main.c` de A17-2 y su rootfs completo, con el kernel A17-3 y DTB E8 sin cambios. GPU probe y tracefs se invocan manualmente; `gpu_tracefs_mount` verifica Dual-ACM/UDC/ttyGS1 y no se monta tracefs antes de ello. Host tests: 107 PASS; archivo de entrada/ramdisk/kernel/DTB desempaquetados: 3/3 exactos. Este candidato requiere autorización separada antes de escribir BOOT.

## Resultado del intento fdce2089

La variante nueva se probó bajo autorización. A diferencia del initramfs A17-3 anterior, se observaron gadget Linux `1d6b:0104` y ambos ACM; la secuencia A17-2 de inicio USB se conservó. `gpu_tracefs_mount` pasó solo después de Dual-ACM. DRM/MSM minor 0 y Adreno 610 inicializaron. La primera asignación del helper falló con `GEM allocation ioctl`; la traza terminó con 0 entradas. Por instrucción se detuvo ahí y no se ejecutaron pruebas GPU adicionales.

Esto separa el problema de enumeración del intento anterior: el init USB A17-2 y el montaje tracefs ya no bloquean la consola. El fallo actual está en el intento de crear el objeto GEM de prueba; al no existir objeto/evento no determina si el productor de accounting funciona. Stock BOOT/DTBO se restauraron y Android arrancó con kernel 4.19.157-perf. Hashes locales y uploads correctos; sin readback 8/8 nuevo por bloqueo SELinux. Evidencia: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/attempt-fdce2089-result.txt` y `gpu-mem-account-probe.txt`.
