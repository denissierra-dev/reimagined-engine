# MISIÓN 7.26 — E5: SM6225 Hardware Bring-up — Informe Técnico Completo

**Fecha:** 2026-12-05 / 2026-12-06 UTC  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`, ADB `R58T43LK9LJ`)  
**Estado de la misión:** **PRUEBA FÍSICA CONTROLADA DE E5 EXITOSA — LINUX 6.6.163 ACTIVO EN USERSPACE CON USB ACM (`1d6b:0104`, `/dev/ttyACM0`) Y ESTABILIDAD CONTINUA >5 MINUTOS VERIFICADA**

---

## 1. Fase A — Preservación e independencia de desarrollo

- **Referencia inmutable E4:** Todos los artefactos de [`first-boot/mission-7.25/`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.25/) superaron `sha256sum -c MISSION_7_25_SHA256SUMS.txt` (**14/14 PASS**). No han sido modificados.
- **Respaldos originales 4.19.157:** [`backup-live-2026-12-04/boot.img`](file:///home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/boot.img) (`fdf58351...`) y [`dtbo.img`](file:///home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo.img) (`9d490f7e...`) verificados intactos e idénticos a las particiones activas del dispositivo.
- **Árbol base `worktrees/linux-6.6`:** Intacto en `f2b0b8d31` (`khaje-core/sm6225-6.6`). Kernel funcional Samsung `4.19.157` intacto.
- **Nuevo worktree independiente para E5:** [`/home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5) en rama `khaje-core/sm6225-6.6-e5`.
- **Reutilización binaria verificada:** Se conservan **sin recompilar** el `Image.gz` (`6.6.163-00026-gd9399bbfbb82`), `initramfs-khaje-diag-v2.cpio.gz` y `dtbo-control-e3-g.img` de E4.

---

## 2. Fase B y Fase C — Hallazgos confirmados sobre H1–H4

### Hechos confirmados con evidencia de código fuente y hardware vivo

1. **H1 — TLMM / Pinctrl (HIPÓTESIS CAUSAL PRIMARIA DEL FALLO XPU/NOC EN E4 — AISLAMIENTO INDIVIDUAL PENDIENTE):**
   - **Traducción de direcciones verificada (NO era error):** La base única `0x400000` de Samsung 4.19 con offsets `WEST=+0x100000`, `SOUTH=+0x500000`, `EAST=+0x900000` traduce exactamente a las tres regiones de `sm6115.dtsi` (`0x500000`, `0x900000`, `0xd00000`). Los 113 GPIOs (`0..112`) tienen **0 discrepancias de tile** y los pines especiales (`sdc1_*=0x575000`, `sdc2_*=0x973000`, `ufs_reset=0x578000`) coinciden en dirección física exacta ([`audit_pinctrl.py`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/audit_pinctrl.py)).
   - **Mecanismo de violación XPU identificado en código fuente y hardware vivo:** El dispositivo físico SM-A235M ejecuta `CONFIG_FINGERPRINT_SECURE=y` (`CONFIG_SEC_FACTORY=n`, `CONFIG_MST_LDO=n`, confirmado en `/proc/config.gz` vivo) y [`pinctrl-khaje.c:1539-1547`](file:///mnt/khaje-linux/home/kernel-4.19.157/drivers/pinctrl/qcom/pinctrl-khaje.c#L1539-L1547) declara `khaje_reserved_gpios = {14, 15, 16, 17, -1}` (QUPv3 SE5 SPI, propiedad de TrustZone/XPU). Por el contrario, QUPv3 SE0 SPI (`GPIO 0–3`, `4a80000.spi` touchscreen) es HLOS activo en SM-A235M.
   - En Linux 6.6, `sm6115_tlmm_init` se registra en `arch_initcall` (`0xffff800081e6af14`) y prueba sincrónicamente `pinctrl@500000` durante `of_platform_default_populate_init` (`arch_initcall_sync`). [`drivers/gpio/gpiolib.c:876-882`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/gpio/gpiolib.c#L876-L882) invoca `msm_gpio_get_direction(gc, i)` para todo `i` válido (`0..113`). Al faltar `gpio-reserved-ranges` en E4, la lectura de `GPIO_14` (`readl(0x0050E000)`) alcanza un registro protegido por XPU/TrustZone en el arranque temprano. *(Nota: dado que E5 modifica varias variables a la vez, el aislamiento causal exclusivo de GPIO 14 frente al resto de nodos deshabilitados en E5 queda pendiente de validación incremental.)*
   - **Solución nativa:** `gpio-reserved-ranges = <14 4>;` en `&tlmm` (soportado nativamente por `gpiolib.c:481-544` en `Image` E4 sin recompilar ni duplicar `pinctrl-sm6115.c`).

2. **H2 — Interconnect / NoC (`qnoc-sm6115.c`):**
   - Los 15 IDs RPM master/slave presentes en `sm6115.c` coinciden 100 % con `running.dts`, y todos sus nodos tienen `ap_owned = false`, por lo que `qnoc_probe()` **no realiza escrituras MMIO QoS** ([`icc-rpm.c:550`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/icc-rpm.c#L550)).
   - Sin embargo, `sm6115.c` carece de nodos exclusivos de SM6225 (`MASTER_UFS_MEM=167`, `SLAVE_QHS_UFS_MEM_CFG=262`, `fab_gpu_vert=165/266`), manipula `RPM_SMD_IPA_CLK` y clocks AXI en probe y registra `.sync_state = icc_sync_state`.
   - **Acción:** Deshabilitado en E5 Stage 0 (sin dependencias rotas) y diferido a Stage 4.

3. **H3 — SMMU, Crypto BAM y XPU:**
   - **`cryptobam@1b04000` (`bam_dma.ko`, built-in):** Riesgo real XPU/NoC porque [`bam_dma.c:1204-1207`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/dma/qcom/bam_dma.c#L1204-L1207) lee `0x01b05000`/`0x01b05008` sin voto NoC en CE0 compartido con TZ (`qcom,ce-hw-shared`), mientras `qcrypto.ko` ni siquiera está built-in. **Deshabilitado** junto a `crypto@1b3a000` y `rng@1b53000`.
   - **`apps_smmu@c600000`:** MMIO (`0xc600000+0x80000`), 65 IRQs (`SPI 81, 88..151`) y Stream ID USB (`0x120`) 100 % idénticos a Stock; `arm-smmu-qcom.c` soporta `qcom,sm6115-smmu-500` con `bypass_quirk`. Se mantiene habilitado para DMA de `usb_dwc3`.
   - **`adreno_smmu@59a0000`:** Diferido en E4 (sin `gpucc` built-in); deshabilitado explícitamente en E5 Stage 0.

4. **H4 — Clocks, USB HS PHY, PM6125 y otros periféricos:**
   - **GCC (`gcc-sm6225.c`):** 164/164 clocks y 13/13 resets coinciden con `gcc-khaje.c` (0 diferencias de offset).
   - **Bug real detectado en `&usb_hsphy` (`sm6225.dtsi:245`):** Faltaba el clock `"cfg_ahb"` (`<&gcc GCC_AHB2PHY_USB_CLK>`, `0x1d008`) presente en Stock `running.dts:7145` y soportado por `phy-qcom-snps-femto-v2.c:154`. **Corregido en `sm6225.dtsi`.**
   - **Voltajes mínimos PM6125 USB PHY:** En el dispositivo vivo `l4=0.880 V`, `l12=1.704 V`, `l15=3.050 V`. Elevados los mínimos de `vreg_l12a` (`1704000 uV`) y `vreg_l15a` (`3050000 uV`) en `sm6225-samsung-a235m.dts`.
   - **Discrepancia `rpm-stats` (`0x4690000` vs Stock `0x4600000` + `0x4690014`):** Sin impacto en E4 (`qcom_stats` no built-in), deshabilitado en E5 Stage 0 y documentado para Stage 6.
   - **Descartados como ejecutables en E4 por prueba binaria ([`e4-driver-matches.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/audit/e4-driver-matches.txt)):** `gpucc`, `dispcc`, `gmu_wrapper`, `crypto`, `rng`, `rpm-stats`, `master-stats`, `pm8998-pon` no tienen driver built-in en `Image` E4.

---

## 3. Fases D, E y F — Entregables, commits y verificación

### Documentación generada
1. [`MISSION_7_26_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/MISSION_7_26_REPORT.md) (este informe)
2. [`SM6225_HARDWARE_COMPATIBILITY_MATRIX.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_HARDWARE_COMPATIBILITY_MATRIX.md)
3. [`SM6225_MMIO_AUDIT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_MMIO_AUDIT.md)
4. [`SM6225_DRIVER_DEPENDENCY_GRAPH.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/SM6225_DRIVER_DEPENDENCY_GRAPH.md)
5. [`E5_MINIMAL_BOOT_REPORT.md`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/E5_MINIMAL_BOOT_REPORT.md)
6. [`MISSION_7_26_SHA256SUMS.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/MISSION_7_26_SHA256SUMS.txt)

### Commits reproducibles en `worktrees/linux-6.6-e5` (`khaje-core/sm6225-6.6-e5`)
- `03e47f31b` — `arm64: dts: qcom: sm6225: fix TLMM TZ-reserved GPIOs and SM-A235M USB/CE0 wiring`
- `ddd50f15e` — `arm64: dts: qcom: sm6225: add E5 minimal hardware bring-up DTS for SM-A235M`

### Candidato E5 ejecutado físicamente (autorizado)
- **BOOT:** [`boot-e5-minimal-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/boot-e5-minimal-linux-6.6.img) — `14 712 832` B — SHA256 `661474773b824714b1891ffe24f3b4a4c283655a77283d0e119d3770a9161b50`
- **DTBO:** [`dtbo-control-e3-g.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.26/candidate/dtbo-control-e3-g.img) — `4 096` B — SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Validación offline ABL / `libufdt 780c3b0f`:** `PASS` (`out_fdt_size = 76 467`, `used = 72 597`, `slack = +3 870 B`, `0-line` DTS diff en los 4 motores).

---

## 4. Prueba física controlada de E5 — Resultados verificados

Tras la autorización explícita del propietario, se ejecutó el preflight vivo ([`preflight-live/`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/preflight-live/hashes-pre.txt)) y se flashearon exclusivamente `BOOT` y `DTBO` vía `heimdall v2.2.2` ([`heimdall-flash-e5.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/heimdall-flash-e5.log)).

### Cronología verificada (UTC)
- `2026-12-06T04:37:59Z` — `adb reboot download` enviado tras captura de estado inicial (`reset_history-before.log`, `pstore-before.log`, `hashes-pre.txt`).
- `2026-12-06T04:38:11Z` — Download Mode detectado (`04e8:685d`, `Bus 003 Device 074`).
- `2026-12-06T04:38:29Z` → `04:38:35Z` — `heimdall flash --BOOT boot-e5-minimal-linux-6.6.img --DTBO dtbo-control-e3-g.img` completado (`rc=0`, reinicio automático).
- **`2026-12-06T04:38:46Z` (+11 s desde fin de flasheo)** — **Enumeración USB High Speed (480 Mbps) del gadget Linux 6.6** en el host ([`host-kernel-journal-e5.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/host-kernel-journal-e5.log), [`e5-lsusb-v-1d6b-0104.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/e5-lsusb-v-1d6b-0104.txt)):
  - `Bus 003 Device 075: ID 1d6b:0104 Linux Foundation Multifunction Composite Gadget`
  - `bcdDevice = 6.06` *(generado por `libcomposite` de Linux 6.6; stock 4.19 reporta `4.19`)*
  - `Manufacturer = KhajeCore6.6` · `Product = SM-A235M FirstBoot Diag` · `SerialNumber = KHAJE66DIAG`
  - Driver host: `cdc_acm 3-3:1.0: ttyACM0: USB ACM device`
- `2026-12-06T04:43:11Z` → `04:44:28Z` — Tras habilitar permisos de lectura/escritura en `/dev/ttyACM0`, captura continua de **16 tramas completas consecutivas** (`7 888` bytes, 1 trama cada `5.0 s`) en [`e5-ttyACM-capture.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/e5-ttyACM-capture.log):
  ```text
  === KHAJE_CORE_FIRST_BOOT ===
  KHAJE_CORE_FIRST_BOOT=OK
  UNAME=Linux 6.6.163-00026-gd9399bbfbb82 aarch64
  DT_MODEL=Samsung Galaxy A23 4G (SM-A235M, rev09)
  UPTIME=0.77 5.29
  CPU_COUNT=8
  MEMINFO=MemTotal:        3536752 kB | MemFree:         3506448 kB | MemAvailable:    3436768 kB
  ELF_RW_CHECK: data=1 bss_zero=1
  STAGES: devtmpfs=0 dev_tmpfs=0 proc=0 sysfs=0 configfs=0 pstore=0
  DEVS: kmsg=1 console=0 pmsg0=1 ttyGS0=1
  USB_UDC=4e00000.usb (ACM_BOUND)
  === KHAJE_CORE_FIRST_BOOT_END ===
  ```
- **`2026-12-06T04:44:28Z` (342 s = 5 min 42 s continuos)** — Ventana de observación inicial de 5 minutos **SUPERADA SIN INCIDENTES** ([`E5_USB_STABILITY.log`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/E5_USB_STABILITY.log), [`post-5min-lsusb.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e5-linux-6.6-test-2026-12-05/post-5min-lsusb.txt)): el dispositivo mantuvo invariable `Bus 003 Device 075`, **0 desconexiones USB, 0 reinicios, 0 disparos de watchdog**. El entorno **Linux 6.6 permanece activo** en el dispositivo conforme a la instrucción del propietario.

### Comparación directa E4 (5 arranques, M7.25) frente a E5 (M7.26)

| Criterio | E4 (Misión 7.25 — 5 arranques `RWC=141, 142, 143, 146, 147`) | E5 Minimal (Misión 7.26 — prueba física controlada) |
|---|---|---|
| Superación de ABL (`Exit EBS`) | Sí (5/5 arranques) | **Sí** (superado + `DT_MODEL` heredado de `dtbo-control-e3-g.img` Entry[1]) |
| 8/8 núcleos activos | Sí (evidencia forense post-mortem) | **Sí (`CPU_COUNT=8`, `UPTIME=0.77 5.29` al llegar a PID 1)** |
| Fallos TZ (`NOC_ERROR` / `XPU_VIOLATION`) | **Sí — 5/5 terminaron en bootloop / `TZBSP_ERR_FATAL_{NOC_ERROR,XPU_VIOLATION}`** | **Ausentes durante >5 min 42 s continuos (0 reinicios)** |
| Ejecución de `initramfs-khaje-diag-v2` | No alcanzada | **Alcanzada (`KHAJE_CORE_FIRST_BOOT=OK`, 6/6 montajes `rc=0`)** |
| Enumeración USB ACM `1d6b:0104` | No alcanzada | **Activa (`Bus 003 Device 075`, `bcdDevice=6.06`, `4e00000.usb (ACM_BOUND)`)** |
| Evidencia directa `UNAME` | No alcanzada | **`Linux 6.6.163-00026-gd9399bbfbb82 aarch64`** |

### Observaciones técnicas adicionales de hardware real
1. **Propiedad `/model` aplicada por ABL:** El DTB base de E5 declaraba `model = "Samsung Galaxy A23 4G (SM-A235M, rev09, E5-minimal)"`, mientras `dtbo-control-e3-g.img` Entry[1] declaraba `model = "Samsung Galaxy A23 4G (SM-A235M, rev09)"`. Que `/proc/device-tree/model` reporte exactamente esta última cadena constituye prueba adicional en vivo de que ABL seleccionó y aplicó `dtbo-control-e3-g.img` Entry[1] (`rev09`).
2. **Capacidades del entorno Linux 6.6 activo:** El binario estático `/init` de `initramfs-khaje-diag-v2` es una baliza diagnóstica de solo emisión (formatea el reporte al iniciar en `t=0.77 s` y retransmite las tramas de 493 bytes por `/dev/ttyGS0` cada `5.0 s`; no incluye shell interactivo). Para realizar inspección interactiva de solo lectura (`dmesg`, `/sys/kernel/debug`, `/proc/interrupts`, `/sys/bus/platform/devices`) sobre USB ACM será necesario un initramfs diagnóstico con consola interactiva en una fase posterior debidamente autorizada.

---

## 5. Separación explícita: Hechos demostrados vs Causalidad pendiente vs Riesgos abiertos

- **Hechos demostrados físicamente en SM-A235M:**
  - El conjunto de cambios de E5 Minimal elimina por completo el bootloop observado en los 5 arranques de E4 y lleva a **Linux `6.6.163-00026-gd9399bbfbb82` (`aarch64`)** a userspace en `<1 s` de uptime de kernel (`11 s` desde fin de flasheo).
  - Operan de forma estable durante `>5 min 42 s` continuos: los 8 núcleos CPU (`CPU_COUNT=8`), `3 536 752 kB` de RAM libre de regiones reservadas TZ, `devtmpfs`/`proc`/`sysfs`/`configfs`/`pstore` (`/dev/pmsg0`), `tlmm`, `gcc-sm6225`, `rpm`/`glink-rpm`/`rpmcc`/`rpmpd`/`rpm-pm6125-regulators`, `qcom_scm`, `apps_smmu`, `usb_hsphy` (`ref` + `cfg_ahb`), `dwc3-qcom` (`4e00000.usb`), `libcomposite` y `usb_f_acm`.
- **Límite causal estricto (NO sobreconcluir):**
  - E5 modificó simultáneamente múltiples variables (`gpio-reserved-ranges = <14 4>`, clock `"cfg_ahb"` de `usb_hsphy`, mínimos de `vreg_l12a`/`vreg_l15a`, deshabilitación de 36 nodos incluidos `qnoc`/`cryptobam`/`rpm-stats`, y `clk_ignore_unused pd_ignore_unused`). Por tanto, **aunque la evidencia de código y hardware señala fuertemente a TLMM GPIO 14–17 como principal sospechoso de H1, este arranque exitoso NO demuestra por sí solo que GPIO 14 fuera el único responsable de `NOC_ERROR`/`XPU_VIOLATION` en E4**. El aislamiento causal individual quedará para pruebas incrementales controladas posteriores (activación escalonada por etapas) cuando se autoricen.
- **Riesgo residual que permanece registrado:**
  - La alineación física de `Image` en `0x40080000` con `text_offset=0` respecto al contrato estricto ARM64 (`2 MiB + text_offset`) sigue documentada como riesgo residual (`CONFIG_RELOCATABLE=y` no se toma como prueba formal).
- **Evidencia íntegra y sin modificaciones fuera de alcance:**
  - Respaldos originales `4.19.157`, referencia E4 (`mission-7.25`) y particiones distintas de `BOOT`/`DTBO` permanecen completamente intactos. No se desactivó ninguna protección de TrustZone.
