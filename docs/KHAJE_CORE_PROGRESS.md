# Registro de Progreso — Proyecto Khaje Core (SM6225 / Linux 6.6)

Última actualización: 2026-12-04  
Estado global: **Experimental offline completado y compilado (pendiente de pruebas físicas autorizadas)**

## 1. Avance por fase

| Fase | Estado | Resultado clave |
|---|---|---|
| Fase 0 — Auditoría local (`kernel-4.19.157`, `linux-6.6`, evidencia A23) | **Completada** | Verificadas versiones exactas (`4.19.157` solo lectura; `6.6.163` commit `e2bb30811`), creada rama/worktree aislado `khaje-core/sm6225-6.6`, inspeccionado `a23-running.dts` y coordinación OpenBluetooth/OpenModem |
| Fase 1 — Investigación de código abierto (`aupad-linux`, upstream) | **Completada** | Auditado `sleeply4cat/aupad-linux` (`13a818781fc1`), identificados backports de API 7.3 -> 6.6 y backport upstream de `drivers/interconnect/qcom/sm6115.c` (`2adc731188b6`) |
| Fase 2 — Mapeo completo de SM6225 en SM-A235M | **Completada** | Documentados CPU/PSCI/GIC, memoria (25 regiones `reserved-memory` exactas del A23), relojes/PLLs, PM6125 único (sin PM7250B/PM8008), TLMM/QUPv3, interconnect, SMMU, MPM y comunicación con firmware |
| Fase 3 — Mapa de recursos físicos | **Completada** | Cada MMIO, IRQ, clock, reset, regulador y SID respaldado con evidencia verificable (`[CONFIRMADO]` / `[INFERIDO]` / `[PENDIENTE]`) |
| Fase 4 & 5 — Implementación Khaje Core en Linux 6.6 | **Completada** | 12 commits atómicos, reversibles e independientes en `khaje-core/sm6225-6.6`, exportados como `patches/0001..0012` |
| Fase 6 — Compilación experimental y validación offline | **Completada** | 23 drivers + DTB compilados localmente; `Image` ARM64 (41 MiB) + todos los `.ko` + `sm6225-samsung-a235m.dtb` + auditoría DTB + `CHECK_DTBS=y` completados en GitHub Actions ([run `47280286294`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47280286294)); bug de binding `qcom,mpm` en 6.6 detectado por `dt-schema` y corregido en commit `f2b0b8d31` |
| Documentación obligatoria (13/13 documentos) | **Completada** | Todos generados en `/home/denissierra/KhajeCore-A23/docs/` y publicados en `denissierra-dev/reimagined-engine` |
| Validación física en SM-A235M | **Pendiente** | Bloqueada intencionalmente hasta contar con autorización explícita y preparación del paquete completo de arranque |

## 2. Serie de commits en `khaje-core/sm6225-6.6` (base `e2bb30811`)

1. `a6fa9d1eb` — `clk: qcom: alpha-pll: fix Zonda negative alpha and Trion/Lucid FSM legacy mode`
2. `0604b1a18` — `dt-bindings: clock: qcom: add SM6225 clock and reset IDs`
3. `24be0af55` — `clk: qcom: add SM6225 GCC, DISPCC and GPUCC clock controllers`
4. `dd28f29d5` — `clk: qcom: smd-rpm: add SM6225 rpmcc descriptor skipping clock handoff`
5. `998261a2f` — `interconnect: qcom: backport SM6115/SM6225 interconnect provider driver`
6. `64534d5e0` — `phy: qcom-qmp-ufs: add SM6225 2-lane QMP v4 UFS PHY support`
7. `0f88c8dd1` — `net: qrtr: ns: retry announcing services to a new node`
8. `87f56ad70` — `arm64: dts: qcom: add SM6225 (Khaje) SoC and Samsung Galaxy A23 4G base DTS`
9. `9103a0641` — `arm64: configs: add experimental khaje-core-a235m.config fragment`
10. `77a4281db` — `interconnect: qcom: sm6115: use Linux 6.6 .remove callback`
11. `f29341f1c` — `arm64: configs: khaje-core-a235m: fix QMP UFS and SNPS femto PHY symbols`
12. `f2b0b8d31` — `arm64: dts: qcom: sm6225: adapt MPM node and domain-cci-pc to Linux 6.6 bindings`

## 3. Verificación de restricciones obligatorias
- `/home/denissierra/kernel-4.19.157`: **intacto** (solo lectura).
- `/home/denissierra/linux-6.6` (`linux-6.6.y`): **limpio e intacto** (`e2bb30811`).
- `/home/denissierra/OpenBluetooth-A23` y `/home/denissierra/OpenModem`: **intactos**, sin duplicación de nodos ni interferencia.
- Teléfono, bootloader, firmware, EFS, persist, seguridad y protecciones térmicas: **sin modificaciones**.

## Actualización Misiones 7.29 y 7.30 (2026-12-06) — Generación E8
- **Misión 7.29 (Integración + Compilación E8):** Integrados los 7 subsistemas (Khaje Core/E7-TI, OpenUSB, OpenDisplay D3–D5.1, OpenUFS U0–U4, OpenPower P3, OpenModem, OpenBluetooth) + Interconnect nativo SM6225 Stage I2 (`sm6225.c`) en `khaje-core/sm6225-6.6-e8` (`8de0bead6`, árbol `1c2a8fcf...`). GitHub Actions run `47694863284` (`build` `38m46s` PASS, `1 141` módulos, `8/8` `dt_binding_check` PASS).
- **Misión 7.30 (Validación física `E8-BASE`):** **PASS físico completo** (`+22 s` a Dual-ACM `Bus 003 Device 071`, `120 s` continuos, `UPTIME_LIVE = 194.67 s`, `8/8` CPUs, `16/16` TSENS `33.6–35.1 °C`, `6/6` Interconnect, `glink-rpm = 215`, `0+0` SMMU faults, `0` deferred, `0` desconexiones/EPROTO, `0` regresiones vs `E7-TI`). Restauración Stock `4.19.157-perf` verificada (`sys.boot_completed=1`, hashes `BOOT`/`DTBO` 100 % exactos). Veredicto para Misión 7.31 (`E8-U`): **`GO` (condicionado a autorización expresa y solo lectura)**.

## Actualización Misión 7.31 (2026-12-06) — Validación física `E8-U` (OpenUFS + Stage I2)
- **U1 (Arranque general):** `PASS` (`+8 s` a Dual-ACM `Bus 003 Device 076`, `8/8` CPUs, `16/16` TSENS, `0` desconexiones, `0+0` SMMU faults).
- **U2 (Interconnect SM6225 Stage I2):** `FAIL` — causa raíz de 1 línea demostrada: `.driver.name = "qnoc-sm6115"` duplicado en `drivers/interconnect/qcom/sm6225.c:1487` (`glink-rpm = 45` vs `215`).
- **U3 (PHY + Host UFS):** PHY `4807000.phy` (`qcom,sm6225-qmp-ufs-phy`) = **`PASS` físico (`probe returned 0 after 2552 usecs`)**; Host `4804000.ufs` = **`FAIL`** por bug upstream Linux `6.6.163` en `drivers/ufs/host/ufs-qcom.c:1069` (`host->generic_phy` desreferenciado antes de `if (!host) return 0;`).
- **U4 / U5:** `NOT VERIFIED`; cero escrituras a UFS; Stock `4.19.157-perf` restaurado (`+40 s`, `sys.boot_completed=1`, hashes `BOOT`/`DTBO` 100 %).


---

## Misión 7.31.1 — Corrección Interconnect SM6225 + Host UFS y preparación `E8-BASE2` / `E8-U2` (2026-12-06)

- **Commits independientes (`khaje-core/sm6225-6.6-e8`, árbol `cb7268c3b8621a18b1aabfc5754fb4c62b2a4b95`):**
  - `990290ab0`: `interconnect: qcom: sm6225: use unique platform_driver name qnoc-sm6225` (`drivers/interconnect/qcom/sm6225.c:1487`, corrige colisión `-EEXIST` con `qnoc-sm6115`).
  - `be28eaf12`: `scsi: ufs: qcom: check host before dereferencing generic_phy in ufs_qcom_setup_clocks` (`drivers/ufs/host/ufs-qcom.c:1069`, corrige NULL pointer dereference upstream en Linux `6.6.163`).
- **Compilación GitHub Actions (`47703172899`, `ci/a235m-e8-mission-7.29`, commit `06678742`):**
  - `build`: **PASS en `6m28s`** (`ccache` activo: `7 814 / 8 968 = 87.13 %`, `0.9 / 4.0 GB`), `6.6.163-00038-ga3d3f55a2373`, `1 141` módulos, `19 398` símbolos (`0` cambios ABI), `5/5` DTBs idénticos byte-a-byte a E8, `qnoc-sm6115` + `qnoc-sm6225` verificados coexistiendo en `Image`.
  - `devicetree`: **PASS en `3m34s`** (`8/8` `dt_binding_check` `rc=0`, `4/4` `dtbs_check` `rc=0`, `0` diagnósticos nuevos).
- **Candidatos offline (`4/4` `libufdt` PASS, `+3 870 B` slack, `0` diff DTS, initramfs E6 de solo lectura, DTBO `E3-G`):**
  - `E8-BASE2` (`boot-e8-base2-linux-6.6.img`): `8243ff9fe30bd0ab7a21dedffbe1787134c949682a3ba599fbc659babe034de5`
  - `E8-U2` (`boot-e8-u2-linux-6.6.img`): `f26a4684cdd3ec086086211d4dc532eaa030b3965aa4d29baedf7faece76c3d2`
- **Veredictos:** `BUILD-GO: GO` | `PHYSICAL-TEST-GO: GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)`. No se realizó flasheo físico; baselines `E7-TI`, `E8-BASE`, `E8-U` y Stock `4.19.157` intactos.


---

## Misión 7.32 — Validación física escalonada de `E8-BASE2` y `E8-U2` (2026-12-06)

- **`E8-BASE2` (control):** **PASS (`0` regresiones)** — `uptime 199.01 s`, `8/8 CPUs`, `3 536 152 kB RAM`, TSENS `36.6–38.2 °C`, `0` `-EEXIST`, **`6/6` proveedores `qnoc-sm6225` en `rc=0`**, `deferred: 0`, `0` Oops/panic/SMMU. Restaurado y verificado vía KernelSU (`boot` `fdf58351...`, `dtbo` `9d490f7e...`, `MPON`, `pstore=0`).
- **`E8-U2` (Interconnect + OpenUFS):**
  - **U1:** **PASS** (`Linux 6.6.163-00038-ga3d3f55a2373`, `120 s` Dual-ACM, `uptime 160.71 s`, `0` Oops/panic/SMMU).
  - **U2:** **PARCIAL** — `6/6` proveedores `qnoc-sm6225` en `rc=0` (`0` `-EEXIST`), pero voting RPM-SMD devolvió `-ENXIO (-6)` en `mas 167` (`xm_ufs_mem`) y `slv 262` (`qhs_ufs_mem_cfg`) porque ambos nodos son `qcom,ap-owned;` en `running.dts` (deben llevar `mas_rpm_id = -1` / `slv_rpm_id = -1` como `xm_usb3_0`/`qhs_usb3` en `sm6115.c`).
  - **U3:** **PARCIAL** — `4807000.phy` **PASS** (`rc=0`, `2 745 µs`) y **Oops de `ufs_qcom_setup_clocks()` eliminado (`0` Oops)**; `4804000.ufs` abortó limpiamente en `failed to set bandwidth request: -6 (-ENXIO)`.
  - **U4 / U5:** **NOT VERIFIED** (bloqueados por `-ENXIO` en U2/U3; `0` escrituras, `0` fallos SMMU). Referencia UFS `4.19.157` (`KM5P9001DM-B424`, 6 LUNs `sda–sdf`, `4096 B`) capturada vía KernelSU.
  - Restauración Stock `4.19.157` verificada bit-a-bit vía KernelSU (`MPON`, `pstore=0`).


---

## Misión 7.32.1 — Corrección AP/RPM Interconnect UFS y preparación `E8-BASE3` / `E8-U3` (2026-12-06)

- **Commit independiente (`khaje-core/sm6225-6.6-e8`):** `1203d7cf6` (`interconnect: qcom: sm6225: mark AP-owned UFS nodes with -1 RPM IDs`, árbol `038d44a490bc6530021364fe7c7599b1f82840fa`, `+2/-2` líneas en `xm_ufs_mem` y `qhs_ufs_mem_cfg`).
- **Auditoría preventiva:** `93` nodos de `sm6225.c` cruzados contra `running.dts`; las 6 discrepancias heredadas de `sm6115.c` sin fallo físico quedan documentadas en `SM6225_RPM_RESOURCE_MATRIX.md` sin modificación.
- **Compilación GitHub Actions (`47707565329`, `fccc4b48`):** `build` **PASS `9m16s`** (`ccache 7 815/8 968 = 87.14 %`), `devicetree` **PASS `3m32s`** (`8/8` `dt_binding_check`, `4/4` `dtbs_check`), `6.6.163-00039-g64cc3374f0ba`, `1 141` módulos, `19 398` símbolos (`0` cambio ABI), `5/5` DTBs idénticos.
- **Candidatos offline:** `E8-BASE3` (`036c759e...`) y `E8-U3` (`e406dfe2...`), `BUILD-GO: GO` | `PHYSICAL-TEST-GO: GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)`. Sin flasheo físico.


---

## Misión 7.33 — Validación física `E8-BASE3` y `E8-U3` (2026-12-06)

- **`E8-BASE3`:** **PASS (`0` regresiones)** — `120 s` Dual-ACM (`uptime 172.57 s`), `6/6` `qnoc-sm6225` `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `deferred=0`, restaurado y verificado vía KernelSU (`MPON`, `pstore=0`).
- **`E8-U3`:** **U1 PASS**, **U2 PASS 100 %** (`6/6` proveedores `qnoc-sm6225` en `rc=0`, `0` `-EEXIST`, `0` `-ENXIO`, `sync_state()` completado, voting UFS exitoso), **U3 PARCIAL** (`4807000.phy` PASS `2 587 µs`, `0` Oops, **`scsi host0: ufshcd`**, **`probe of 4804000.ufs returned 0 after 33136 usecs`**, enlace UniPro levantado sin errores UIC; falla en primer UPIU `ufshcd_verify_dev_init: NOP OUT failed -11`), **U4/U5 NOT VERIFIED** (`0` fallos SMMU, `0` escrituras). Restauración Stock `4.19.157` verificada bit-a-bit vía KernelSU (`MPON`, `pstore=0`).


---

## Misión 7.33.1 — Diagnóstico `NOP OUT -11` y preparación `E8-BASE4` / `E8-U4` (2026-12-06)

- **Causa raíz demostrada:** `CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y` + `/delete-property/ iommus;` en `sm6225-samsung-a235m-e8-u.dts:63` bloqueaba el primer acceso DMA UTRL (`NOP OUT`) en `c600000.iommu` tras haber pasado `DME_LINKSTARTUP` (MMIO). Reset (`0x578000`), reguladores (`L4/L11/L18/L24`, `vddp-ref-clk=L18`), IRQ `356` y `dma-coherent` auditados y descartados con evidencia física y KernelSU.
- **Commit independiente (`khaje-core/sm6225-6.6-e8`):** `b7b02c68a` (`arm64: dts: qcom: sm6225-samsung-a235m-e8-u: restore apps_smmu SID 0x100 for UFS`, árbol `14bbd9db423cfb2efa14213879308ab0c6e33e9b`, 1 línea, SMMU activo).
- **Compilación GitHub Actions (`47711774512`, `e2068d1c`):** `build` **PASS `6m35s`** (`ccache 7 818 / 8 968 = 87.18 %`), `devicetree` **PASS `3m32s`** (`8/8` `dt_binding_check`, `4/4` `dtbs_check`), `6.6.163-00040-g63ab7e50eab6`.
- **Candidatos offline:** `E8-BASE4` (`570298aa...`) y `E8-U4` (`c9a80288...`, con `iommus = <&apps_smmu 0x100 0>`), `BUILD-GO: GO` | `PHYSICAL-TEST-GO: GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)`. Sin flasheo físico.


---

## Misión 7.34 — HITO OPENUFS COMPLETO (`E8-BASE4` + `E8-U4` U1–U5 PASS, 2026-12-06)

- **`E8-BASE4`:** **PASS (`0` regresiones)** — `120 s` Dual-ACM (`uptime 130.20 s`), `6/6` `qnoc-sm6225` `rc=0`, `0` Oops/panic/SMMU, restaurado y verificado vía KernelSU (`MPON`, `pstore=0`).
- **`E8-U4`:** **U1 PASS | U2 PASS | U3 PASS | U4 PASS | U5 PASS** en silicio real `SM-A235M` (`6.6.163-00040-g63ab7e50eab6`, `120 s` / `uptime 144.30 s`, `0` Oops, `0` fallos SMMU, `0` escrituras):
  - **`4804000.ufs: Adding to iommu group 1`** (SID `0x100`), `NOP OUT`/`NOP IN` exitoso (`0` `-EAGAIN`), dispositivo **`SAMSUNG KM5P9001DM-B424 rev 0002`**.
  - **`6/6` LUNs (`sda–sdf`) + `3` WLUNs** con capacidades y tamaño lógico `4096 B` **100 % idénticos a Samsung `4.19.157`**.
  - **`78` particiones GPT reconocidas automáticamente** (`sda1..34`, `sdb1..2`, `sdc1..2`, `sdd1..2`, `sde1..36`, `sdf1..2`), `READ_ONLY_ALLOWLIST` intacto.
  - Nota: 1 evento UIC no fatal a `t=3.80 s` recuperado limpiamente en `184 ms` a `HBA state operational` (`0` errores posteriores en `140 s`).
  - Restauración Stock `4.19.157` verificada bit-a-bit vía KernelSU (`MPON`, `pstore=0`).


---

## Misión 7.35 — Referencia `4.19.157`, Auditoría UIC y Preparación `E8-U4-RO` (2026-12-06)

- **Referencia `4.19.157` (KernelSU):** capturada consistencia `3x` SHA-256 de metadatos GPT estáticos (`LBA 0..5 = 24 576 B`) en las 6 LUNs (`sda–sdf`, `SAMSUNG KM5P9001DM-B424 rev 0002`, `CONSISTENT=OK`, cero datos personales).
- **Evento UIC (`t=3.80 s` en `E8-U4`):** decodificado como evento PA/DL transitorio no fatal (`saved_err=0x4`, `saved_uic_err=0x42`, `pa_err=0x80000010`, `dl_err=0x80008008/0x80000001`) en la primera transición `Clk gate`/`Hibern8`, recuperado en `184 ms` sin recurrencia en `140 s`.
- **Initramfs `E6-UFS-RO`:** módulo freestanding AArch64 `ufs_ro.c` (`O_RDONLY | O_NOFOLLOW`, `BLKROSET`/`BLKROGET`/`BLKSSZGET`/`BLKGETSIZE64`, SHA-256 FIPS 180-4 propio, tabla inmutable, `49/49` host tests PASS) → `initramfs-e6-ufs-ro.cpio.gz` (`05b01782...`).
- **Candidato `E8-U4-RO`:** `boot-e8-u4-ro-linux-6.6.img` (`67acb25f...`) con `kernel` y `dtb` idénticos byte-a-byte a `E8-U4`, validado en `libufdt` (`fdtoverlay` + A12 + A15). Veredicto: **`GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)`**. Sin flasheo físico.


---

## Misión 7.35.1 — Validación física prolongada `E8-U4-RO` (`12 min`, `216/216` SHA-256 `MATCH`, 2026-12-06)

- **R1 (Arranque):** **PASS** (`6.6.163-00040-g63ab7e50eab6`, `720.54 s` Dual-ACM, `6/6` `qnoc-sm6225`, `iommu group 1` SID `0x100`, `6/6` LUNs + `78` GPT, `0` Oops/panic/SMMU).
- **R2 (Integridad `O_RDONLY`, `ro=1`):** **PASS (`100 %`)** — **`216/216` lecturas SHA-256 (`12` ciclos × `6` LUNs × `3` pasadas) idénticas bit-a-bit** a Samsung `4.19.157` (`0` `MISMATCH`, `0` errores).
- **R3 (Estabilidad `12 min`):** **PARCIAL** — TSENS `32.8–42.0 °C` (`851` muestras), `0` fallos SMMU/DMA, `0` corrupción; confirmado que el evento UIC no fatal `0x42` (`pa_err`/`dl_err` → `host_reset`) es recurrente en cada salida de Hibern8/clock-gating (`~726 ms` pasada 1 vs `166–281 µs` pasadas 2–3), recuperándose al 100 % sin pérdida de datos.
- **R4 (Recuperación):** **PASS** — Stock `4.19.157-perf`, `boot`/`dtbo` exactos vía KernelSU, `MPON`, `pstore=0`, y **6/6 regiones GPT post-restauración idénticas bit-a-bit** a la referencia previa.


---

## Misión 7.35.2 — Causa Raíz Hibern8/UIC y Estabilización `E8-U5-RO` (2026-12-06)

- **Causa raíz demostrada (H2/H7):** En Misión 7.35.1 (`720.54 s`), los `13` ciclos `saved_err=0x4 saved_uic_err=0x42`, `hibern8 exit failed -110`, `pa_err=84`, `dl_err=70`, `host_reset=26` y `hibern8_exit_cnt=1` (0 salidas limpias de Hibern8 tras probe) provenían de la llamada incondicional a `phy_power_off(phy)` en `ufs_qcom_setup_clocks()` (`drivers/ufs/host/ufs-qcom.c`) durante clock-gating en `UIC_LINK_HIBERN8_STATE`, lo que invocaba `qmp_ufs_disable()` (`SW_RESET` + corte de `vdda-phy`/`vdda-pll`) y al volver `qmp_ufs_init()` (`reset_control_assert(qmp->ufs_reset)`). También se confirmó que `limit-hs-gear` no existe en Linux `6.6.163`.
- **Corrección mínima de una sola variable (Parche `0041`):** Commit `42ea7f40d` en `drivers/ufs/host/ufs-qcom.c` restringe `phy_power_off()` / `phy_power_on()` a `UIC_LINK_OFF_STATE` y lo balancea en `ufs_qcom_suspend()`, preservando `CLK_GATING`, `HIBERN8_WITH_CLK_GATING`, `RPM_AUTOSUSPEND`, SMMU (`SID 0x100`), Interconnect, DTB y DTBO.
- **Compilación y candidato `E8-U5-RO`:** CI run `47720357934` (`6.6.163-00041-g660740a487d2`, `1 141` módulos, `5/5` DTBs idénticos a `E8-U4`, `8/8` bindings, `4/4` `dtbs_check`), `boot-e8-u5-ro-linux-6.6.img` (`28c450c2...`) validado con `unpack_bootimg` + `fdtoverlay` + `libufdt` A12/A15. Veredictos: `ROOT-CAUSE-GO: GO`, `FIX-GO: GO`, `BUILD-GO: GO`, `PHYSICAL-TEST-GO: GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)`, `OPENUFS-STABLE-GO: NOT VERIFIED`. Sin flasheo físico.


---

## Misión 7.35.3 — Validación Física de Estabilización `E8-U5-RO` (**HITO HISTÓRICO: `OPENUFS-STABLE-GO = GO`**, 2026-12-06)

- **S1 (Arranque y enumeración):** **PASS** (`6.6.163-00041-g660740a487d2`, Dual-ACM `+11.72 s`, 8/8 CPUs, 6/6 `qnoc-sm6225`, SMMU `SID 0x100`, 6/6 LUNs `KM5P9001DM-B424` + `78` GPT, `sysfs_ro=1`).
- **S2 (`0–120 s`):** **PASS** (`4/4` ciclos, `72/72` SHA-256 `MATCH`, `runtime_status=suspended`, `0` UIC, `0` `host_reset`, latencia Pass 1 `51.6–74.9 ms`).
- **S3 (`+600 s`, total `734.91 s`):** **PASS** — **`14/14` ciclos (`252/252` lecturas SHA-256 `MATCH`)**, **`runtime_suspended_time = 695 439 ms` (`695.44 s` en `HIBERN8`)**, **`0` errores UIC/PA/DL**, **`0` `host_reset`**, **`0` fallos SMMU/DMA**, latencia LUN 0 Pass 1 **`51.6–85.9 ms`** (vs `113.8–726.9 ms` en `E8-U4-RO`, **-88.2 % pico**), TSENS **`30.8–35.9 °C`** (final `31.2–32.0 °C`, **-6.1 °C** vs `E8-U4-RO`).
- **S4 (Recuperación Stock):** **PASS** (`4.19.157-perf` en `18 s`, `sys.boot_completed=1`, `BOOT`/`DTBO` exactos, `MPON`, `pstore=0`, **`6/6` regiones GPT idénticas bit-a-bit**).
- **Congelación:** **`E8-U5-RO` (`28c450c2...`) congelado como primera referencia estable oficial de OpenUFS en modo solo lectura**; redactado `OPENDISPLAY_HANDOFF_REPORT.md` (sin iniciar OpenDisplay automáticamente).


---

## Misión 7.36 — Integración OpenDisplay-A23 90 Hz sobre `E8-U5-RO` (2026-12-06)

- **Auditoría D1–D6 y 4 commits independientes (`0042`–`0045`):**
  - `0042` (`53f60e7dd`): `mdss_gdsc` en offset `0x1004` (`running.dts` `reg = <0x5f01004 0x04>`, distinto de SM6115 `0x3000`) en `dispcc-sm6225.c` + `power-domains = <&dispcc SM6225_MDSS_GDSC>`.
  - `0043` (`71249f8b2`): `DPU_SSPP_SCALER_QSEED3LITE` en `dpu_6_10_sm6225.h` (todos los offsets 1:1 con `running.dts`).
  - `0044` (`b51e7d249`): corregidos nombres de reguladores (`vddi`/`vsp`/`vsn`) y recorte de espacios antes de `W 0x11` en `panel-novatek-nt36672c-pm6585jb3.c` (panel físico `CSO_4bf240`, exclusivamente 90 Hz).
  - `0045`: demostrado en vivo que `i2c-35` (`35-0066`) == `&i2c2` (`4a88000.i2c`, `gpio6`/`gpio7`, `qup2`); cableados `vdda-supply = <&vreg_l18a>`, `vdds-supply = <&vreg_l4a>`, `enable-active-high` + `regulator-boot-on` en `lcd_vddi/vsp/vsn`, `interconnects` MDSS, `DRM_MSM`/`DISPCC`/`NT36672C`/`S2DPS01A01` built-in (`=y`), `SIMPLEDRM`/`FB_SIMPLE` deshabilitados, GPU `&gpu` deshabilitada, y candidatos DTS `E8-D` y `E8-DU`.
- **CI y empaquetado:** Run `47727170811` `success` (`6.6.163-00045-g4e1d0d8663f9`, `1 130` módulos, `8/8` bindings, `6/6` `dtbs_check` `rc=0`), `boot-e8-d-linux-6.6.img` (`6a438032...`) y `boot-e8-du-ro-linux-6.6.img` (`0a6e7461...`) validados offline (`unpack_bootimg` + `fdtoverlay` + `libufdt` A12/A15). Sin flasheo físico.


---

## Misión 7.37 — Validación Física OpenDisplay-A23 (**HITO HISTÓRICO: `OPENDISPLAY-A23-FIRST-LIGHT-GO = GO (10/10 PASS)`**, 2026-12-06)

- **Parches `0046`–`0050` (`6.6.163-00050-gaf82a779478f`, CI run `47743130230`):**
  - `0046` (`87ce3dbb2`): topología 1-LM/1-DSC/1-INTF en DPU `6.10.0` (resolvió `SETCRTC -119`).
  - `0047` (`18540cb39`): compresión horizontal DSI DSC video mode (`timing->width`/`xres` `1080 → 360`, `hsync_period = 840`) — llevó el refresco de `48.481 Hz` a **`90.000 Hz`** exactos y `DSI_ERR_STATE_FIFO` a **`0`**.
  - `0048` (`198e87189`): backlight `nt36672c-backlight` (`DCS 0x51` LPM) coordinado con `S2DPS01A01` (`0x66` en `&i2c2`).
  - `0049` (`0ce0aad88`): parser de `Delay <N>ms` con sufijo `"ms"` y reporte por línea/comando (`396` líneas, `395` cmds, `105 ms`, `pps=1`, `dcs11=1`, `dcs29=1`).
  - `0050` (`c6269aa19`): `ctx->panel.prepare_prev_first = true;` para encender el host DSI (PHY + LP11) antes del comando `#0` de `nt36672c_prepare()`.
- **Resultados físicos `10/10 PASS` en `E8-D-DRM-DIAG7` (`51c5f1e3...`):**
  - **First Light (`1.66 s`):** `fb0: msmdrmfb` + `fbcon` mostrando los **8 Tux** (confirmado y fotografiado).
  - **`drm_pattern`:** `1080 × 2408 @ 90.000 Hz` (`intervals=180`, `dt_us=1999982`, `0` errores FIFO/DSI/SMMU), barras RGB + ajedrezado + retícula verde confirmados visualmente.
  - **`drm_penguin`:** `335` fotogramas, `dt_us=23733452`, `14.115 fps` (pure KMS/CPU double-buffered a 90 Hz físicos), confirmado y fotografiado.
  - **Brillo físico (`bl_set`):** barrido `32 → 64 → 127 → 192 → 255 → 127` (`0` errores) **confirmado visualmente por Denis** (cambios físicos de intensidad visibles).
  - **Estabilidad térmica `120 s`:** TSENS **`35.5 °C – 37.8 °C`** (estable en `37.0–37.4 °C`), `0` errores.
  - **Recuperación Stock `4.19.157-perf`:** `BOOT` (`fdf58351...`), `DTBO` (`9d490f7e...`) y **`6/6` regiones GPT `sda–sdf` idénticas bit-a-bit** verificadas vía KernelSU.
- **Congelación:** **`E8-D-DRM-DIAG7` (`51c5f1e3...`) congelado como referencia oficial funcional de OpenDisplay-A23.**


---

## Misión 7.38 — Integración Física OpenDisplay + OpenUFS (**HITO HISTÓRICO: `OPENDISPLAY-OPENUFS-COEX-GO = GO (C1–C11 100 % PASS)`**, 2026-12-06)

- **Candidato derivado limpio `E8-DU-STABLE` (`d3f1e6a3...`):** `Image.gz` `6.6.163-00050-gaf82a779478f` (50 parches: `0041` Hibern8 + `0042`–`0050` Display) + DTB `sm6225-samsung-a235m-e8-du-stable-symbols.dtb` (`c4d4a651...`, diff mínimo de 5 líneas sobre `DIAG7`, `fdtoverlay` + `libufdt` A12/A15 `PASS`) + `initramfs-e6-drm-diag3.cpio.gz` (`6/6` comandos) + `dtbo-control-e3-g.img` (`2758b258...`).
- **Validación física completa `C1`–`C11` (`uptime = 907.44 s`, `723.50 s` de estabilidad continua):**
  - **Reguladores compartidos confirmados en vivo:** `l4` (`use=2`, `880 mV`), `l18` (`use=2`, `1104 mV`), `l11` (`use=1`), `l24` (`use=0/1` en `auto_hibern8`), `lcd_vddi/vsp/vsn` (`use=1`).
  - **OpenDisplay 90 Hz:** `drm_pattern` **`90.001 Hz`** (`C4`), **`89.960 Hz`** (`C9`), **`89.999 Hz`** (`C10 mid`), **`0` `DSI_ERR_STATE_FIFO`**; `drm_penguin` (`335` frames) **`14.992 fps`** (`C6`) y **`15.000 fps`** (`C10 mid`); barrido `bl_set 32→64→127→192→255→127` (`0` errores).
  - **OpenUFS RO + Hibern8 simultáneo:** **`19` ciclos = `342/342` verificaciones SHA-256 `MATCH`** (objetivo `>= 252`), `0` `MISMATCH`, **`runtime_suspended_time = 869 205 ms` (`94.4 %` en Hibern8)**, latencia LUN 0 Pass 1 `29.064–46.147 ms`, **`0` UIC / `0` `host_reset` / `0` fallos SMMU**.
  - **Térmica TSENS (`15 min`):** pico máximo **`35.1 °C`**, final **`32.4–33.6 °C`**.
  - **Recuperación Stock `4.19.157-perf` (`C11`):** `BOOT`/`DTBO` **MATCH**, **`6/6` regiones GPT `sda–sdf` idénticas bit-a-bit**, `pstore = 0`.
- **Congelación:** **`E8-DU-STABLE` (`d3f1e6a3...`) congelado como referencia oficial de coexistencia OpenDisplay-A23 + OpenUFS-A23 RO.**


---

## Misión 7.39 — Integración Offline OpenTouch-A23 y Preparación `E8-DUT-FT1` (2026-12-10 — **PREPARADO OFFLINE / PENDIENTE DE VALIDACIÓN FÍSICA**)

- **Auditoría T5 y reconciliación en worktree aislado `khaje-core/sm6225-6.6-e8-touch` (`ce4e22f82`, parches `0051`–`0055` sobre `E8-DU-STABLE` congelado):**
  - `0051` (`e4f1fac44`): notificador privado `nt36672c-panel-touch.h` en `panel-novatek-nt36672c-pm6585jb3.c` con replay dirigido a un único `nb` (`s2dps01a01.c` intacto).
  - `0052` (`5ee078ded`): binding YAML `novatek,nt36672c-spi.yaml` con `$ref: /schemas/spi/spi-peripheral-props.yaml#`.
  - `0053` (`7a1aaa4bf`): driver `novatek-nt36672c-spi.c` + core/tests host (`nt36672c-core-test` `PASS` contra binario real `nt36672_a23_csot.bin` con `-Werror`), corrigiendo 7 defectos críticos de T5 (especialmente mapa `NT36675` `0x22D00` / `hw_crc=2` / longitudes 3 bytes para `ILM.size = 0x12D17` de 17 bits, secuencia CRC hardware `0x3F133`/`0x3F120`/`0x3F124`, chunk SPI `3968 B` en página `order-0`, e `IRQF_NO_AUTOEN`).
  - `0054` (`7557b9c39`): DTS base con `i2c0`/`spi0`/`touchscreen@0`/`adreno_smmu` deshabilitados y DTS dedicado `sm6225-samsung-a235m-e8-dut-ft1.dts` con nodos exactos de `E8-DU-STABLE` + `spi0`/`nt36672c_ts` (`qup_spi0_a23_active` `6 mA` / `bias-disable`) y `i2c0`/`gpu`/`adreno_smmu` deshabilitados.
  - `0055` (`ce4e22f82`): Kconfig `CONFIG_TOUCHSCREEN_NOVATEK_NT36672C_SPI=y` y `CONFIG_INPUT_EVDEV=y`.
- **Compilación CI `48714636088` (`100 % PASS`):** `6.6.163-00055-g68b2673f4f0e`, **`0` warnings `W=1`**, **`9/9` `dt_binding_check` `rc=0`**, **`7/7` `dtbs_check` `rc=0`**, `KCONFIG AUDIT PASSED`, `NT36672C core tests: PASS`.
- **Initramfs First Touch (`E6-DRM-TOUCH-DIAG4`, sin firmware privado):** `initramfs-e6-drm-touch-diag4-nofw.cpio.gz` (`ebe9c70c...`), **`62/62` tests host `PASS`**, **`9/9` comandos allowlisted** (`touch_info`, `touch_events`, `touch_test` sobre DRM/KMS+CPU con fondo Khaje Core, Tux saludando, 10 contactos simultáneos, trazos y contadores IRQ/EV/SYN, más todos los comandos Display y UFS RO).
- **Validación offline `boot-e8-dut-ft1-nofw-linux-6.6.img` (`bf5c4fc1...`):** `unpack_bootimg` 3/3 `MATCH`, `fdtoverlay` + `libufdt` A12/A15 + Samsung-legacy `repro_harness_dbg`/`ubsan_mem` **`PASS` (`slack = +3 870 B`)**, **`25/25` SHA-256 verificados**, `6/6` referencias congeladas `MATCH`.
- **Estado físico:** **NO VALIDADO FÍSICAMENTE TODAVÍA.** No se flasheó ni reinició el dispositivo; el firmware privado `nt36672_a23_csot.bin` permanece exclusivamente local y pendiente de autorización expresa para staging privado y pruebas `FT1`–`FT12`.


---

## Misión 7.39.1 — Primera Prueba Física OpenTouch-A23 (`E8-DUT-FT1`, 2026-12-11 — **ÉXITO PARCIAL `FT1–FT5`/`FT7` + CAUSA RAÍZ `FT6` AISLADA**)

- **Preflight (`100 % PASS`):** `25/25` SHA-256 M7.39, Stock `4.19.157-perf` en vivo (`BOOT`/`DTBO`/`6/6` GPT `MATCH`), prueba empírica KernelSU de GENI SE0 en GPI DMA (`40 644` IRQs) y `GPIO34` (`38 999` IRQs), staging privado local de `nt36672_a23_csot.bin` (`3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`) en `boot-e8-dut-ft1-private-linux-6.6.img` (`2404db61...`), `4/4` motores overlay `PASS` (`slack=+3 870 B`).
- **Resultados físicos reales en `SM-A235M` (`uptime = 309.83 s`, `0` SMMU / `0` DSI_ERR / `0` UIC, TSENS `33.2–35.5 °C`):**
  - **`FT1–FT5` y `FT7` `PASS`:** Linux `6.6.163-00055-g68b2673f4f0e` arrancó al primer intento, Display `89.958 Hz`, GENI SPI0 + GPI DMA (`633` IRQs), **trim ID real `0c0000726603 @ 0x1f64e -> NT36672C/NT36675 (0x22d00, hw_crc=2)` leído en silicio**, 18 particiones cargadas a SRAM y **`nvt_check_reset_state()` retornó `0` (`0xA0..0xAF` en `0x22D60`) `6/6` veces** (arranque + `panel_cycle 1`), `/dev/input/event0` registrado (`MT_SLOT 0..9`, `irq=89`).
  - **`FT6` `FAIL` (causa raíz 100 % aislada):** `novatek-nt36672c-spi.c:403` llamó a `nvt_verify_hw_crc()` sobre registros solo-bootloader `0x3F133`/`0x3F120`/`0x3F124` **después** de que el MCU ya había arrancado el firmware en SRAM (donde devuelven `0xFF`), provocando `-84` (`-EILSEQ`) y dejando IRQ 89 enmascarada (`FT8–FT10` bloqueadas). Contrastado línea a línea con Samsung `nt36xxx_fw_update.c:954-972`.
  - **Coexistencia y recuperación (`PASS`):** `ufs_ro_verify` `6/6` (`18/18` `MATCH`), `panel_cycle 1` (`OFF→ON`) `PASS` sin cuelgues; Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `sys.boot_completed=1`, `pstore=0`, `reset_reason=MPON`).
- **Estado:** OpenTouch-A23 **todavía NO se declara funcional** hasta capturar eventos táctiles físicos reales en `E8-DUT-FT2`.


---

## Misión 7.39.2 — Parche `0056` y Preparación Offline de `E8-DUT-FT2` (2026-12-11 — **LISTO OFFLINE / NO FLASHEADO TODAVÍA**)

- **Parche `0056` (`d73a31cd4`):** corrección alineada con Samsung `nt36xxx_fw_update.c:954-972` y `nt36xxx.c`: preserva íntegro el HW CRC en bootloader ROM, elimina la lectura post-boot de registros `0x3F1xx` desconectados, añade validación obligatoria `nvt_verify_fw_info()` (`0x22D78`, complemento `0xff`, versión `0x12`, ejes válidos), conserva `nvt_dump_bld_hw_crc()` en la ruta de fallo, reconoce ESD handshake (`0x77×6`), añade `nvt_spi_ids` y 4 suites de regresión host (`nt36672c-core-test.c`).
- **CI `48726546593` (`100 % PASS`):** `6.6.163-00056-gbeac3603fd40`, `ccache` `87.25 %` (`7m16s`), `0` warnings `W=1`, `NT36672C core tests: PASS`, `9/9` `dt_binding_check`, `7/7` `dtbs_check`, `1156/1156` `SHA256SUMS` `OK`.
- **Candidato privado local `E8-DUT-FT2`:** `boot-e8-dut-ft2-private-linux-6.6.img` (`c0740461...`), `unpack_bootimg` `3/3` `MATCH`, `4/4` motores overlay `PASS` (`slack = +3 870 B`), `20/20` SHA-256 `OK`, `9/9` referencias congeladas intactas.
- **Observación térmica registrada:** calentamiento localizado en el borde inferior del LCD dependiente del brillo (`83 %` vs `30 %`) documentado como investigación pendiente de OpenDisplay/OpenPower sin cambios eléctricos.
- **Estado:** **NO VALIDADO FÍSICAMENTE TODAVÍA.** Pendiente de autorización expresa para flasheo único de `E8-DUT-FT2`.


---

## Misión 7.39.3 — Validación Física `E8-DUT-FT2` (2026-12-11 — **FIRMWARE EN SRAM CONFIRMADO IDÉNTICO A STOCK `4.19.157`; AJUSTE DE 1 LÍNEA PARA `E8-DUT-FT3`**)

- **Preflight y seguridad:** pausa preventiva por batería al `6 %` → carga al `68 %` (`4.095 V`); brillo fijado al ~30 % (`bl_set 76`, `display-thermal = 35.1 °C`), `uptime = 230.83 s`, `0` SMMU / `0` DSI_ERR / `0` UIC / `0` deferred, `ufs_ro_verify` `6/6` (`18/18` `MATCH`), `drm_pattern` `89.883 Hz`.
- **Confirmación física directa de ejecución SRAM:** `E8-DUT-FT2` leyó de `0x22D78` **`ver=0xa0 ~ver=0x5f x=1080 y=2520`** (`0xa0+0x5f=0xff`, `gated=1`), coincidiendo **100 % bit-a-bit** con Stock `4.19.157` (`reset_klog.log:14572`: `fw_ver=160, abs_x_max=1080, abs_y_max=2520`).
- **Único bloqueo restante (`FT6`):** comparación excesiva `buf[0] != image.version` (`0xa0 != 0x12`), ausente en Samsung `nt36xxx.c:983`.
- **Recuperación Stock `4.19.157-perf`:** `100 % PASS` (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `sys.boot_completed=1`, `pstore=0`, `getevent -p /dev/input/event4` confirmó `X 0..1080`, `Y 0..2408`). OpenTouch sigue **NO declarado funcional** hasta capturar eventos táctiles físicos en `E8-DUT-FT3`.


---

## Misión 7.39.4 — Parche `0057` y Preparación Offline de `E8-DUT-FT3` (2026-12-11 — **LISTO OFFLINE / NO FLASHEADO TODAVÍA**)

- **Auditoría exacta de Samsung `4.19.157` (`nt36xxx.c:957-1005, 2492-2507, 3123-3125`):** `input_dev` se registra en `0..1080 × 0..2408`, `nvt_get_fw_info()` valida `(buf[1]+buf[2])==0xff` y actualiza `abs_x_max/abs_y_max` a `1080×2520`, y `nvt_ts_touch_report()` filtra con esos límites runtime pasando `x`/`y` **verbatim** sin escalado ni clamp arbitrario.
- **Parche `0057` (`8a4c500ed`, CI `4d4189c`, run `48859499550`):** reproduce fielmente Samsung `4.19.157` preservando HW-CRC bootloader + diagnóstico CRC en fallo + `IRQF_NO_AUTOEN` + regresiones host (`0xA0/0x5F`, `Y=2408/2409/2520/2521`, 10 dedos). Compilado en **`4m11s`** (`ccache` `87.25 %`), `0` warnings `W=1`, `9/9` `dt_binding_check`, `7/7` `dtbs_check`, `1156/1156` `SHA256SUMS` `OK`.
- **Candidato privado local `E8-DUT-FT3`:** `boot-e8-dut-ft3-private-linux-6.6.img` (`4aa932cd...`), `unpack_bootimg` `3/3`, `4/4` motores overlay `PASS` (`slack=+3 870 B`), `19/19` SHA-256 `OK`, `10/10` referencias congeladas `MATCH`. **Pendiente de autorización expresa para flasheo único.**
