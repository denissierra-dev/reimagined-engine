# A17-3 — Auditoría GPU Memory Accounting (DRM/MSM)

**Fecha de corte:** 2026-12-15
**Estado físico del candidato A17-3:** `DUT-NO-GO` (sin consola de diagnóstico tras el flash; Stock restaurado y 8/8). La auditoría estática y CI GCC/Clang pasaron; runtime y AOSP gpuservice no se pudieron probar en DUT.
**Kernel candidate:** commits `96070ec81` and `2cf39cf8c`; patches reproducibles `9212–9213`; tree `a0168fdea5540240994c7a77ab189ed3b8f03036`.

## Contrato de snapshots

El evento `gpu_mem_total(gpu_id, pid, size)` representa snapshots de bytes de asignaciones virtuales GPU. Para `pid > 0`, cada valor es el total de objetos GEM atribuidos a ese proceso. Si el mismo backing buffer está compartido entre procesos, cada proceso recibe su atribución completa (contabilidad atribuida, no física global). Para `pid=0`, este candidato emite el tamaño virtual global de identidades de backing únicas: el mismo GEM/DMA-BUF suma una vez aunque tenga múltiples handles, DRM files, contextos o importadores.

Esto difiere del contador global del productor ACK de referencia, que actualiza el total mediante `get_pages()/put_pages()` y por ello aproxima páginas residentes. El encabezado del tracepoint ACK documenta `size` como tamaño virtual; AOSP gpuservice mantiene snapshots por `(gpu_id,pid)` y elimina la entrada cuando recibe tamaño cero. El contrato corregido evita presentar páginas residentes globales junto a bytes virtuales por proceso bajo un mismo evento como si tuvieran igual semántica. El global de este candidato **no** representa RAM física residente ni un total de memoria física del sistema.

La implementación ACK enlazada mantiene `ctx_mem` en `drm_file->driver_priv` y emite el valor de ese contexto con el PID del archivo. Como el mapa AOSP conserva un solo valor por `(gpu_id,pid)`, varios `drm_file`/contextos del mismo PID pueden reemplazar snapshots entre sí. El diseño de este candidato mueve el acumulado a una tabla por `struct pid` en el dispositivo para que cada evento sea el total del proceso.

## Ciclo de vida y concurrencia revisados en código

- **Identidad:** GEM nativo usa `drm_gem_object *`; GEM importado usa `dma_buf *`. Así varios wrappers creados por imports del mismo DMA-BUF, incluso desde distintos `drm_file`, se deduplican por backing.
- **Vida de DMA-BUF:** la asignación de accounting retiene su propio `get_dma_buf()` y lo libera con `dma_buf_put()` al desaparecer el último handle observado. Las rutas de error liberan la referencia adquirida.
- **Múltiples contextos/archivos del mismo PID:** owner por `struct pid *` dentro de la asignación, con contador de handles; la suma por proceso cambia solo al primer handle y al último close para esa identidad.
- **Objetos compartidos entre PIDs:** cada `struct pid` mantiene su atribución virtual completa; el total global único aumenta una sola vez. PID se retiene con `get_pid()` mientras el registro existe, así que reutilización numérica de PID no fusiona procesos distintos.
- **Cierres concurrentes y orden:** la actualización de listas, referencias, contadores y llamadas tracepoint queda bajo `gpu_mem_lock`. El orden de snapshots sigue el orden serializado de cambios. Se detectan cierres sin owner/handles y discrepancias de tamaño con `WARN_ON_ONCE`; los decrementos validan el saldo y el global satura a cero ante inconsistencia en vez de producir underflow.
- **Liberación:** al último handle del PID se emite snapshot del PID, incluso `size=0`, y se libera la referencia PID; al último handle global se emite snapshot `pid=0` y se libera DMA-BUF/list record.
- **Cierre inválido:** si no hay allocation/owner o un contador de handles está a cero, se advierte y sale sin tocar ninguno de los contadores; no se aplica el decremento global tras un close no emparejado (patch 9213).
- **Errores de memoria:** records se reservan antes de publicar el nuevo snapshot; si falla una reserva, se revierten registros/referencias y no se aplica una atribución parcial.

La deduplicación opera por identidad del mismo objeto GEM o del mismo objeto `dma_buf`. Si un exporter externo crea dos objetos DMA-BUF distintos que aliasan páginas físicas idénticas, el kernel no ofrece una identidad universal portable para probar que son el mismo backing; el contador global reporta identidades virtuales únicas conocidas, no hace inspección de páginas físicas. Ese caso queda explícito como límite de la métrica y requiere validar los exporters concretos usados por Android.

El alcance corresponde a handles DRM observados por `msm_gem_open/close`; un DMA-BUF exportado y conservado externamente después de cerrar el último handle GEM no se sigue como “uso del PID original”. Esto coincide con el modelo de ownership por handles del productor ACK de referencia, pero debe confirmarse en integración. Tracefs puede perder eventos si el consumidor desborda su buffer; gpuservice debe validar disponibilidad y errores del pipeline.

## Diferencia entre bytes atribuidos y memoria física

`obj->size` mide el tamaño virtual del objeto GPU. No demuestra que sus páginas estén residentes, físicamente únicas o presentes simultáneamente en RAM. El valor positivo por PID puede repetirse para cada proceso que importe el objeto; esa repetición es intencional para atribución Android. El valor global `pid=0` deduplica la identidad GEM/DMA-BUF y no suma esas atribuciones por proceso. Aun así, “único global virtual” no equivale a medición de páginas residentes o de backing físico exacto; el nombre `total` es legado del tracepoint y el contrato queda documentado explícitamente.

## Estado de validación y siguientes pruebas

Los cambios compilaron localmente como `msm_gem.o`/`msm_drv.o` con el `.config` de build heredado; esa configuración no tenía `FTRACE/TRACING`, por lo que solo prueba compilación del objeto y no valida las opciones de trace. Después, GCC run `49467366397` y Clang run `49467385056` reconstruyeron `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; ambos artifacts contienen `CONFIG_TRACE_GPU_MEM=y`, `CONFIG_TRACING=y`, `CONFIG_FTRACE=y`, `msm_gem_open/close` y pasan localmente SHA256. Esto acredita compilación, no runtime. Runtime queda pendiente: múltiples contextos/file descriptors, DMA-BUF compartido entre archivos y procesos, liberación concurrente, reutilización PID, snapshots monotónicos/ordenados, cero al liberar y comparación contra gpuservice.

El primer artifact Clang (`49460721237`) omitió `.config` durante la subida aunque el manifiesto lo incluía. Se corrigió `upload-artifact` para incluir archivos ocultos; el artifact de la corrida final `49467385056` incluye `.config` y su manifiesto SHA se verifica completo. El anterior se conserva como evidencia histórica con esa limitación.

El initramfs A17-3 incluye `gpu_mem_trace <status|start|stop|read>` con control fijo del evento `gpu_mem/gpu_mem_total`; `start` detiene la captura, vacía el ring buffer con `O_TRUNC`, habilita el evento y vuelve a iniciar tracefs. Incluye `gpu_mem_account_probe`: crea objetos conocidos de 4 KiB y 8 KiB con dos archivos DRM del mismo PID, exporta/importa el de 4 KiB por DMA-BUF y cierra todos los handles/fds por rutas de cleanup. No envía comandos GPU. Esto prepara una prueba de varios archivos/contextos y deduplicación del import en un PID; no sustituye las pruebas cross-PID, cierres concurrentes ni gpuservice en DUT. El ring buffer y eventos perdidos deben controlarse al consumir snapshots.

La comparación de semántica confirma que AOSP gpuservice mantiene mapas de snapshots por GPU/PID; `size=0` elimina el registro. El candidato emite un total PID agregado. `pid=0` significa identidad virtual global única GEM/DMA-BUF en este candidato, no backing físico residente; no se suma a atribuciones por proceso ni se presenta como memoria física. No se ha demostrado identidad entre DMA-BUF distintos que aliasen las mismas páginas.

## Requisitos de integración para OpenAndroid-A23

- Montar tracefs y verificar que `gpu_mem/gpu_mem_total` está registrado con el kernel y producer DRM/MSM; confirmar que gpuservice puede consumirlo con la política SELinux correspondiente.
- El evento por PID es un snapshot completo agregado de todos sus DRM files/contexts. El consumidor AOSP indexa por `(gpu_id,pid)`, por lo que un valor parcial de contexto podría reemplazar el total; `size=0` al último GEM close debe retirar la entrada del proceso.
- Tratar `pid=0` como la métrica global virtual deduplicada del dispositivo. No sumarla a memoria física ni a las atribuciones por proceso; la atribución compartida por proceso puede sumar el mismo DMA-BUF en más de un PID intencionalmente.
- Para CPUFreq, enumerar políticas y frecuencias exportadas por sysfs únicamente tras el registro exitoso de `qcom-cpufreq-hw`; leer `/proc/<pid>/time_in_state` en función de esa tabla activa, sin hardcodear filas LUT.

El handoff Khaje para OpenAndroid-A23 está en `first-boot/mission-a17-2/A17_2_ANDROID_GRAPHICS_HANDOFF.md`. No se modificó el workspace OpenAndroid-A23.

## Referencias primarias

- [ACK DRM/MSM `msm_gem.c`](https://android.googlesource.com/kernel/common/+/77a436c93d10d68201bfd4941d1ca3230dfd1f40/drivers/gpu/drm/msm/msm_gem.c)
- [AOSP gpuservice GPU memory BPF](https://android.googlesource.com/platform/frameworks/native/+/311ea1b9e8cf457a554c006691b08da848b1f3a6/services/gpuservice/bpfprogs/gpu_mem.c)
- [ACK GPU memory tracepoint contract](https://android.googlesource.com/kernel/common/+/2414f45b93e884b9be77273fe327d01a08ddd603/include/trace/events/gpu_mem.h)

## Variante FIX1 para aislar runtime GPU

Se conserva como base de arranque FIX1 etapa 1, que ya pasó la enumeración y comprobaciones básicas: BOOT SHA256 `b327c508650cf7c65fe9cbba793bc99809d13322cbff2e594d2c23b6b6fc217f` (kernel GCC A17-3 + DTB E8 + initramfs A17-2). Se preparó una variante para cambiar una sola variable: mismo kernel, mismo DTB E8, initramfs A17-3 con herramientas de tracefs/GPU. BOOT: `first-boot/mission-a17-3-fix1/gpu-accounting-e8dtb-a17-3ramdisk/boot.img`, SHA256 `ad822a5d11888f2882f66739f6b45f20a84b247b3bd641cae0d6a669f477e9ae`, 26,038,272 bytes. `unpack_bootimg` y `cmp` exacto de kernel/ramdisk/DTB: PASS 3/3. Kernel y DTB reusados; no hubo rebuild. El artefacto queda sin flashear y no se afirma validación GPU física.

La selección de E8 evita activar el nodo CPUFreq experimental que disparó el fallo en FIX1 etapa 2; así una próxima prueba aprobada podrá evaluar que A17-3 arranca, tracefs monta y el evento/probe GPU existe sin confundirlo con esa activación. E8 no cambia el código CPUFreq incluido en el kernel, pero deja el hardware CPUFreq desactivado por DT.

Antes del posible flash de esta variante Stock fue re-verificado **8/8 EXACT MATCH** (BOOT, DTBO, GPT sda–sdf), pstore vacío, `boot_completed=1`, SELinux Enforcing, kernel `4.19.157-perf`; el espacio libre luego de empaquetar es ~8.5 GiB. No se flasheó este BOOT. Esta preparación no cambia los hallazgos de accounting estático ni satisface todavía las pruebas de múltiples procesos, imports compartidos, gpuservice, Freedreno o Turnip.


## Resultado físico de A17-3

El candidato no expuso consola diagnóstica tras el reinicio, por lo que GPU accounting no llegó a probarse en el DUT. Stock fue restaurado y pasó 8/8 EXACT MATCH. La causa no está demostrada; consultar `A17_3_FAILURE_ISOLATION.md` para el delta aislado.

## Initramfs de diagnóstico revisado tras el fallo de consola (2026-12-15)

La primera variante GPU con initramfs A17-3 se flasheó con autorización. Mostró el splash Linux, pero no enumeró el gadget USB ni ADB/ACM; no se ejecutó ninguna prueba de accounting. Se restauraron BOOT/DTBO Stock con hashes de respaldo verificados antes de escribir, Heimdall confirmó ambas subidas y Android volvió a `boot_completed=1` con kernel `4.19.157-perf`. No se obtuvo readback actual de los bloques: SELinux lo denegó y no se alteró la política. Por rigor no se atribuye un 8/8 nuevo a esta última restauración; el último 8/8 completo permanece como evidencia previa.

Nueva variante preparada: `first-boot/mission-a17-3-fix1/gpu-accounting-a17-2usb-initramfs/boot.img` (SHA256 `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57`). Conserva kernel GCC A17-3 y DTB E8 idénticos (`ecdb577f…`, `1e6fc2c4…`), y parte del rootfs A17-2 completo validado. `init_main.c` se mantiene byte idéntico: tracefs no se monta durante el arranque y el orden/configuración Dual-ACM permanece intacto.

Los diagnósticos añadidos son órdenes manuales. `gpu_tracefs_mount` exige `dual_acm`, `acm_bound` y `ttyGS1`; `gpu_mem_trace` exige además que ese montaje manual haya funcionado. El probe conocido GEM/PRIME de 4 KiB + 8 KiB no somete la GPU y registra su ciclo completo en el ring buffer. El conjunto de archivos del rootfs coincide con A17-2. Compilación freestanding y empaquetado PASS; host suite **107 PASS / 0 FAIL**, incluidas las guardas de montaje. `unpack_bootimg`/`cmp`: kernel, ramdisk y DTB 3/3 exactos. No se recompiló kernel ni se tocó DTB; este BOOT está **sin flashear** y necesita autorización separada.

## Ejecución DUT de fdce2089 (2026-12-15)

Se flasheó la variante con autorización. Dual-ACM quedó disponible, `gpu_tracefs_mount` pasó después del enlace USB y el evento `gpu_mem/gpu_mem_total` pudo leerse y controlarse desde el tracepoint. La captura start/stop funcionó. `gpu_info` confirmó inicialización de DRM/MSM minor 0, Adreno 610, firmware disponible y runtime activo.

El probe falló en la primera operación `GEM allocation ioctl` para las asignaciones conocidas de 4096/8192 bytes. No se registraron eventos (`entries-in-buffer/entries-written: 0/0`), así que no hay evidencia DUT del accounting ni de DMA-BUF, múltiples contextos o liberación. Se detuvo y restauró Stock según instrucción. El fallo identifica que el camino de la herramienta de asignación no pasó; no prueba por sí mismo una falla del productor del tracepoint ni de la contabilidad del kernel, porque nunca se obtuvo un GEM para contabilizar. La salida del DRM/GPU previo y el error del helper están en `first-boot/mission-a17-3-fix1/logs/gpu-accounting/`.

Estado físico después de recuperar: `boot_completed=1`, `4.19.157-perf`, SELinux Enforcing, LineageOS 23.2 GSI. La lectura posterior de particiones continúa bloqueada por SELinux; no se afirma un nuevo 8/8 post-restauración. BOOT/DTBO Stock tuvieron SHA de entrada correctos y Heimdall confirmó uploads. No hubo escrituras a GPT/ABL/SUPER/userdata.
