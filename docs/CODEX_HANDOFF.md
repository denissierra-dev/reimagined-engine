# CODEX HANDOFF — Proyecto Khaje Core A23 (Linux 6.6.163 / Android 16–17)

- **Fecha de transferencia:** 2026-12-14 (`17:54 CST`)
- **Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, S/N `R58T43LK9LJ`, rev 09)
- **SoC:** Qualcomm Snapdragon 680 (`SM6225` / Khaje)
- **Kernel base:** Linux `v6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`)
- **Estado del teléfono al cierre:** **Stock Samsung `4.19.157-perf` restaurado y verificado `8/8 EXACT MATCH`** (`BOOT`, `DTBO`, `6/6` GPT `sda..sdf`, `SELinux Enforcing`, `pstore` vacío).
- **Estado actual de fase:** **A17-2 completada en silicio con veredicto `DUT-INCOMPLETE`** (0 regresiones de hardware, `DM_DEFAULT_KEY` PASS, `UID_SYS_STATS` PASS; `CPU_FREQ_TIMES` y `TRACE_GPU_MEM` pendientes de prerrequisitos técnicos en A17-3). **No iniciar A17-3 ni flashear/compilar sin autorización expresa del usuario.**

---

## 1. Estado de Repositorios, Ramas, Worktrees, Commits y Etiquetas

### 1.1 Árbol del Kernel (`/mnt/khaje-linux/home/linux-6.6` y worktrees)

- **Worktree activo (A17-1 / A17-2):** `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-ft7b`
  - **Rama:** `khaje-core/sm6225-6.6-e8-ft10`
  - **HEAD:** `c4e5bbdc8` (árbol de trabajo **limpio**, 0 cambios sin commit)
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
  - **HEAD:** `635083f` (`ci(a17-2): add Patches 9203-9207 (ACK backports) and independent Clang/LLVM workflow`, árbol **limpio**)
  - **Etiquetas congeladas:** `a17-1-fix1-novgem-dut-go` (`8c6b9e4`), `e8-dut-gpu-dvfs-stable` (`eb22491`), `e8-dut-gpu-probe-320mhz-pass` (`38d227c`), `e8-dut-gpu-ctrl-v2-stable`, `e8-dut-samsungref66-v3-provisional-freeze`.

---

## 2. Ubicación Exacta de Fuentes, Herramientas y Artefactos

| Elemento | Ruta exacta | Notas |
|---|---|---|
| Kernel base Linux `6.6.163` | `/mnt/khaje-linux/home/linux-6.6` | Solo lectura / referencia (`e2bb30811`) |
| Worktree kernel activo A17 | `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-ft7b` | Rama `khaje-core/sm6225-6.6-e8-ft10`, HEAD `c4e5bbdc8` |
| Docs permanentes (`ci-repo`) | `/mnt/khaje-linux/home/KhajeCore-A23/ci-repo/docs/` | `KHAJE_CORE_PROGRESS.md`, `KHAJE_CORE_BUILD_REPORT.md`, `KHAJE_CORE_PENDING.md`, `OPEN_SOURCE_DRIVER_MATRIX.md`, `CODEX_HANDOFF.md` |
| Worktree CI / Parches `9201–9207` | `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8-ft8a/` | Workflows `.github/workflows/a235m-e8-mission-7.39.18-ft10.yml` (GCC) y `a235m-a17-clang-llvm.yml` (Clang/LLVM) |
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

## 5. Estado del Workflow Independiente Clang/LLVM (`49420831716`)

- **URL:** [`https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716)
- **Workflow:** `.github/workflows/a235m-a17-clang-llvm.yml` (registrado en `main` commit `93fca5c` y en `ci/a235m-e8-mission-7.39.18-ft10` commit `635083f`).
- **Estado al momento del handoff (`2026-12-14 17:54 CST`):** **`in_progress`** — pasos `1–6` completados con éxito (instalación Clang/LLVM/LLD, reconstrucción exacta A17-2 sobre `v6.6.163`, resolución Kconfig con `CONFIG_CFI_CLANG=y` y `CONFIG_SHADOW_CALL_STACK=y`); paso `7` (`Build ARM64 Image, Image.gz, modules and DTBs with Clang/LLVM`) en ejecución (primera compilación sin caché Clang).
- **Primera acción recomendada para Codex (solo lectura):** consultar `gh run view 49420831716 --repo denissierra-dev/reimagined-engine` para registrar la conclusión final y, si pasó, descargar su `.config` y verificar si cubre los símbolos dependientes de Clang (`CFI_CLANG`, `SHADOW_CALL_STACK`) frente a `compatibility_matrix.202404.xml` sin tocar el baseline GCC.

---

## 6. Backports Implementados, Bloqueos y Parches Pendientes

### Implementados en `khaje-core/sm6225-6.6-e8-ft10` (`Patches 9201–9207`)
- `9201` (`b8f6137e0`): Fragmento independiente `arch/arm64/configs/khaje-core-a17.config`.
- `9202` (`cd91b553a`): Desactivación de `CONFIG_DRM_VGEM` (`# CONFIG_DRM_VGEM is not set`) para mantener `drm/msm` en `minor 0`.
- `9203` (`ce8a4775b`): `DM_DEFAULT_KEY` + `bi_skip_dm_default_key` adaptado a `blk_crypto_init_key()` upstream `6.6.163` (`v2`, rechaza `wrappedkey_v0` con `-EOPNOTSUPP`).
- `9204` (`bf59757b3`): `CPU_FREQ_TIMES` desde ACK `android15-6.6` (sin GKI vendor hooks).
- `9205` (`9b4ee5b0e`): `UID_SYS_STATS` + `syscfs` en `task_io_accounting` / `fs/sync.c` + hook directo `uid_sys_stats_task_exit()` en `kernel/exit.c`.
- `9206` (`0719a8b5d`): Exposición de prompt Kconfig `TRACE_GPU_MEM` en `drivers/gpu/trace/Kconfig`.
- `9207` (`c4e5bbdc8`): Activación de los 4 símbolos en `khaje-core-a17.config`.

### Bloqueos técnicos demostrados físicamente (pendientes para A17-3)
1. **CPUFreq (`CPU_FREQ_TIMES`):**
   - **Evidencia:** `/proc/self/time_in_state` existe pero devuelve `0 B` porque `ls /sys/devices/system/cpu/cpu0` no tiene subdirectorio `cpufreq/` (`dmesg grep cpufreq` = `0` líneas).
   - **Causa raíz:** El DTB congelado `E8` no activa todavía el nodo DT `qcom-cpufreq-hw` (OSM/EPSS de `SM6225`), de modo que no hay `cpufreq_policy` registrada en `cpu0..7`.
   - **Acción en A17-3 (requiere autorización para tocar DTB):** Auditar el nodo `cpufreq_hw` / tablas OPP exactas del `a23-running.dts` / `kernel-4.19.157` (sin inventar frecuencias ni voltajes), verificar `CONFIG_ARM_QCOM_CPUFREQ_HW=y` y validar físicamente `/proc/self/time_in_state`.
2. **GPU Memory Accounting (`TRACE_GPU_MEM`):**
   - **Evidencia:** `# CONFIG_FTRACE is not set` en `.config` (`49386472931`), por lo que `/sys/kernel/tracing/events/gpu_mem/gpu_mem_total` devuelve `-ENOENT` (`-2`); además, `drivers/gpu/drm/msm/` en Linux `6.6.163` tiene **`0` llamadas a `trace_gpu_mem_total()`**.
   - **Acción en A17-3:** (a) Habilitar `CONFIG_FTRACE=y` / `CONFIG_TRACING=y` (y `CONFIG_DYNAMIC_FTRACE=y` si procede) en `khaje-core-a17.config`; (b) preparar un parche mínimo y trazable en `drivers/gpu/drm/msm/msm_gem.c` (o `msm_drv.c`) que emita `trace_gpu_mem_total(0, pid, size)` en altas/bajas de GEM BO conforme a `include/trace/events/gpu_mem.h` y `gpuservice` de Android.
3. **Pendiente no bloqueante (auditoría A17-1-FIX1):** Descubrimiento dinámico de nodos DRM (`/dev/dri/card*`, `/dev/dri/renderD*` inspeccionando `DRM_IOCTL_VERSION` == `"msm"`) en las herramientas de diagnóstico, como cambio independiente.

---

## 7. Estado de OpenAndroid-A23 y Coordinación

- **Espacio independiente:** `/mnt/khaje-linux/home/OpenAndroid-A23/` (ver `OPENANDROID_A23_PROGRESS.md`).
- **Estado actual:** `AOSP-0` completada offline (GSI AOSP 17 QPR2 `aosp_arm64-exp-CP4A.261205.010-16984108-d7a143cd.zip`, `system.img` raw ext4 SAR `1.95 GiB`, `vbmeta.img` AVB0 `flags=0x2`, `AOSP17_COMPATIBILITY_MATRIX.md`).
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
   - `make -C /mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-2/initramfs-src test arm64` (`105/105` tests host PASS, `-Wall -Wextra -Werror -ffreestanding -nostdlib -static`, sin `libc.a`).
3. **Empaquetado `boot.img` (offsets exactos de Stock — OBLIGATORIOS porque `Image.gz` supera `16 MiB`):**
   - `mkbootimg --header_version 2 --base 0x00000000 --kernel_offset 0x00008000 --tags_offset 0x01e00000 --dtb_offset 0x01f00000 --ramdisk_offset 0x02000000 --second_offset 0x00f00000 --pagesize 4096 --os_version 14.0.0 --os_patch_level 2024-05`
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

- **Almacenamiento en `/mnt/khaje-linux` (`/dev/loop9`):** `74 GiB` totales, `60 GiB` usados, **`15 GiB` libres (`81 %`)**. Mantener todos los artefactos y builds dentro de `/mnt/khaje-linux` y limpiar directorios temporales de staging.
- **Lista de arranque para Codex al iniciar A17-3 (tras autorización del usuario):**
  1. Leer este `CODEX_HANDOFF.md` y revisar el estado final de CI Run [`49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716) (Clang/LLVM).
  2. **No repetir** las validaciones ya cerradas (`E8`, `A17-1-FIX1-NOVGEM`, `DM_DEFAULT_KEY` RAM-only, `UID_SYS_STATS`).
  3. Implementar en commits independientes y trazables sobre `khaje-core/sm6225-6.6-e8-ft10`:
     - Habilitación de `CONFIG_FTRACE` / `CONFIG_TRACING` + productor `trace_gpu_mem_total()` en `drivers/gpu/drm/msm/`.
     - Solo si el usuario autoriza modificar el DTB congelado: habilitación auditada de `qcom-cpufreq-hw` (OSM/EPSS) en `SM6225` para activar `/proc/self/time_in_state` (`CPU_FREQ_TIMES`).
  4. Respetar estrictamente las restricciones permanentes: nunca montar/modificar `userdata`, nunca habilitar `QCOM_ICE`/`SCSI_UFS_CRYPTO` sin autorización explícita, preservar todos los candidatos congelados y mantener separación estricta entre evidencia, hipótesis y requisitos oficiales.
