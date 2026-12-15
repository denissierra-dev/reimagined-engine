# A17-3-FIX1 — resultado de aislamiento incremental

**DUT:** SM-A235M R58T43LK9LJ · **Fecha:** 2026-12-15
**Resultado:** fallo aislado en etapa 2; Stock BOOT/DTBO restaurados; el sistema volvió a arrancar.

| Etapa | Kernel | DTB | Initramfs | Resultado |
|---|---|---|---|---|
| 1 | A17-3 GCC | E8 del BOOT A17-2 probado | A17-2 validado | PASS: Dual-ACM, kernel 6.6.163, 8/8 CPUs online, 0 deferred, sin mounts de particiones físicas. |
| 2 | A17-3 GCC, sin cambios | CPUFreq A17-3 | A17-2 validado, sin cambios | FAIL: Heimdall subió BOOT; después de 28 s no enumeró ADB ni USB/ACM. |
| 3 | A17-3 GCC | CPUFreq A17-3 | A17-3 | No flasheada por la regla de parada. |

En esta secuencia, de etapa 1 a etapa 2 solo cambió el DTB: E8 estable fue sustituido por el DTB que habilita qcom-cpufreq-hw. Por tanto, la falla queda aislada al DTB CPUFreq o a la interacción de ese nodo habilitado con el kernel A17-3. No se obtuvo dmesg del intento sin enumeración, así que no se distingue entre esos mecanismos ni se afirma un fallo eléctrico del LUT. CPUFreq, CPU_FREQ_TIMES y GPU accounting no recibieron pruebas funcionales. El resultado contradice cualquier atribución de esta falla concreta al initramfs A17-3: se usó el initramfs A17-2 conocido y la etapa 1 con ese initramfs arrancó.

## Restauración

Tras la falla, solo se restauraron BOOT y DTBO de respaldo. Heimdall confirmó ambas subidas. ADB confirma SM-A235M, boot_completed=1, kernel 4.19.157-perf y SELinux Enforcing. El sistema Android visible es LineageOS 23.2 GSI; eso no cambia que los bloques BOOT y DTBO recuperados coincidan byte a byte con los respaldos Stock. Posteriormente se completó la verificación total 8/8, incluidos los prefijos GPT sda–sdf:

- BOOT SHA-256: fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f
- DTBO SHA-256: 9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b

No se escribieron ABL/bootloader, SUPER ni userdata. Resultado Stock actual: **8/8 EXACT MATCH**; `boot_completed=1`, SELinux Enforcing y pstore vacío. Evidencias: `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8.txt` y `stock-final-8of8-comparison.txt`. Evidencias operativas de aislamiento: `logs/stage1/`, `logs/stage2/` y `logs/recovery/`.

## Siguiente variante aislada: GPU accounting

Se preserva la etapa 1 como base validada (BOOT SHA256 `b327c508650cf7c65fe9cbba793bc99809d13322cbff2e594d2c23b6b6fc217f`). Se preparó otra BOOT con kernel A17-3 GCC idéntico, DTB E8 idéntico y solo el initramfs A17-3. Artefacto: `first-boot/mission-a17-3-fix1/gpu-accounting-e8dtb-a17-3ramdisk/boot.img`, SHA256 `ad822a5d11888f2882f66739f6b45f20a84b247b3bd641cae0d6a669f477e9ae`, tamaño 26,038,272 bytes. Round-trip `unpack_bootimg` y `cmp` exacto kernel/ramdisk/DTB pasaron 3/3. No se flasheó. El DTBO E3-G de FIX1 no está embebido en BOOT ni fue modificado.

La siguiente prueba de arranque de esta variante aún requiere autorización explícita. Antes de ese flash ya se completó el control Stock 8/8 mencionado arriba.

## Aislamiento del initramfs GPU y segunda restauración (2026-12-15)

Se flasheó con autorización el candidato anterior `ad822a5d…` junto al DTBO E3-G; Heimdall confirmó ambas escrituras. La pantalla mostró el splash Linux, pero no enumeraron ADB, el gadget USB `1d6b:0104` ni `ttyACM0/1`. El initramfs A17-3 debía exponer Dual-ACM, por lo que el canal diagnóstico no llegó a estar disponible; no se ejecutaron pruebas GPU/CPU. Se restauraron los respaldos BOOT/DTBO con hashes verificados y Heimdall confirmó ambas subidas. Android volvió a `boot_completed=1`, kernel `4.19.157-perf`, LineageOS 23.2 GSI, SELinux Enforcing y pstore vacío.

La lectura posterior de los bloques para repetir 8/8 fue denegada por SELinux incluso con KernelSU root. No se relajó SELinux ni se intentó otro método de lectura. Por ello el estado de recuperación se acredita por hashes exactos de entrada, respuesta de Heimdall y arranque con kernel Stock; no se afirma un nuevo readback 8/8 tras esta restauración. El 8/8 anterior y la evidencia del intento están conservados en `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt` y `logs/gpu-accounting/stock-restore-2026-12-15.txt`.

Se preparó una variante corregida, aún sin flashear: `first-boot/mission-a17-3-fix1/gpu-accounting-a17-2usb-initramfs/boot.img`, SHA256 `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57` (26,038,272 B). Reutiliza el kernel GCC A17-3 y DTB E8 por copia exacta, y el rootfs A17-2 completo; `init_main.c` es idéntico al A17-2 validado. Los comandos `gpu_mem_account_probe`, `gpu_tracefs_mount` y `gpu_mem_trace` son manuales. El último monta tracefs solo desde Dual-ACM con UDC enlazado y `ttyGS1` disponible; el control de eventos queda bloqueado hasta montar tracefs. Host suite: **107 PASS, 0 FAIL**; lista de archivos rootfs idéntica a A17-2; desempaquetado/cmp de kernel, ramdisk y DTB: 3/3. No se recompiló el kernel ni se alteró el DTB E8. La variante nueva necesita autorización de flash separada.

## Resultado de esa variante tras autorización (2026-12-15)

BOOT `fdce2089…` + DTBO E3-G se flashearon y Heimdall confirmó las dos subidas. Esta vez A17-2 USB sí apareció: Dual-ACM alcanzó READY, el montaje tracefs manual pasó y `gpu_info` mostró Adreno 610 activo. `gpu_mem_account_probe` falló en `GEM allocation ioctl`; `gpu_mem_total` no registró eventos. Se detuvieron pruebas en ese punto y se restauraron los BOOT/DTBO de respaldo con SHA verificados y uploads exitosos. Android volvió a `boot_completed=1`, `4.19.157-perf`, SELinux Enforcing. No se hizo un nuevo readback 8/8 por denegación SELinux de los bloques; no se cambió SELinux ni se escribieron GPT, ABL, SUPER o userdata. Evidencia resumida: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/attempt-fdce2089-result.txt`.


---

## Cierre A17-3-FIX1 — GPU Accounting PASS, Diagnóstico de `44b64ff0` / Modular `=m` y Congelación de Candidato B (`42802314...`) (2026-12-15)

- **GPU Accounting (`6b5b97c2...`):** `G_MSM_BO_WC` corrigió el `-EINVAL` (`-22`) en `cmd_gpu_mem_account_probe`; `gpu_probe_submit` (`12` eventos), `gpu_mem_account_probe` (`8` eventos PRIME deduplicados `0→4096→12288→8192→0`), Freedreno ES 3.2 (`144` eventos) y Turnip Vulkan (`20` eventos `0→176128→0`) pasaron sin fallos SMMU.
- **Causa raíz de `44b64ff0` (y de Etapa 2 `b58a1eee`):** `/proc/last_kmsg` confirmó aborto en **ABL (`Error: Dtb overlay failed`)** por ausencia de `/__symbols__` en el DTB `62 693 B` compilado sin `-@`. Recompilado exclusivamente el DTB con `DTC_FLAGS="-@"` (`628d395e...`, `81 506 B`, `276` símbolos, `0` diferencias funcionales; `libufdt 780c3b0f` + `E3-G` PASS `+3 870 B` slack) y añadido `DTC_FLAGS="-@"` + gate `__symbols__` en CI (`e9b352f`).
- **Aislamiento modular (`=m`) vs integrado (`=y`):**
  - `1c16145d...` (`=m` + DTB `-@`) y **Candidato A** (`d67dc4b0...`, `=m` + DTB `E8`): ambos superaron ABL (`Exit EBS`), pero no enumeraron Dual-ACM tras 45 s (variante modular descartada).
  - **Candidato B** (`42802314...`, kernel integrado `=y` `ecdb577f...` + DTB CPUFreq `-@` `628d395e...` + initramfs GPU v2 `35df9288...`): **PASS** (`Dual-ACM` `23 s`, `deferred: 0`, `policy0` + `policy4` `14/14` frecuencias exactas a Stock, `CPU_FREQ_TIMES_TEST: PASS`, `DM_DEFAULT_KEY_TEST: PASS`, `UID_SYS_STATS_TEST: PASS`, `TRACE_GPU_MEM_TEST: EVENT_PRESENT`).
- **Congelación:** Etiqueta **`a17-3-backports-dut-go`** (`42802314...`); Stock `4.19.157-perf` restaurado (`SELinux Enforcing`). Pendientes: regresión conjunta completa de periféricos sobre `42802314...`, prueba física Clang/LLVM (`49467385056`) e integración Android 17 con `OpenAndroid-A23`.
