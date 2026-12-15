# CODEX HANDOFF — Proyecto Khaje Core A23 (Linux 6.6.163 / Android 16–17)

- **Fecha de transferencia:** 2026-12-15 (`GPU initramfs sin consola; BOOT/DTBO Stock restaurados y Android arrancado`)
- **Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, S/N `R58T43LK9LJ`, rev 09)
- **SoC:** Qualcomm Snapdragon 680 (`SM6225` / Khaje)
- **Kernel base:** Linux `v6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`)
- **Estado actual del teléfono:** LineageOS 23.2 GSI arrancado sobre kernel Stock Samsung `4.19.157-perf`; `boot_completed=1`, SELinux Enforcing y pstore vacío confirmados. Stock BOOT/DTBO se reflashearon desde los respaldos verificados y Heimdall confirmó ambas escrituras. La lectura de bloques posterior fue denegada por SELinux; el último readback completo 8/8 previo se conserva en logs, pero no se declara un 8/8 nuevo tras esta última restauración.
- **Estado actual:** FIX1 etapa 1 (E8 + initramfs A17-2) arrancó; etapa 2 (solo DTB CPUFreq cambiado) no enumeró ADB/ACM; etapa 3 se detuvo. El BOOT GPU anterior `ad822a5d…` no enumeró consola. La variante `fdce2089…` sí estableció Dual-ACM, montó tracefs manualmente y mostró Adreno 610/DRM minor 0, pero `gpu_mem_account_probe` falló en `GEM allocation ioctl`; no hubo eventos trace. Se detuvieron las pruebas y Stock BOOT/DTBO fueron restaurados. Android confirma `boot_completed=1`, kernel `4.19.157-perf`, SELinux Enforcing. No se repitió readback 8/8 tras esta restauración. ABL, SUPER, userdata y GPT no se escribieron.

---

## 1. Estado de Repositorios, Ramas, Worktrees, Commits y Etiquetas

### 1.1 Árbol del Kernel (`/mnt/khaje-linux/home/linux-6.6` y worktrees)

- **Worktree activo (A17-1 / A17-2 / A17-3 offline):** `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-ft7b`
  - **Rama:** `khaje-core/sm6225-6.6-e8-ft10`
  - **HEAD actual:** `2cf39cf8c` (`drm/msm: stop accounting on unmatched GEM close`); árbol limpio tras commit; tree `a0168fdea5540240994c7a77ab189ed3b8f03036`. `msm_gem.o`/`msm_drv.o` compilaron localmente con configuración heredada sin FTRACE/TRACING (solo chequeo de compilación; CI verifica configuración de trace). El DTB experimental separado compiló con SHA-256 `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e` antes de los parches GPU 9212–9213 (no tocan DTS).
  - **Commits recientes (del más nuevo al más antiguo):**
    1. `c4e5bbdc8` — `arm64: configs: khaje-core-a17: enable DM_DEFAULT_KEY, CPU_FREQ_TIMES, UID_SYS_STATS, TRACE_GPU_MEM` (Patch `9207`)
    2. `0719a8b5d` — `gpu: trace: expose CONFIG_TRACE_GPU_MEM prompt for Android gpuservice` (Patch `9206`)
    3. `9b4ee5b0e` — `misc: add UID_SYS_STATS and syscfs accounting backported from ACK android15-6.6` (Patch `9205`)
    4. `bf59757b3` — `cpufreq: add CPU_FREQ_TIMES per-task time-in-state backport from ACK android15-6.6` (Patch `9204`)
    5. `ce8a4775b` — `dm: add dm-default-key target and bio skip-flag backported from ACK android15-6.6` (Patch `9203`)
    6. `cd91b553a` — **`[tag: a17-1-fix1-novgem-dut-go]`** `arm64: configs: khaje-core-a17: disable CONFIG_DRM_VGEM to preserve drm/msm minor 0` (Patch `9202`)
    7. `b8f6137e0` — `arm64: configs: add independent khaje-core-a17.config fragment for Android 16/17` (Patch `9201`)
    8. `ebeff0f91` — **`[tag: e8-dut-gpu-dvfs-stable]`** `arm64: dts: qcom: add SM-A235M E8-DUT-GPU-DVFS DT with 6 Samsung OPPs` (Patch `9111`)
- **Árbol base intacto:** `/mnt/khaje-linux/home/linux-6.6` (`linux-6.6.y`, `e2bb30811`).
- **Otros worktrees congelados (NO modificar):** `linux-6.6-e5`, `linux-6.6-e7`, `linux-6.6-e8`, `OpenUSB-A23`, `OpenBluetooth-A23`, `A23-Integration`.

### 1.2 Repositorio CI y Documentación (`denissierra-dev/reimagined-engine`)

- **Worktree `main` (documentación permanente + registro de workflows):** `/mnt/khaje-linux/home/KhajeCore-A23/ci-repo`
  - **Rama:** `main` (`origin/main`)
  - **Último commit previo al handoff:** `93fca5c` (`ci(a17-2): register independent Clang/LLVM workflow on main for workflow_dispatch`) + commit de cierre de documentación permanente y `CODEX_HANDOFF.md`.
- **Worktree CI activo (parches + workflows de compilación):** `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8-ft8a`
  - **Rama:** `ci/a235m-e8-mission-7.39.18-ft10` (`origin/ci/a235m-e8-mission-7.39.18-ft10`)
  - **HEAD CI:** `04fd343` (`ci(a17-3): include hidden Clang config in artifact`); contiene el workflow fix para incluir `.config` en el artifact Clang. La rama integra patches `9201–9213`; `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`.
  - **Etiquetas congeladas:** `a17-1-fix1-novgem-dut-go` (`8c6b9e4`), `e8-dut-gpu-dvfs-stable` (`eb22491`), `e8-dut-gpu-probe-320mhz-pass` (`38d227c`), `e8-dut-gpu-ctrl-v2-stable`, `e8-dut-samsungref66-v3-provisional-freeze`.

---

## 2. Ubicación Exacta de Fuentes, Herramientas y Artefactos

| Elemento | Ruta exacta | Notas |
|---|---|---|
| Kernel base Linux `6.6.163` | `/mnt/khaje-linux/home/linux-6.6` | Solo lectura / referencia (`e2bb30811`) |
| Worktree kernel activo A17 | `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-ft7b` | Rama `khaje-core/sm6225-6.6-e8-ft10`, HEAD `2cf39cf8c`, tree `a0168fdea5540240994c7a77ab189ed3b8f03036` |
| Docs permanentes (`ci-repo`) | `/mnt/khaje-linux/home/KhajeCore-A23/ci-repo/docs/` | `KHAJE_CORE_PROGRESS.md`, `KHAJE_CORE_BUILD_REPORT.md`, `KHAJE_CORE_PENDING.md`, `OPEN_SOURCE_DRIVER_MATRIX.md`, `CODEX_HANDOFF.md` |
| Worktree CI / Parches `9201–9213` | `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8-ft8a/` | Commit `04fd343`; los workflows guardan `vmlinux.nm`; Clang incluye archivos ocultos y valida SHA descargable |
| **Respaldo Stock Recovery** | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/` | `boot.img` (`fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f`), `dtbo.img` (`9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b`) |
| **DTB + DTBO congelados** | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.40.4/dt-local-test/sm6225-samsung-a235m-e8-dut-gpu-dvfs-symbols.dtb` (`1e6fc2c4...`) y `.../mission-7.23/e3-g-candidate/dtbo-control-e3-g.img` (`2758b258...`) | **NO modificar** sin autorización expresa |
| **Último candidato estable `DUT-GO`** | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-1-fix1-novgem/` | Tag `a17-1-fix1-novgem-dut-go`; `BOOT` `2f0059cd...` (`chmod 0444`), CI Run `49373837449` |
| **Artefactos y logs A17-2** | `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/` | `ci-artifacts/` (CI `49386472931`), `initramfs-src/` (con `a17_2_diag.{c,h}`), `private-candidate/boot-a17-2-dut-validation-private-linux-6.6.img` (`80c7ef32...`), `logs/`, `A17_2_DUT_VALIDATION_REPORT.md`, `A17_2_CRYPTO_TEST_REPORT.md`, `A17_2_DUT_SHA256SUMS.txt`, `A17_2_ACK_BACKPORT_REPORT.md`, `A17_2_ANDROID_GRAPHICS_HANDOFF.md`, `A17_2_COMPATIBILITY_MATRIX.md` |
| **Herramientas Dual-ACM y Flash** | `/usr/bin/mkbootimg`, `/usr/bin/unpack_bootimg`, `/usr/bin/heimdall`, `/usr/bin/adb`, `first-boot/mission-a17-2/logs/{ft_daemon.py,ft_ctl.py}` | `ft_daemon.py <logdir> <sock>`; `ft_ctl.py <cmd> <timeout>` (usa `SOCK_PATH` en línea 5) |
| **Espacio OpenAndroid-A23** | `/mnt/khaje-linux/home/OpenAndroid-A23/` | GSI AOSP 17 QPR2 (`d7a143cd...`, `0444`), `AOSP17_COMPATIBILITY_MATRIX.md`, `OPENANDROID_A23_PROGRESS.md` (**NO modificar** archivos del agente OpenAndroid-A23 sin coordinación) |

---

## 3. Último Candidato Estable Congelado (`A17-1-FIX1-NOVGEM`)

- **Etiqueta Git (kernel y CI):** `a17-1-fix1-novgem-dut-go` (`cd91b553a` kernel / `8c6b9e4` CI)
- **Kernel:** `6.6.163-00080-g13037a7b9914` — **CI Run:** [`49373837449`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49373837449) (GCC)
- **Parches incluidos sobre `e8-dut-gpu-dvfs-stable`:** `9201` (`khaje-core-a17.config`) + `9202` (`# CONFIG_DRM_VGEM is not set`)
- **Artefactos congelados:** `BOOT` `2f0059cd...` (`chmod 0444`), `DTBO` `2758b258...`
- **Veredicto físico:** **`DUT-GO`** (`8/8` subsistemas PASS: `drm/msm` en `minor 0`, `89.928 Hz`, brillo `32→127→76`, OpenTouch `10/10` dedos `0x3ff`, Freedreno ES 3.2 + Video `30.00 FPS` + Turnip `1024/1024`, GPU DVFS `6/6` OPPs + `112` transiciones, OpenUFS RO `6/6 MATCH`, Stock `8/8 MATCH`).
- **Verificación de freeze en esta continuación:** worktrees `linux-6.6-e5`, `linux-6.6-e7` y `linux-6.6-e8` siguen limpios; el tag conserva su commit. SHA256 revalidados: `BOOT` A17-1 FIX1 `2f0059cdd7d5eeddda0ce53bce6abeea33e1be20c788e677c3a5ad810ca0e924`, DTB E8 `1e6fc2c4337055214094071cffc117a44c153850de1f46cd4e9bd12994c53fcc`, DTBO E3-G `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`; ninguno fue modificado.

---

## 4. Estado de A17-2 (`DUT-INCOMPLETE`) y Resultados Físicos

- **Candidato probado:** A17-2 GCC — CI Run [`49386472931`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49386472931) (`635083f3`), kernel `6.6.163-00085-gb4005532f5a0`, `Image.gz` (`01316fff...`, `17 116 796 B`), `.config` (`f9e3e54f...`), `boot-a17-2-dut-validation-private-linux-6.6.img` (`80c7ef32...`).
- **Conformidad estática vs GSI AOSP 17 QPR2 (`compatibility_matrix.202404.xml`):** **`270/278` PASS** (GCC).
- **Resultados físicos en `SM-A235M`:**
  - **Regresión 8/8 subsistemas de hardware:** **100 % PASS (0 regresiones)** — Boot `8/8` CPUs (`deferred=0`, `0` fallos SMMU/NOC/XPU/TZ/Zonda/PLL0), OpenUSB high-speed Dual-ACM, OpenDisplay `drm/msm minor 0` (`89.851 Hz`, `180/180` vblanks, brillo `32→127→76`), OpenTouch `10/10` dedos (`0x3ff`, `1576` IRQs), OpenGPU PM4 + Freedreno ES 3.2 `79.88 FPS` + Video `30.00 FPS` + Turnip `1024/1024`, GPU DVFS `6/6` OPPs (`54` transiciones), OpenUFS RO `6/6 MATCH` post-prueba, OpenPower `16/16` TSENS (`36.6–42.4 °C`).
  - **`DM_DEFAULT_KEY` + `blk-crypto-fallback` (Patch `9203`):** **PASS** en dispositivo sintético RAM-only (`/tmp/synth_ram.img` → `/dev/loop0` 4 KiB → `/dev/dm-0`, `0` escrituras UFS). Rechazo confirmado de `wrappedkey_v0` (`-95`/`-EOPNOTSUPP`) y clave inválida (`-22`/`-EINVAL`). Round-trip `65 536 B`: `0/65536` discrepancias, `0/16` bloques en claro en respaldo raw (`285c8ed6...`), `0/16` ceros.
  - **`UID_SYS_STATS` + `syscfs` (Patch `9205`):** **PASS** (`/proc/uid_procstat/set` presente; `uid_cputime` y `uid_io` con `syscfs 2→3` actualizados en vivo).
  - **`CPU_FREQ_TIMES` (Patch `9204`):** **INCOMPLETE** (ver §6).
  - **`TRACE_GPU_MEM` (Patch `9206`):** **INCOMPLETE** (ver §6).
- **Informes completos:** [`A17_2_DUT_VALIDATION_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/A17_2_DUT_VALIDATION_REPORT.md), [`A17_2_CRYPTO_TEST_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/A17_2_CRYPTO_TEST_REPORT.md), [`A17_2_DUT_SHA256SUMS.txt`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/A17_2_DUT_SHA256SUMS.txt).

---

## 5. Workflow Clang/LLVM y resultados A17-3

- **URL:** [`https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716)
- **Workflow:** `.github/workflows/a235m-a17-clang-llvm.yml` (registrado en `main` commit `93fca5c`; corrección local en CI commit `4582627`).
- **Resultado histórico:** failure en validación, código 74, sin artefactos; la compilación ARM64 previa pasó. Causa: `llvm-nm | grep -q` cerraba prematuramente la tubería con `pipefail`. La solución escribe `llvm-nm` en archivo y busca los símbolos sobre este.
- **Resultados finales:** GCC [`49467366397`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467366397) y Clang [`49467385056`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467385056) PASS sobre `EXPECTED_TREE=a0168f…`; el job `devicetree` GCC también PASS. Se descargaron y verificaron los artifacts: GCC `1,268/1,268` SHA; Clang `1,254/1,254` SHA; ambos `1,236` módulos y DTB CPUFreq experimental hash `8479877a…`. El primer artifact Clang `49460721237` omitió `.config`; se corrigió el uploader (`include-hidden-files: true`) y se conservó aquella evidencia histórica junto al artifact final corregido.

---

## 6. Backports Implementados, Bloqueos y Parches Pendientes

### Implementados en `khaje-core/sm6225-6.6-e8-ft10` (`Patches 9201–9213`)
- `9201` (`b8f6137e0`): Fragmento independiente `arch/arm64/configs/khaje-core-a17.config`.
- `9202` (`cd91b553a`): Desactivación de `CONFIG_DRM_VGEM` (`# CONFIG_DRM_VGEM is not set`) para mantener `drm/msm` en `minor 0`.
- `9203` (`ce8a4775b`): `DM_DEFAULT_KEY` + `bi_skip_dm_default_key` adaptado a `blk_crypto_init_key()` upstream `6.6.163` (`v2`, rechaza `wrappedkey_v0` con `-EOPNOTSUPP`).
- `9204` (`bf59757b3`): `CPU_FREQ_TIMES` desde ACK `android15-6.6` (sin GKI vendor hooks).
- `9205` (`9b4ee5b0e`): `UID_SYS_STATS` + `syscfs` en `task_io_accounting` / `fs/sync.c` + hook directo `uid_sys_stats_task_exit()` en `kernel/exit.c`.
- `9206` (`0719a8b5d`): Exposición de prompt Kconfig `TRACE_GPU_MEM` en `drivers/gpu/trace/Kconfig`.
- `9207` (`c4e5bbdc8`): Activación de los 4 símbolos en `khaje-core-a17.config`.

### A17-3 — progreso offline y validaciones pendientes (2026-12-14)

- Commits kernel independientes: `1d58146bb` productor DRM/MSM, `e26cbd7f6` DTS CPUFreq experimental, `56dc142b7` agregado por PID/GEM, `ad57ee02b` reserva on-demand, `96070ec81` identidad DMA-BUF/global virtual único y `2cf39cf8c` guard de close no emparejado. Patches `9208–9213`; replay desde base produce tree exacto `a0168fdea5540240994c7a77ab189ed3b8f03036`.
- CPUFreq: Stock describe dominios `0x0f521000`/`0x0f523000`, CPUs 0–3/4–7 y 12 entradas declaradas. ADB Stock registró policy0/policy4, siete frecuencias por dominio, límites y governors (`first-boot/mission-a17-3/stock-cpufreq-capture.txt`). No se encontró debugfs ni interfaz LUT segura; las frecuencias sysfs sirven de baseline, pero no prueban igualdad de índice/source/multiplicador/voltaje. Falta arrancar el candidato para cotejar frecuencias y probar `time_in_state` bajo carga.
- GPU: accounting usa `struct pid` retenido y clave GEM o DMA-BUF con ref propia. Por PID, buffer compartido se atribuye una vez a cada proceso; `pid=0` suma cada identidad virtual una vez y no representa RAM residente. Mutex serializa cierres y snapshots; falta runtime con import/export, multi-fd/contextos y gpuservice.
- CI: GCC `49467366397` y Clang `49467385056` finalizaron PASS en `04fd343`; artifacts revisados localmente y SHA completos. Ambos incluyen el driver Qualcomm CPUFreq, `CPU_FREQ_TIMES`, ftrace/tracing y `TRACE_GPU_MEM`; GCC device-tree schemas también terminó PASS. La salida `llvm-nm` se guarda en archivo. CI no verifica runtime ni LUT Stock.
- Integración OpenAndroid-A23: requerir `CONFIG_TRACING=y`, `CONFIG_FTRACE=y`, tracefs con `gpu_mem/gpu_mem_total`, semántica de snapshot agregada por PID, y policy CPUFreq + `/proc/<pid>/time_in_state`; validar consumidores gpuservice y HAL/vendor sin editar su workspace.

### Bloqueos técnicos demostrados físicamente (pendientes para A17-3)
1. **CPUFreq (`CPU_FREQ_TIMES`):**
   - **Evidencia:** `/proc/self/time_in_state` existe pero devuelve `0 B` porque `ls /sys/devices/system/cpu/cpu0` no tiene subdirectorio `cpufreq/` (`dmesg grep cpufreq` = `0` líneas).
   - **Causa raíz:** El DTB congelado `E8` no activa todavía el nodo DT `qcom-cpufreq-hw` (OSM/EPSS de `SM6225`), de modo que no hay `cpufreq_policy` registrada en `cpu0..7`.
   - **Acción A17-3 offline ya preparada:** candidato DTS separado habilita `&cpufreq_hw`; no modifica DTB congelado. El nodo stock confirma bases, dominios y tamaño del LUT, pero no incluye valores de frecuencia. Comparar ambas tablas LUT reales antes de aceptar, y luego comprobar policy, frecuencias y `/proc/self/time_in_state` en una validación revisada.
2. **GPU Memory Accounting (`TRACE_GPU_MEM`):**
   - **Evidencia:** `# CONFIG_FTRACE is not set` en `.config` (`49386472931`), por lo que `/sys/kernel/tracing/events/gpu_mem/gpu_mem_total` devuelve `-ENOENT` (`-2`); además, `drivers/gpu/drm/msm/` en Linux `6.6.163` tiene **`0` llamadas a `trace_gpu_mem_total()`**.
   - **Implementación offline preparada:** `CONFIG_FTRACE=y` / `CONFIG_TRACING=y`, productor DRM/MSM con totals agregados por PID/objeto GEM y workflows que auditan el evento. Falta compilar y verificar funcionalmente handles/contextos compartidos y la liberación a cero.
3. **Pendiente no bloqueante (auditoría A17-1-FIX1):** Descubrimiento dinámico de nodos DRM (`/dev/dri/card*`, `/dev/dri/renderD*` inspeccionando `DRM_IOCTL_VERSION` == `"msm"`) en las herramientas de diagnóstico, como cambio independiente.

---

## 7. Estado de OpenAndroid-A23 y Coordinación

- **Espacio independiente:** `/mnt/khaje-linux/home/OpenAndroid-A23/` (ver `OPENANDROID_A23_PROGRESS.md`).
- **Estado actual:** `AOSP-0` completada offline (GSI AOSP 17 QPR2 `aosp_arm64-exp-CP4A.261205.010-16984108-d7a143cd.zip`, `system.img` raw ext4 SAR `1.95 GiB`, `vbmeta.img` AVB0 `flags=0x2`, `AOSP17_COMPATIBILITY_MATRIX.md`). El handoff de Khaje actualizado con el contrato GPU por identidad y proceso; ningún archivo del worktree OpenAndroid-A23 fue modificado.
- **División de responsabilidades (NO duplicar ni editar sus archivos simultáneamente):**
  - **Khaje Core (este agente / Codex):** Kernel Linux `6.6.163`, Kconfig, backports ACK, DRM/MSM, `dm-default-key`, `CPUFreq`, `TRACE_GPU_MEM`, variante Clang/LLVM.
  - **OpenAndroid-A23:** Arquitectura `/vendor` abierto (`target-level="202404"`, `SELinux 202404`), Mesa Freedreno/Turnip (Bionic), `minigbm_msm` (`IAllocator`/`IMapper5`), `drm_hwcomposer` (Composer3 AIDL), `fstab` con cifrado de metadatos `v2` (`blk-crypto-fallback`, **sin** `wrappedkey_v0`), `/data` de laboratorio sin tocar `userdata` Stock.
- **Documento de handoff gráfico ya preparado:** `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/A17_2_ANDROID_GRAPHICS_HANDOFF.md`.

---

## 8. Procedimientos Validados (Compilación, Flasheo, Diagnóstico y Recuperación)

1. **Compilación kernel (CI GitHub Actions, ccache 2 GB):**
   - Baseline GCC: workflow `a235m-e8-mission-7.39.18-ft10.yml` en `worktrees/ci-repo-e8-ft8a` (parches numerados secuencialmente en `patches/`).
   - Variante Clang/LLVM: workflow independiente `a235m-a17-clang-llvm.yml` (nunca mezclar con el baseline GCC).
2. **Compilación del initramfs diagnóstico freestanding ARM64:**
   - A17-2 validado se extrajo desde su cpio.xz; los 27 ficheros heredados distintos de `/init` se compararon byte por byte. `make test initramfs ROOTFS_DIR=../build/rootfs-a17-3`: `105/105` tests host PASS; PID 1 usa `-Wall -Wextra -Werror -ffreestanding -nostdlib -static`, sin `libc.a`. Comandos nuevos: `cpufreq_info`, `cpufreq_load`, `gpu_mem_trace`, `gpu_mem_account_probe`.
3. **Empaquetado `boot.img` (offsets exactos de Stock — OBLIGATORIOS porque `Image.gz` supera `16 MiB`):**
   - A17-3 GCC: `mkbootimg --header_version 2 --base 0 --kernel_offset 0x8000 --tags_offset 0x01e00000 --dtb_offset 0x01f00000 --ramdisk_offset 0x02000000 --second_offset 0 --pagesize 4096 --os_version 14.0.0 --os_patch_level 2024-05`.
   - Verificar siempre `unpack_bootimg` + `3/3 cmp` (`kernel`, `ramdisk`, `dtb`).
4. **Flasheo y Diagnóstico Dual-ACM (solo `--BOOT` y `--DTBO`, jamás tocar otras particiones):**
   - Arrancar `ft_daemon.py <logdir> <sock>` antes o justo después de `heimdall flash --BOOT ... --DTBO ...`. *(Nota: ModemManager puede tomar `/dev/ttyACM0` durante ~1–2 s al enumerar; si devuelve `EBUSY`, relanzar `ft_daemon.py`).*
   - Enviar comandos con `ft_ctl.py "<cmd>" <timeout>` (`uname`, `bl_set 76`, `drm_info`, `drm_pattern`, `a17_2_test`, `gpu_info`, `gpu_probe_submit`, `gpu_dvfs_set 320|465|600|785|1025|1114|auto`, `gpu_3d_test`, `gpu_video_test 300`, `gpu_vk_test`, `touch_test 25`, `ufs_ro_verify`, `dmesg`, `snapshot`).
5. **Recuperación obligatoria a Stock `4.19.157-perf`:**
   - `heimdall flash --BOOT /mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img --DTBO /mnt/khaje-linux/home/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img`
   - Confirmar vía ADB (`su -c`) los `8/8 EXACT MATCH` (`boot`, `dtbo`, `sda..sdf`), `getenforce == Enforcing` y `/sys/fs/pstore` vacío.

---

## 9. Referencias Oficiales que Sustentan las Decisiones

- Android Common Kernels (`android15-6.6`): https://source.android.com/docs/core/architecture/kernel/android-common y https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6/
- Cifrado de metadatos e Inline Encryption: https://source.android.com/docs/security/features/encryption/metadata y https://docs.kernel.org/6.6/block/inline-encryption.html
- DRM/KMS y UAPI Linux 6.6: https://docs.kernel.org/6.6/gpu/drm-kms.html y https://docs.kernel.org/6.6/gpu/drm-uapi.html
- Multi-touch y DVFS: https://docs.kernel.org/6.6/input/multi-touch-protocol.html y https://docs.kernel.org/6.6/driver-api/devfreq.html
- Compilación LLVM/Clang kernel 6.6: https://docs.kernel.org/6.6/kbuild/llvm.html
- Gráficos Android abiertos: https://docs.mesa3d.org/android.html, https://android.googlesource.com/platform/external/minigbm/, https://android.googlesource.com/platform/external/drm_hwcomposer/
- VINTF Match Rules: https://source.android.com/docs/core/architecture/vintf/match-rules

---

## 10. Almacenamiento Disponible e Instrucciones Exactas para Continuar en A17-3

- **Almacenamiento en `/mnt/khaje-linux` (`/dev/loop9`):** `74 GiB` totales, `66 GiB` usados, **`8.5 GiB` libres** tras preparar la variante GPU. Mantener todo el almacenamiento bajo `/mnt/khaje-linux` y volver a comprobar espacio antes de descargar o compilar más.
- **Estado de continuación:** patches `9201–9213`; replay exacto `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`; CI GCC/Clang y schemas PASS. Captura Stock CPUFreq obtenida. FIX1 etapa 1 PASS y etapa 2 FAIL al activar el DTB CPUFreq. Stock recuperado 8/8. La variante GPU E8 + ramdisk A17-3 está preparada, sin flashear.
- **Límites conocidos:** sin interfaz LUT legible segura, no afirmar coincidencia exacta de índices/fuentes/multiplicadores/voltajes; las siete frecuencias sysfs Stock son el baseline. GPU accounting compila y el probe offline cubre dos drm_file/PRIME en un PID, pero faltan validaciones cross-PID, concurrentes, gpuservice y runtime.
- **Siguiente gate físico:** no usar el BOOT CPUFreq fallido. Para probar GPU accounting, solicitar autorización explícita para BOOT `ad822a5d…` (kernel A17-3 + DTB E8 + initramfs A17-3), manteniendo el control E3-G validado si corresponde. No se ha flasheado la variante GPU.
- **No repetir** pruebas cerradas (`E8`, etapa 1 FIX1, `A17-1-FIX1-NOVGEM`, `DM_DEFAULT_KEY` RAM-only, `UID_SYS_STATS`). Mantener `userdata`, SUPER y candidatos congelados intactos; `QCOM_ICE`/`SCSI_UFS_CRYPTO` deshabilitados. Espacio final medido: 8.5 GiB libres.

### Preflight final A17-3 (offline, 2026-12-15)

- Candidato GCC: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-3/private-candidate/boot-a17-3-gcc-cpufreq-experimental-private-linux-6.6.img`, `26,021,888` bytes, SHA256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41` (backup BOOT `100,663,296` bytes).
- Componentes: `Image.gz` GCC artifact `49467366397`, SHA256 `ecdb577fd1d17d20863fd5c916228cf0d16b662b192501f2d5eb72c2637d5ef6`; initramfs derivado de A17-2 validado, SHA256 del cpio.xz `a6a4e552bd68e6f35ad79c8beded1a54fa9b44e078833be5d0b06db91e560cca`; DTB CPUFreq experimental, SHA256 `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e`. Clang permanece como artifact separado, no incluido.
- Empaquetado header v2 verificado con `unpack_bootimg` y `cmp` exacto de kernel/ramdisk/DTB (`3/3`). Offsets: page `0x1000`, base `0`, kernel `0x8000`, ramdisk `0x02000000`, second `0`, tags `0x01e00000`, DTB `0x01f00000`; cmdline `rdinit=/init root=/dev/ram0`. No hay fstab ni block mounts en el initramfs. Solo se reemplazó `/init`; 27 ficheros A17-2 restantes idénticos.
- Nuevas herramientas de initramfs: `cpufreq_info`, `cpufreq_load 0|4 1..30`, `gpu_mem_trace status|start|stop|read`, `gpu_mem_account_probe`. Las escrituras de tracefs son solo los controles fijos del evento/tracing y el clear del ring buffer. Sin writes de governor/voltaje ni MMIO.
- Recuperación, si se autoriza y se flashea únicamente BOOT: restaurar backup BOOT `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` y Stock DTBO `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b`; comprobar `8/8 EXACT MATCH`, SELinux Enforcing y pstore vacío.
- Evidencia y logs: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-3/preflight-a17-3-boot/`; manifiesto permanente `docs/A17_3_SHA256SUMS.txt`. Espacio libre en esa medición histórica: `8.8 GiB` (medición actual 8.5 GiB).
- Gate actualizado: `BLOCKED`. La tabla DTBO Stock tiene cuatro entradas; Entry 1 coincide en MSM/board IDs pero el overlay referencia `bolero`. El DTB autorizado no contiene ese símbolo/nodo; aplicar overlay falla incluso con prueba `dtc -@`. Los flags block `ro` no fueron legibles por SELinux y Stock mostró particiones montadas RW. No se flasheó/reinició ni se escribieron particiones. Preflight detallado: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-3/preflight-physical/DTBO_COMPATIBILITY_GATE.md` y `dtbo-compatibility.log`.
- Verificación de respaldo: BOOT `96 MiB`, DTBO `8 MiB`; ambos respaldos Stock se verificaron por tamaño y SHA offline. Última lectura live exacta de BOOT/DTBO y GPT: 2026-12-12 (`mission-7.39.19/logs/stock_post_restore_verify.txt`). En esta sesión SELinux bloqueó hashes directos desde KernelSU; teléfono seguía en Stock al último ADB y después se desconectó. No hubo que restaurar porque no se cambió BOOT.

## Addendum: preflight simplificado con DTBO E3-G de control (2026-12-15)

La incompatibilidad observada era específica del DTBO Stock Entry 1, que requiere `bolero`. A petición del propietario se probó el DTBO E3-G de control previamente validado, sin alterar su artefacto congelado. La Entry 1 extraída del contenedor Android DTBO coincide con el candidato en `compatible` (`samsung,a235m`, `qcom,sm6225`), MSM ID (`0x206/0x10000`) y board ID (`0x10022/0x09`); no contiene fixups externos. `fdtoverlay` la aplica al DTB GCC A17-3 y el resultado es idéntico byte por byte al DTB embebido. **Compatibilidad básica PASS para el par propuesto**; esto no sustituye la comprobación del selector activo en el DUT ni autoriza por sí mismo una escritura.

El par original propuesto aquí (BOOT `26f078f4…` + DTBO E3-G) quedó superado por el aislamiento FIX1: etapa 2 falló al activar DTB CPUFreq y ese candidato no se debe volver a usar. El Stock 8/8 del 2026-12-12 fue reemplazado por la verificación nueva en `mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`.

## Ejecución física A17-3 — flash GCC y parada segura (2026-12-15)

Con autorización expresa se flashearon únicamente BOOT GCC A17-3 (`26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`) y DTBO E3-G de control (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`). PIT confirmó BOOT 24,576 bloques (96 MiB) y DTBO 2,048 bloques (8 MiB). Heimdall confirmó `BOOT upload successful`, `DTBO upload successful` y reinició el DUT.

Después del reinicio, durante más de 30 s ADB no enumeró el SM-A235M, `lsusb` no mostró dispositivo Samsung y no aparecieron `/dev/ttyACM0/1`; por ello no fue posible iniciar la consola diagnóstica. Se detuvieron las pruebas antes de ejecutar cargas de CPU/GPU o regresiones. No se tocaron SUPER ni userdata. Stock tenía montajes `/data`, `/metadata` y `/cache` RW; no se accedió a ellos desde la sesión experimental.

**Estado en esa ejecución histórica:** `DUT-INCOMPLETE`; el DUT ya fue restaurado y pasó después la verificación actual 8/8. El candidato original no se reintenta; evidencia de la fase original: `first-boot/mission-a17-3/logs/dut-gcc-e3-g/`.


## A17-3 — recuperación y aislamiento más reciente (2026-12-15)

- BOOT/DTBO experimentales se flashearon; tras reinicio no hubo ADB/ACM durante la ventana observada. No se ejecutaron pruebas de CPUFreq/GPU ni regresiones.
- Restaurados solo BOOT/DTBO Stock. Estado actual `boot_completed=1`, kernel `4.19.157-perf`, SELinux Enforcing, pstore vacío; BOOT, DTBO y seis prefijos GPT comparados: `8/8 EXACT MATCH`.
- ABL/bootloader no se escribió y no hay evidencia para culparlo. La causa del fallo no se pudo recuperar de dmesg/pstore experimental. Delta A17-3 aislado en `docs/A17_3_FAILURE_ISOLATION.md`. No reintentar flash sin revisar ese informe y preparar variantes de bisect independientes.

## A17-3-FIX1 — secuencia incremental preparada (2026-12-15)

Se prepararon tres BOOT GCC sin recompilar kernel, con E3-G constante; se ejecutaron etapas 1 y 2. La etapa 1 arrancó; la etapa 2, que solo habilitó CPUFreq por DTB, falló; etapa 3 no se flasheó. Ahora existe además variante GPU E8 + initramfs A17-3 SHA `ad822a5d…`, sin flashear. Detalle y resultados: `first-boot/mission-a17-3-fix1/` y `docs/A17_3_FIX1_REPORT.md`.

La recuperación Stock sigue limitada a BOOT/DTBO y al control 8/8. El initramfs diagnóstico deniega reboot; entre etapas que arranquen se requiere Download Mode físico para aplicar el siguiente BOOT. Se solicita autorización para ejecutar esta secuencia escalonada, detenerse ante la primera falla y restaurar Stock.

## A17-3-FIX1 — resultado físico (2026-12-15)

La etapa 1 (kernel GCC A17-3 + DTB E8 conocido + initramfs A17-2) pasó enumeración y comprobaciones básicas. La etapa 2 cambió solo el DTB al CPUFreq A17-3 y no expuso ADB/ACM tras 28 s; se detuvo la secuencia y no se flasheó etapa 3. Esto aísla el disparador al DTB CPUFreq habilitado o su interacción con el kernel, sin identificar el mecanismo interno. Se restauraron BOOT/DTBO y ADB verificó LineageOS 23.2 GSI sobre kernel 4.19.157-perf. Después se completó una nueva verificación **8/8 EXACT MATCH** con pstore vacío. Informe: docs/A17_3_FIX1_REPORT.md.

## Estado vigente al cierre de FIX1 y preparación GPU (2026-12-15)

- Se conserva sin cambios el BOOT FIX1 etapa 1 validado: `first-boot/mission-a17-3-fix1/stage1-kernel-e8dtb-a17-2ramdisk/boot.img`, SHA256 `b327c508650cf7c65fe9cbba793bc99809d13322cbff2e594d2c23b6b6fc217f`.
- Variante GPU preparada sin kernel rebuild: `first-boot/mission-a17-3-fix1/gpu-accounting-e8dtb-a17-3ramdisk/boot.img`, SHA256 `ad822a5d11888f2882f66739f6b45f20a84b247b3bd641cae0d6a669f477e9ae`, tamaño 26,038,272 B. Mantiene exactamente kernel A17-3 GCC y DTB E8; cambia solo initramfs A17-2→A17-3. `unpack_bootimg` y `cmp` 3/3 PASS. No se ha flasheado; hace falta autorización antes de probarlo.
- Stock 8/8 vigente: `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`. BOOT/DTBO tienen hashes de respaldo exactos; GPT prefijos sda–sdf exactos; `boot_completed=1`, kernel `4.19.157-perf`, SELinux Enforcing, pstore vacío.
- CPUFreq: el fallo de etapa 2 coincide con activar por DT el nodo `qcom-cpufreq-hw`; no hay dmesg del intento fallido. Fuentes 4.19 y 6.6 comparten offsets standard, pero difieren en initcall y secuencia de probe/OPP/clock. Frecuencias exportadas Stock son baseline; no se accedió LUT segura, por tanto no declarar igualdad exacta de LUT.
- Activación diferida es viable en una variante **separada** con `CONFIG_ARM_QCOM_CPUFREQ_HW=m`. Se preparó copia aislada de initramfs con `cpufreq_probe_module` (carga un único path fijo por `finit_module`) y se compiló el ejecutable estático ARM64; hash ELF sin strip `9d5fcf225db21f45af0f0c3663ea81d0d4188a40db323649bcdc73de67af6166`. El host debe guardar dmesg/estado antes de emitir la orden manual; la carga es síncrona y si el probe bloquea podría no haber snapshot posterior. Kernel variante y `.ko` aún no se compilaron; no existe BOOT flashable. No utilizar blacklist de initcall como solución, pues no proporciona registro tardío.
- Espacio libre medido después de preparar BOOT: 8.5 GiB en `/mnt/khaje-linux`. No se inició nuevo CI, no se cambió OpenAndroid-A23 y no se avanzó A17-4.

## Actualización posterior: fallo de gadget GPU y nueva variante A17-2-USB (2026-12-15)

- El BOOT GPU anterior `ad822a5d…` se flasheó con autorización junto al DTBO E3-G. Heimdall confirmó ambas escrituras. La pantalla del DUT mostró Linux, pero no enumeró el gadget `1d6b:0104`, ADB ni ACM. Se detuvieron las pruebas; no hubo dmesg de host ni pruebas funcionales de GPU.
- Stock BOOT/DTBO se restauraron desde `backup-live-2026-12-04/` tras validar los hashes locales. Heimdall confirmó ambas subidas. ADB confirma `boot_completed=1`, kernel `4.19.157-perf`, LineageOS 23.2 GSI, SELinux Enforcing y pstore vacío. KernelSU root no pudo leer los nodos de bloque por la política SELinux; no se relajó la política. El último 8/8 físico completo es el de `first-boot/mission-a17-3-fix1/logs/recovery/stock-final-8of8-comparison.txt`; no afirmar un nuevo readback 8/8 en la restauración más reciente.
- Evidencias de ese intento/restauración: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/postflash-no-gadget.txt` y `stock-restore-2026-12-15.txt`.
- Nueva BOOT preparada, no flasheada: `first-boot/mission-a17-3-fix1/gpu-accounting-a17-2usb-initramfs/boot.img`; SHA256 `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57`, 26,038,272 B. Reutiliza sin rebuild el kernel A17-3 y DTB E8, y el rootfs A17-2 completo. `init_main.c` conserva exactamente el orden y configuración USB A17-2. Los comandos de GPU son manuales; `gpu_tracefs_mount` solo permite el montaje luego de Dual-ACM enlazado con `ttyGS1`, y `gpu_mem_trace` queda bloqueado hasta ese montaje. Host suite 107/107; lista de archivos rootfs idéntica a A17-2; `unpack_bootimg`/cmp 3/3.
- Esta nueva imagen tiene SHA distinto al BOOT `ad822a5d…` autorizado anteriormente. No se flasheará sin autorización para esta revisión concreta. No recompilar kernel, alterar DTB E8 ni modificar A17-2 validado.
- El CI independiente `49586442993` de CPUFreq como módulo continúa en ejecución en GitHub Actions; `EXPECTED_TREE` y resolución Kconfig pasaron; el build GCC aún estaba en curso al actualizar este handoff.
- Libre en `/mnt/khaje-linux`: 8.4 GiB medidos. No se escribieron UFS, GPT, ABL, SUPER ni userdata.

## Resultado del intento GPU fdce2089 (2026-12-15)

- Se flasheó con autorización BOOT `fdce20890e70cbb0fae941a76f513217c37dbdd4e11f89fb0391659c0fa76f57` + DTBO E3-G `2758b258…`; ambos hashes pasaron y Heimdall confirmó uploads.
- El gadget Dual-ACM apareció y el daemon alcanzó READY. `gpu_tracefs_mount` manual pasó después de Dual-ACM. `gpu_mem_total` era legible; start/stop tracefs pasaron. `gpu_info` confirmó MSM DRM minor 0, Adreno 610, runtime active y firmware cargado.
- `gpu_mem_account_probe` falló al crear GEM (`GEM allocation ioctl`); el ring buffer no registró eventos. Conforme a la regla stop-on-failure no se reintentó ni se probaron multi-contextos, DMA-BUF, Freedreno, Turnip o regresiones.
- Stock BOOT/DTBO se restauraron, hashes de entrada comprobados y uploads exitosos. ADB confirma `boot_completed=1`, `4.19.157-perf`, LineageOS 23.2 GSI y SELinux Enforcing. El readback 8/8 posterior no se intentó: SELinux ya había denegado el acceso a los bloques, sin cambios a política.
- Evidencias: `first-boot/mission-a17-3-fix1/logs/gpu-accounting/attempt-fdce2089-result.txt`. CI `49586442993` compiló, pero falló en el paso de validación; nueva corrida `49596432700` está en curso con captura del comando que falle.


---

## Actualización Final — Congelación `a17-3-backports-dut-go` y Handoff a OpenAndroid-A23 (2026-12-15)

- **Candidato congelado (`a17-3-backports-dut-go`):**
  - Directorio congelado (`0444`): `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-3-backports-dut-go/`
  - `boot-a17-3-backports-dut-go.img` (`42802314e2e24e3a771664997f8e8ea49ed11d2ada52f8d860a8f0715105bd69`) — kernel GCC integrado `ecdb577f...` (`6.6.163-00091-gf6b81a358b98`, `CONFIG_ARM_QCOM_CPUFREQ_HW=y`) + DTB CPUFreq recompilado con `DTC_FLAGS="-@"` (`628d395e...`, `276` símbolos `/__symbols__`, `libufdt 780c3b0f` + `E3-G` PASS `+3 870 B`) + initramfs GPU Accounting v2 (`35df9288...`, `G_MSM_BO_WC`).
  - Etiqueta Git **`a17-3-backports-dut-go`** aplicada en kernel (`2cf39cf8c`) y CI (`04fd343`, subida a `origin`).
- **Resultados físicos cerrados hoy:**
  1. **GPU Accounting (`6b5b97c2...`):** PASS completo (`gpu_probe_submit`, `gpu_mem_account_probe` PRIME sin doble conteo, Freedreno ES 3.2 `144` eventos, Turnip Vulkan `20` eventos `0→176128→0`, `0` fallos SMMU).
  2. **CPUFreq (`42802314...`):** PASS completo (`policy0` + `policy4`, `14/14` frecuencias exactas a Stock, `qcom-cpufreq-hw`, `schedutil`, `CPU_FREQ_TIMES_TEST: PASS` en `cpu0` y `cpu4`) + `DM_DEFAULT_KEY_TEST: PASS` + `UID_SYS_STATS_TEST: PASS` + `TRACE_GPU_MEM_TEST: EVENT_PRESENT`.
  3. **Variante modular (`=m`, `49605216098`):** descartada tras fallar `1c16145d...` (`=m` + DTB `-@`) y Candidato A `d67dc4b0...` (`=m` + DTB `E8`) antes de Dual-ACM.
- **Handoff definitivo a `OpenAndroid-A23`:** [`A17_3_OPENANDROID_A23_HANDOFF.md`](A17_3_OPENANDROID_A23_HANDOFF.md).
- **Pendientes antes de A17-4 / Android boot:** regresión conjunta completa de periféricos sobre `42802314...` (`OpenDisplay`, `OpenTouch`, `GPU DVFS`, `OpenUFS RO`, `OpenPower`), validación física Clang/LLVM (`49467385056` con DTB `-@`) e integración `/vendor` abierto en `OpenAndroid-A23`.
- **Estado del teléfono:** Stock `4.19.157-perf` (`fdf58351...` / `9d490f7e...`) restaurado y verificado por ADB (`SELinux Enforcing`).
