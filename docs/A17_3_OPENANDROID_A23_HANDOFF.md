# Handoff Definitivo a OpenAndroid-A23 — Candidato Congelado `a17-3-backports-dut-go`

- **Fecha:** 2026-12-15
- **Proyecto Kernel:** Khaje Core A23 (`Linux 6.6.163`, `SM6225 / Snapdragon 680`, `SM-A235M` rev 09)
- **Tag congelado:** **`a17-3-backports-dut-go`** (`2cf39cf8c` en `khaje-core/sm6225-6.6-e8-ft10`, `04fd343` en `ci/a235m-e8-mission-7.39.18-ft10`, tree `a0168fdea5540240994c7a77ab189ed3b8f03036`)
- **CI GCC de referencia:** [`49467366397`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467366397) (`Linux 6.6.163-00091-gf6b81a358b98`, `CONFIG_ARM_QCOM_CPUFREQ_HW=y`)
- **Artefactos congelados (`chmod 0444`):** `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-a17-3-backports-dut-go/`
  - `boot-a17-3-backports-dut-go.img` (`42802314e2e24e3a771664997f8e8ea49ed11d2ada52f8d860a8f0715105bd69`)
  - `Image.gz` (`ecdb577fd1d17d20863fd5c916228cf0d16b662b192501f2d5eb72c2637d5ef6`)
  - `sm6225-samsung-a235m-a17-cpufreq-symbols.dtb` (`628d395e2734d59be1355541e363b908a0e002643aa5b67691ade528fd59ee9b`, compilado con `DTC_FLAGS="-@"`, `276` símbolos `/__symbols__`)
  - `dtbo-control-e3-g.img` (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)

---

## 1. Capacidades Validadas en Silicio (`SM-A235M`) para Android 16 / 17

| Subsistema / Backport ACK | Estado físico verificado | Contrato exacto para `OpenAndroid-A23` |
|---|---|---|
| **`DM_DEFAULT_KEY` + `blk-crypto-fallback`** | **PASS** (RAM-only `/dev/loop0` → `/dev/dm-0`, `0/65536` errores, `0/16` texto claro) | Usar cifrado de metadatos estándar **`v2`** (`aes-256-xts` / `aes-xts-plain64`) en `fstab`; **NO** usar `wrappedkey_v0` (rechazado con `-EOPNOTSUPP` / `-95`). `QCOM_ICE` y `SCSI_UFS_CRYPTO` permanecen deshabilitados. |
| **`UID_SYS_STATS` + `syscfs`** | **PASS** (`/proc/uid_cputime/show_uid_stat`, `/proc/uid_io/stats` `syscfs`, `/proc/uid_procstat/set`) | Listo para `storaged` y `BatteryStats` de AOSP 17. |
| **`TRACE_GPU_MEM` + `FTRACE`/`tracefs`** | **PASS** (`gpu_probe_submit` `12` eventos, `gpu_mem_account_probe` PRIME sin doble conteo `0→4096→12288→8192→0`, Freedreno ES 3.2 `144` eventos hasta `29.84 MB`, Turnip `20` eventos `0→176128→0`) | Evento `/sys/kernel/debug/tracing/events/gpu_mem/gpu_mem_total` (y `tracefs` montable en `/sys/kernel/tracing`); agregación por PID y `pid=0` deduplicado por identidad DMA-BUF; compatible con `gpuservice`. |
| **`CPU_FREQ_TIMES` + `qcom-cpufreq-hw` (`=y`)** | **PASS** (`policy0` `0–3` `300000..1900800`, `policy4` `4–7` `300000..2400000`, **`14/14` frecuencias exactas a Stock**; `schedutil`; `/proc/self/time_in_state` incrementado bajo carga) | PowerHAL / `thermal` / `ActivityManager` disponen de `policy0` y `policy4` nativos y `/proc/<pid>/time_in_state` activos sin parches de OPP ni voltajes artificiales. |
| **Gráficos DRM/MSM y Empaquetado** | **PASS** (`drm/msm` en `minor 0`, `CONFIG_DRM_VGEM` deshabilitado, Adreno 610 `FD610` + Turnip `0` fallos SMMU) | `minigbm_msm`, `Mesa Freedreno/Turnip` (Bionic) y `drm_hwcomposer` (HWC3) deben descubrir dinámicamente `/dev/dri/card*` y `/dev/dri/renderD*` verificando `msm`. |

---

## 2. Reglas Obligatorias de Empaquetado `boot.img` y `DTB` para `OpenAndroid-A23`

1. **Offsets obligatorios en `mkbootimg` (`header_version 2`, `pagesize 4096`):**
   - `--base 0x0 --kernel_offset 0x8000 --tags_offset 0x01e00000 --dtb_offset 0x01f00000 --ramdisk_offset 0x02000000 --second_offset 0x0`
   - *Motivo:* `Image.gz` supera los `16 MiB` (`18.14 MB`); usar `ramdisk_offset=0x01000000` provoca solapamiento.
2. **DTB con `/__symbols__` (`DTC_FLAGS="-@"`):**
   - El ABL Samsung (`LinuxLoader.efi`, `libufdt 780c3b0f`) **aborta en `ApplyOverlay` (`Error: Dtb overlay failed`)** si el DTB base carece de `/__symbols__`. Usar exclusivamente el DTB congelado `628d395e...` (o futuros DTBs compilados con `-@`) junto a `dtbo-control-e3-g.img` (`2758b258...`).
3. **Variante modular (`CONFIG_ARM_QCOM_CPUFREQ_HW=m`) descartada:**
   - Las pruebas físicas demostraron que `=m` (`1c16145d...` y `d67dc4b0...`) falla en el arranque antes de Dual-ACM. Mantener **`CONFIG_ARM_QCOM_CPUFREQ_HW=y`**.
4. **Almacenamiento / `userdata` Stock:**
   - No montar, formatear ni descifrar `userdata` real de Stock durante pruebas de laboratorio hasta definir la estrategia aislada de `/data` en `AOSP-2`.

---

## 3. Pendientes Antes de Arrancar Android 17 GSI (`AOSP-1` / `AOSP-2` / Regresión Conjunta)

- **Del lado Khaje Core (pendiente de autorización física):**
  1. Batería de regresión conjunta completa sobre **`42802314...`** (`a17-3-backports-dut-go`): `OpenDisplay` (`1080×2408@90Hz` + brillo `32→127→76`), `OpenTouch` (10 dedos reales + `IRQ 89`), `GPU DVFS` (`6/6` OPPs `320..1114.8 MHz`), `OpenUFS` RO (`6/6 MATCH`), `OpenPower` (`16/16` TSENS) y `OpenUSB`. *(Nota: los 4 backports ACK ya se validaron en este kernel; falta revalidar los subsistemas de periféricos juntos en un mismo arranque).*
  2. Validación física de la variante paralela **Clang/LLVM** (`49467385056`, `CFI_CLANG` + `SHADOW_CALL_STACK`) con el DTB `-@` `628d395e...` (si se requiere soporte GKI Clang).
- **Del lado `OpenAndroid-A23`:**
  1. Construir `/vendor` abierto (`target-level="202404"`, `SELinux 202404`, `Mesa Freedreno/Turnip`, `minigbm_msm`, `drm_hwcomposer` HWC3, HALs AIDL mínimos, `fstab` `v2` sin `wrappedkey_v0`) sin modificar el espacio de Khaje Core.
  2. Integrar `ramdisk` `first_stage_init` compatible con `boot.img` `header_version 2` y estrategia `/data` de laboratorio antes de cualquier primer arranque conjunto.
