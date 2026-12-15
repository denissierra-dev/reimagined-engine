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

Tras la falla, solo se restauraron BOOT y DTBO de respaldo. Heimdall confirmó ambas subidas. ADB confirma SM-A235M, boot_completed=1, kernel 4.19.157-perf y SELinux Enforcing. El sistema Android visible es LineageOS 23.2 GSI; eso no cambia que los bloques BOOT y DTBO recuperados coincidan byte a byte con los respaldos Stock:

- BOOT SHA-256: fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f
- DTBO SHA-256: 9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b

No se escribieron ABL/bootloader, SUPER ni userdata. Esta ronda verificó solo boot, BOOT y DTBO; no repitió la comparación completa 8/8 ni pruebas exhaustivas. Evidencias operativas: first-boot/mission-a17-3-fix1/logs/stage1/, logs/stage2/ y logs/recovery/.
