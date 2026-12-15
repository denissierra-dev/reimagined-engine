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


---

## Misión 7.39.13 — OpenTouch Runtime Activation Audit (2026-12-12 — **AUDITORÍA COMPLETADA / PROPUESTA FT8 LISTA**)

- **Reconstrucción FT7-B (`0001`–`0060`):** Worktree aislado `linux-6.6-e8-ft7b` verificado bit-a-bit contra CI `48944457260` (`tree 8c839a69d2c91e3481088082369a95ee6c1a605b`).
- **Hallazgo principal (`H1: HIGH PROBABILITY` — Sincronización TDDI):** `NT36672C_PANEL_POWERED` se emite síncronamente dentro de `nt36672c_prepare()` (LP11, `~130 ms` antes de que DPU/DSI inicie el scanout HS Video a 90 Hz), mientras Samsung `4.19.157` ejecuta `nvt_ts_probe()` con video ABL activo y `nvt_ts_resume()` en `DISPLAY_EVENT_LATE` tras video activo. En FT5 (`170 s`) y FT7-B (`240 s`/`471 s`), `0x22D60` permaneció en `0xA0 (INIT)` sin progresar a `0xA1..0xA3`.
- **Segundo hallazgo (`H2: HIGH PROBABILITY` para corrupción RX larga):** `drivers/spi/spi-geni-qcom.c:475` deja `peripheral.rx_len = 0` en `SPI_DUPLEX` (frente a Samsung `4.19.157` que sí lo programa), correlacionado con el patrón exacto `6 × 18 = 108 B` (`FWINFO` repetido) en `nvt_probe_packet_result.txt` de FT5.
- **Hardware vivo Stock `4.19.157-perf`:** Completada la verificación criptográfica pendiente (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `reset_reason=MPON`, SELinux `Enforcing`) y capturada telemetría viva (`NVT-ts` `3 951` IRQs, `gpi_dma` `5 179` IRQs, `spi0.0` `5 197` mensajes / `0` errores).
- **Estado OpenTouch-A23:** Permanece **NO funcional** hasta obtener eventos físicos reales; **parche `0061` (FT8-A) propuesto y pendiente de autorización**.


---

## Misión 7.39.14 — OpenTouch TDDI Synchronization: Parche `0061` y Candidato `E8-DUT-FT8-A` (2026-12-12 — **LISTO OFFLINE / NO FLASHEADO**)

- **Auditoría de callbacks DRM en Linux `6.6.163`:** Confirmado en `drm_atomic_helper.c:1542-1553`, `dpu_encoder.c:1213-1255` y `drm_panel.c:206-260` que `panel->funcs->enable()` corre tras `dpu_encoder_virt_atomic_enable()` (con DSI HS Video / VSYNC 90 Hz activos) y `panel->funcs->disable()` corre antes de detener el video y `unprepare()`.
- **Parche `0061` (`367548010`, SHA-256 `998e28f8...`, CI `49053747803`):** Modifica exclusivamente `panel-novatek-nt36672c-pm6585jb3.c` (`+59 / -3` líneas), añadiendo `.enable`/`.disable` con trazas `boottime_ns`, protección `ctx->enabled` y guardia idempotente en `unprepare()`. `0` warnings `W=1`, `8/8` símbolos verificados, DTB bit-a-bit idéntico a FT7-B.
- **Candidato privado local `E8-DUT-FT8-A`:** `boot-e8-dut-ft8a-private-linux-6.6.img` (`fab8766370c0f701dd9b17f002055391e456768ce598ada6d10cb62dbd5623b6`), `unpack_bootimg` `3/3`, `4/4` motores `libufdt` `PASS` (`slack = +3 870 B`). **Pendiente de autorización independiente para flasheo físico.**


---

## Actualización Misión 7.39.15 — Prueba Física `E8-DUT-FT8-A` y Recuperación Stock (2026-12-12)

- **Ejecución física `E8-DUT-FT8-A` (`Linux 6.6.163-00061-g54837e7ba0c8`, `BOOT` `fab87663...`):**
  - Cronología TDDI del Parche `0061` confirmada (`prepare` `1.544045 s` → `dpu_encoder_virt_atomic_enable()` → `enable` `1.544172 s` → descarga Novatek `2.002..2.210 s`).
  - OpenDisplay `90 Hz` (`89.995 Hz`, `drm_penguin` `335` frames, brillo ~30 %), OpenUFS RO (`6/6` LUNs `18/18` `MATCH`, `0` fallos SMMU) y térmica (`33.6–35.9 °C`): **`PASS`**.
  - OpenTouch-A23 (`touch_test 60` + `gpio34_capture 2000 1000` bajo contacto confirmado): **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `0` transiciones TLMM, `RESET_STATE=0xA0` de `2.2 s` a `224.2 s`).
- **Conclusión:** Hipótesis H1 debilitada como causa suficiente; causa raíz OpenTouch-A23 sigue abierta (sin Parche `0062` todavía).
- **Restauración Stock `4.19.157-perf`:** **`PASS` verificada con KernelSU** (`SELinux Enforcing`, `BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `NVT-ts` activo con `11` IRQs).


---

## Actualización Misión 7.39.16 — Auditoría SPI GPI DMA, VBLANK TDDI y Candidato `E8-DUT-FT9` (2026-12-12)

- **Auditoría GPI DMA full-duplex:** Confirmados dos defectos en `drivers/spi/spi-geni-qcom.c` (`TRE_RX_LEN = 0` en `SPI_DUPLEX` y finalización en `TX IEOT` sin esperar `rx_desc`).
- **Auditoría VBLANK TDDI:** Demostrado que en Linux `6.6.163` (`msm_atomic.c:291`, `dpu_encoder_phys_vid.c:643`), `hw_intf->ops.enable_timing(1)` y el primer `VBLANK` ocurren **después** de `nt36672c_enable()`, por lo que FT8-A solo probó orden de callbacks DRM.
- **Parche `0062` (`e697b68e3`, SHA-256 `84296b12...`, CI `49060768131`):** Modifica exclusivamente `drivers/spi/spi-geni-qcom.c` (`+37 / -10` líneas, `gpi.c` intacto, Parche `0061` preservado). `0` warnings `W=1`, DTB idéntico a FT7-B/FT8-A, candidato privado `E8-DUT-FT9` (`e767f7c2...`) validado offline (`unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS`, `slack = +3 870 B`). **Pendiente de autorización independiente para flasheo físico.**


---

## Actualización Misión 7.39.17 — Prueba Física `E8-DUT-FT9` y Recuperación Stock (2026-12-12)

- **Ejecución física `E8-DUT-FT9` (`Linux 6.6.163-00062-gbfc6257067d7`, `BOOT` `e767f7c2...`):**
  - Parche `0062` (`spi-geni-qcom.c`): `0` regresiones, `0` timeouts, `0` residuos DMA (`TX`+`RX` completados limpiamente).
  - `nvt_probe packet` (`108 B`) reprodujo el patrón `6 × 18 B` pese a `TRE_RX_LEN=110` y `residue=0`, descartando `rx_len=0` / carrera TX-RX como causa de ese patrón.
  - OpenDisplay `90 Hz` (`90.059 Hz`), OpenUFS RO (`6/6` `MATCH`), térmica `31.6–34.3 °C`, `pstore` vacío: **`PASS`**.
  - OpenTouch (`touch_test 60`, contacto confirmado): **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `RESET_STATE=0xA0` hasta `296.7 s`). **Escenario B con matiz E.**
- **Propuesta FT10 (`0063`, SIN implementar):** sincronización TDDI post-primer `VBLANK` físico (`OPENTOUCH_FT9_ROOT_CAUSE_AND_FT10_PROPOSAL.md`).
- **Restauración Stock `4.19.157-perf`:** **`PASS` verificada con KernelSU** (`SELinux Enforcing`, `BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `NVT-ts` `889` IRQs).


---

## Actualización Misión 7.39.18 — Sincronización `VBLANK` Real y Candidato `E8-DUT-FT10` (2026-12-12)

- **Parche `0063` (`4a18abdda`, SHA-256 `4e087dfb...`, CI `49065470703`):** Diferido el arranque de OpenTouch a una workqueue ordenada cancelable (`nt36672c-tddi`) que espera confirmación explícita de `hw_intf->ops.enable_timing(1)` + primera IRQ hardware `VBLANK` del ciclo vigente (timeout `2000 ms`, sin `msleep`, `0` deadlocks, `0` warnings `W=1`, conservando Parche `0062` y DTB idéntico a FT9).
- **Candidato privado local `E8-DUT-FT10`:** `boot-e8-dut-ft10-private-linux-6.6.img` (`c09489e42b0976e074d786c74ebfea92773d240af32a0590494d5a8623c27c37`), `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS` (`slack = +3 870 B`). **Pendiente de autorización independiente para flasheo físico.**


---

## Actualización Misión 7.39.19 — Prueba Física `E8-DUT-FT10` y Recuperación Stock (2026-12-12)

- **Ejecución física `E8-DUT-FT10` (`Linux 6.6.163-00063-g3a3757117d6a`, `BOOT` `c09489e4...`):**
  - Parche `0063`: sincronización TDDI real confirmada (`enable_timing(1)` + `vblank_seq=2` + `fb0` → descarga SRAM `+446 ms` después, `0` timeouts).
  - OpenDisplay `90 Hz` (`89.875 Hz`), OpenUFS RO (`6/6` `MATCH`), térmica `31.2–33.2 °C`, `0` errores DMA/SMMU/DSI: **`PASS`**.
  - OpenTouch (`touch_test 60`, confirmación física en tiempo real): **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `RESET_STATE=0xA0` hasta `193.08 s`, patrón `6 × 18 B` persistente).
- **Siguiente fase:** **`OpenTouch-SamsungREF`** (instrumentación diferencial en `4.19.157` + evaluación de port diagnóstico temporal a `6.6.163`, preservando OpenTouch-A23 como controlador definitivo; sin `0064`, sin compilar ni flashear).
- **Restauración Stock `4.19.157-perf`:** **`PASS` verificada con KernelSU** (`SELinux Enforcing`, `BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `MPON`, `pstore` vacío).


---

## Actualización Misión 7.39.20 — Diseño e Instrumentación `OpenTouch-SamsungREF` (2026-12-12)

- **REF0/REF1/REF2 completados offline (`first-boot/mission-7.39.20/`):** matriz de dependencias (`15 195` líneas de `nt36523_spi`), auditoría live de tracefs en Stock (`0xA0 → 0xA3` observado en `19 ms` en `dmesg`), parche diagnóstico `4.19` (`24be0a28...`, `patch --dry-run` `PASS`), diseño del port temporal `CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG` y comparador host `tools/samsungref_diff.py` (`self-test: PASS`).
- **OpenTouch-A23 preservado** como controlador definitivo experimental; sin Parche `0064`, sin compilación ni flasheo hasta autorización independiente.


---

## Actualización Misión 7.39.21 — `OpenTouch-SamsungREF6.6` Compilado y Listo Offline (2026-12-12)

- **Línea base Stock `4.19.157`:** capturado ciclo OFF→ON (`1 359` SPI, `190` VBLANK, transición `0xA0 → 0xA3` en `+16.7 ms`).
- **Candidato diagnóstico temporal `E8-DUT-SamsungREF66` (`e8-dut-samsungref66`, CI `49070899122` en rama caliente `ci/a235m-e8-mission-7.39.18-ft10`):** `boot-e8-dut-samsungref66-private-linux-6.6.img` (`36e6c070b7a420ec8adf805e24286d328ac20825e2ec4d0b79d1fbedf55fe14c`), exclusión mutua probada en `System.map`, DTB idéntico a FT10, `unpack_bootimg` `3/3`, `4/4` `libufdt` `PASS` (`slack = +3 870 B`). **Pendiente de autorización independiente para flasheo físico.**

## Misión 7.39.22 — Validación física `E8-DUT-SamsungREF66` (2026-12-13)
- **Resultado:** `INCONCLUSIVE_PORT_BLOCKER`. Arranque, exclusión mutua, VBLANK (`1.5786 s`), Trim ID (`0c0000726603`), OpenDisplay `90.000 Hz` y OpenUFS RO `6/6 MATCH` validados físicamente; descarga SRAM bloqueada por `nvt_parse_bin_header() -> -22` y lectura del ring buffer bloqueada por allowlist E6.
- **Hallazgo colateral:** `nvt_probe live` leyó `live_reset_state=0xa0` y `fwinfo_valid=1` sin descarga SRAM en Linux `6.6`.
- **Recuperación:** Stock `4.19.157-perf` restaurado y verificado al 100 % con KernelSU (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, SELinux `Enforcing`).

## Misión 7.39.23 — `E8-DUT-SamsungREF66-v2` (Parche `9002`, 2026-12-13)
- Corregidos exclusivamente el parser BIN (`18/18` particiones `EXACT_3WAY_MATCH` + `9/9` tests host `PASS`) y la exportación `khaje-nvt-trace-v1` vía `/sys/kernel/debug/spi0.0/probe` (`seq_operations`, sin tocar allowlist E6).
- Build CI `49075496185` completado en `8m11s` (`87.22 %` `ccache` hits). Empaquetado privado `OFFLINE-GO = GO` (`BOOT 00a9ce26...`), pendiente de autorización de flasheo.

## Misión 7.39.24 — Validación física `E8-DUT-SamsungREF66-v2` y Causa Raíz Probada (2026-12-13)
- **Resultado:** **`PASS_FIRST_TOUCH_ON_LINUX_6_6`** (en driver diagnóstico `NVT-ts-samsungref`). Por primera vez en Linux `6.6.163`, el táctil Novatek NT36672C alcanzó **`RESET_STATE 0xA0 → 0xA3` (`+28.5 ms`)**, **`6,541` IRQs reales en `GPIO34` (`IRQ 89`) a 90 Hz**, **`6,540/6,541` tramas válidas (`99.985 %`)**, **`706,597 B` SPI por GPI DMA con `0` errores SPI/SMMU/DSI/UFS**, multitáctil físico hasta **`7` dedos simultáneos** (`S0`–`S8` confirmados visualmente, `31,054` eventos Input), **`0` toques fantasma** en `60 s`, OpenDisplay `90.002 Hz` (`bl=77`), OpenUFS RO `6/6 MATCH` (`18/18`), TSENS `31.2–34.7 °C`, `uptime = 982.65 s`.
- **Causa raíz exacta de `OpenTouch-A23` demostrada:** `novatek-nt36672c-spi.c:nvt_arm_hw_crc_and_boot_ready()` omitió escribir **`SWRST_N8_ADDR (0x03f0fe) = 0x00`** tras `BOOT_RDY (0x03f10d) = 0x01` (y la verificación `RESET_STATE_REK >= 0xA1` previa a `enable_irq`).
- **Recuperación:** Stock `4.19.157-perf` restaurado y verificado al 100 % con KernelSU (`BOOT fdf58351...`, `DTBO 9d490f7e...`, `6/6` GPT `EXACT MATCH`, `sys.boot_completed=1`, SELinux `Enforcing`, `MPON`, `pstore` vacío).

## Misión 7.39.25 — `E8-DUT-FT11` (`OpenTouch-A23` Nativo, Parche `0064` Aislado, 2026-12-13)
- Congelado `SamsungREF66-v2` en etiqueta Git `e8-dut-samsungref66-v2` (kernel `ee75eb6bc`, CI `57a308e`) y retirada limpiamente la serie temporal `9001–9002` del árbol activo sin perder historial.
- Auditoría 4-vías (`Samsung 4.19.157` original vs `SamsungREF66-v2` vs `OpenTouch-A23` vs `BOOT_TRACE.jsonl`): confirmado que Samsung `4.19.157` (`nt36xxx.c:710-724`) no escribe `SWRST_N8_ADDR=0x00`, mientras `SamsungREF66-v2` sí lo hizo y funcionó; por ello el Parche `0064` aísla exclusivamente `BOOT_RDY (0x03F10D)=0x01 → 5 ms → SWRST_N8_ADDR (0x03F0FE)=0x00 → 10 ms` + tests host (`nt36672c-core-test.c`).
- CI Run `49137515060` (`ci/a235m-e8-mission-7.39.18-ft10`, `a537d8f`, `EXPECTED_TREE 1453c4a9...`, `6.6.163-00064-g1c631fedb689`): `build` `9m22s` (`ccache` `87.25 %`), `devicetree` `4m36s`, `DTB_CI == FT10`, `CONFIG_TOUCHSCREEN_NOVATEK_NT36672C_SPI=y` (`0` símbolos `samsungref`), `unpack_bootimg` `3/3`, `fdtoverlay` + `4/4` `libufdt` **`PASS` (`slack=+3870 B`)**. Candidato privado `BOOT 3fe1267b...` + `DTBO E3-G 2758b258...` **`OFFLINE-GO = GO`**, detenido antes de flashear esperando autorización expresa.

## Cierre Físico `E8-DUT-FT11` y Preparación Provisional `E8-DUT-SamsungREF66-v3` (2026-12-13)
- **Prueba física `E8-DUT-FT11` (`0064` aislado):** **`FAIL_NO_CONTACTS`** (`irq=0`, `spi_errors=0`, `live_reset_state=0xa0`, descarga SRAM en **`828 ms`** vs `188 ms`, eco `6 × 18 B`, OpenUFS RO `6/6 MATCH`, TSENS `32.4–34.7 °C`, `arm-smmu=0`), refutando `SWRST_N8_ADDR=0x00` como causa suficiente única. Stock `4.19.157-perf` restaurado y verificado al 100 % vía KernelSU (`84/84` SHA-256 `OK`).
- **Decisión estratégica:** conservar íntegramente `OpenTouch-A23` (`0051–0064`, etiqueta `e8-dut-ft11`) y sus 7 hipótesis forenses sin implementar Parche `0065` por ahora; adoptar **`SamsungREF`** como controlador táctil provisional.
- **Preparado offline `E8-DUT-SamsungREF66-v3` (Parche `9003`, CI `49140946782`, `build` `7m08s`, `ccache` `87.23 %`, `devicetree` `4m54s`):** revisa exclusivamente (1) liberación limpia de los 10 slots (`nt36xxx_touch_decode.h` + `INPUT_MT_DROP_UNUSED` + ESD guard, tests host `PASS`) y (2) recuperación tras ciclos OFF→ON del panel (`power_status` rollback, `REK` audit, `suspend_cycles`/`resume_cycles` + initramfs `diag5+panel_cycle` `75/75` host tests `PASS`). **`BOOT ea57fd58...` + `DTBO E3-G 2758b258...` (`OFFLINE-GO = GO`), detenido antes de flashear esperando autorización expresa.**


## Cierre Físico Misión 7.39.26 — Congelación Provisional `E8-DUT-SamsungREF66-v3` y Handoff OpenGPU-A23 (2026-12-13)
- **Validación física `E8-DUT-SamsungREF66-v3` (`6.6.163-00067-g027c16d2ba72`, Parche `9003`, `BOOT ea57fd58...`, `DTBO E3-G 2758b258...`):** **PASS TOTAL (`uptime = 627.82 s`)**:
  - **Multitáctil 10 dedos simultáneos:** `max_simultaneous=10`, `slots_mask=0x3ff` (`S0`–`S9` simultáneos), `4,156` IRQs en `Test 1`.
  - **Precisión `(X,Y)` y liberación explícita de slots (`Test 4`, `touch_events 25`):** centro `(553,1167)` / `(538,1207)`, 4 esquinas `(83,134)`, `(1076,308)`, `(932,2349)`, `(82,2281)` / `(119,2392)` y multitáctil `1→5` dedos con liberaciones parciales y totales `active=0 btn=0` verificadas trama por trama en `evdev`.
  - **0 contactos fantasma (`60 s`):** `0` eventos, `0` `SYN`, `0` IRQs.
  - **3/3 ciclos reales `panel_cycle 1` (`OFF→ON`):** `suspend_cycles=3`, `resume_cycles=4`, `resume_failures=0`, `RESET_STATE=0xa3` y `rek_rc=0` en los 3 ciclos (`1,166 / 1,544 / 1,580 ms`), con toque físico inmediato verificado tras los ciclos (`Ciclo 1`: `735` IRQs; `Ciclo 3`: `2,634` IRQs).
  - **Coexistencia y estabilidad:** `8,520` IRQs totales, `920,302 B` SPI, `0` errores SPI/SMMU/DSI/UFS, OpenDisplay `89.882 Hz` (`bl=77`), OpenUFS RO `6/6 MATCH`, TSENS `32.0–33.6 °C`.
- **Restauración Stock `4.19.157-perf`:** **100 % PASS** vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT, `SELinux Enforcing`, `MPON`, `pstore` vacío, `BAT_CAP=63%`, `31.3 °C`).
- **Congelación provisional y Handoff:** `SamsungREF66-v3` congelado como controlador táctil provisional de Khaje Core (`e8-dut-samsungref66-v3-provisional-freeze`, kernel `9ba5c9a9d` / CI `84b36eb`); `OpenTouch-A23` nativo (`0051–0064`, `e8-dut-ft11`) preservado; informe `OPENGPU_A23_INTEGRATION_HANDOFF_REPORT.md` listo con GPU/SMMU gráfico aún deshabilitados hasta autorización expresa.


## Misión 7.40 — OpenGPU-A23: Auditoría SMMU, Reconciliación G4 y Candidato `E8-DUT-GPU-CTRL` Offline (2026-12-13)
- **Auditoría SMMU gráfico (`adreno_smmu@59a0000`):** contrastados `running.dts`, Samsung `4.19.157` (`arm-smmu.c`/`kgsl_iommu.c`), Linux `6.6.163` (`arm-smmu-qcom.c`) y el `boot_dmesg.log` vivo de `apps_smmu@c600000`. **`GPU-PROBE` se mantiene `BLOCKED`** (no empaquetado ni activado) por falta de evidencia física de `IDR1.NUMCB`/`CB0` en `59a0000`, ausencia de `.cfg_probe`/`.write_s2cr` en `qcom_adreno_smmu_500_impl` y reset global destructivo previo al allocator.
- **Reconciliación OpenGPU G4 (`2339640b6`) sobre `SamsungREF66-v3` (`9ba5c9a9d` → `51cd41ae3`, parches `9101–9107`):** integrados catálogo A610 v2 (`0x06010001`), `ADRENO_QUIRK_IOMMU_REQUIRED`, `&gmu_wrapper` acotado (`0x26000`), `zap-shader` (`a610_zap.mdt`), `CONFIG_SM_GPUCC_6225=y`, `CONFIG_DYNAMIC_DEBUG=y`, `sm6225-samsung-a235m-e8-dut-gpu-ctrl.dts` y corrección `dtc` (`9107`) sobre `khaje-core/sm6225-6.6-e8-ft10` sin ramas ni worktrees nuevos.
- **CI [`49154689708`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49154689708) (`f7c5ffe`, etiqueta `e8-dut-gpu-ctrl-v2`):** `build` `SUCCESS` (`39m35s`, `0` warnings `W=1` en archivos OpenGPU, `1.5 GiB` `ccache` calentado), `devicetree` `SUCCESS` (`10/10` bindings incl. `binding_gpu=0`, `8/8` DTBs incl. `e8-dut-gpu-ctrl=rc:0,diag:2`).
- **Candidato privado `E8-DUT-GPU-CTRL` (`OFFLINE-GO = GO`, NO flasheado):** `BOOT 56cd1654...` + `DTBO E3-G 2758b258...` (`unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS slack=+3870 B`, `gpu`/`adreno_smmu`/`gmu_wrapper`/`gpucc` verificados en `status = "disabled"`). Detenido esperando autorización física.

- **Validación física `E8-DUT-GPU-CTRL-v2` (`6.6.163-00074-gffc067a89b6a`, CI `49154689708`):** **PASS TOTAL (`uptime 154.11 s`)**: `8/8` CPUs, los 4 nodos GPU confirmados `disabled` en `/proc/device-tree` (`platform devices 59 = 0`, `0` menciones en `dmesg`), OpenDisplay `90.126 Hz` (`bl=77`), OpenUFS RO `6/6 MATCH`, `SamsungREF66-v3` `811` IRQs / `0` errores SPI, `0` fallos SMMU/NOC/XPU/DSI, TSENS `30.5–32.0 °C`. Restauración Stock `4.19.157-perf` `100 % PASS` vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT, `SELinux Enforcing`, `MPON`). Congelado en etiqueta **`e8-dut-gpu-ctrl-v2-stable`**.
- **Avance decisivo en auditoría SMMU gráfico (`OPENGPU_SMMU_SAMSUNG_VS_UPSTREAM_DESIGN.md`):** `/proc/interrupts` en vivo en Stock `4.19.157-perf` demostró que `kgsl_smmu@59a0000` asigna exactamente **`CB0` (`hwirq 199`/`SPI 167`, `IRQ 59`)** a `gfx3d_user` (`SID 0`) y **`CB1` (`hwirq 200`/`SPI 168`, `IRQ 60`)** a `gfx3d_secure` (`SID 2`, master-side HLOS), probando que `CB0` es no-seguro y HLOS-owned. Además Samsung `drivers/iommu/arm-smmu.c` tiene **`0` dependencias de KGSL**, permitiendo reutilizar limpiamente su `handoff` + `skip_init` selectivo en `~70–90` líneas en Linux `6.6.163` `arm-smmu-qcom.c` sin portar KGSL.


## Misión 7.40.1 — `Patch 9108` (SM6225 Graphic SMMU) y Candidatos Escalonados Offline (`2026-12-13`)
- Implementados **`Patch 9108`** (`7d0508a11`, adaptación selectiva `skip_init` + handoff exclusivamente para `adreno_smmu@59a0000` en SM6225, sin tocar `apps_smmu@c600000`, sin hardware bypass y rechazando cualquier banco distinto de `CB0` o maestro no-GPU) y **`Patch 9109`** (`8fcd722ac`, dos DTBs escalonados sin modificar `E8-DUT-GPU-CTRL-v2`).
- Compilación ARM64 (`W=1`, `0` warnings en `arm-smmu`/OpenGPU) y validación `dt-schema` (`10/10` bindings, `10/10` DTBs `rc=0`) completadas en CI Run `49206145000` (`7m01s` + `6m24s`, `ccache 87.22 %`, etiquetas `e8-dut-gpu-smmu-probe` y `e8-dut-gpu-probe-320mhz`).
- Empaquetados y verificados localmente (`mkbootimg v2`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4 libufdt`) ambos candidatos privados (`BOOT 0c94b121...` para Escalón 1 y `BOOT 8f16f94d...` GATED con `5/5` firmwares locales para Escalón 2), junto con los 8 informes de la Misión 7.40.1 y `MISSION_7_40_1_SHA256SUMS.txt`. **Cero flasheos realizados**; dispositivo intacto en Stock `4.19.157-perf` esperando autorización para Escalón 1.
- **Validación física Escalón 1 (`E8-DUT-GPU-SMMU-PROBE`, `2026-12-13`):** **PASS TOTAL** (`uptime 126.02 s`, `5990000.clock-controller` y `59a0000.iommu` enlazados sin `devices_deferred`, `NUMSMRG=4`, `NUMCB=5`, `handoff_smrs=0`, `reserved_cbs=0`, `cb0_free=1`, `ID7=0x24`, `sCR0=0x00200406`, `sACR=0x1c`, `sGFSR=0`, `runtime_status=suspended`, `0` errores SMMU/NOC/XPU/TZ, `0` regresiones en Display `89.955 Hz` al `30 %` / UFS RO `6/6` / `SamsungREF66-v3` / Dual-ACM, TSENS `30.1–31.6 °C`). Stock `4.19.157-perf` restaurado y verificado criptográficamente vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT `MATCH`, `MPON`, `pstore` vacío). Veredicto formal: **compuerta superada (`GO`) para solicitar autorización del Escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`)**.
- **Validación física Escalón 2 (`E8-DUT-GPU-PROBE-320MHZ`, `2026-12-13`):** **`GPU-PROBE-PASS`** (`FIRST-RENDER-PASS` aún pendiente hasta añadir cliente determinista `DRM_IOCTL_MSM_SUBMIT` en initramfs). Adreno 610 v2 (`0x06010001`) enlazado a `drm/msm`, adjunto Stage-1 exclusivo a **`CB0`** (`IRQ 92 / hwirq 199 = 0` fallos; `CB1..CB4` conservados), `a630_sqe.fw` cargado, `adreno_load_gpu -> msm_gpu_hw_init` (ZAP + SQE + ringbuffers) completado con `ret=0` (`87 ms` activo -> `runtime_status=suspended`), `IRQ 107` (`gpu-irq`), **`renderD128` expuesto**, OPP único `320 MHz`, `0` regresiones en Display/UFS RO/Touch/USB, TSENS `32.0–33.2 °C` en `147.93 s`. Documentado `WARNING` puntual en `clk_zonda_pll_set_rate()` (sin parchear). Stock `4.19.157-perf` restaurado y verificado `100 %` vía KernelSU (`8/8 MATCH`, `MPON`, `pstore` vacío).


## Misión 7.40.2 — `FIRST-RENDER` (Preparación Offline — Cliente Diagnóstico DRM/MSM, `2026-12-13`)
- **Congelación de referencia `GPU-PROBE-PASS`:** anclada con etiqueta anotada `e8-dut-gpu-probe-320mhz-pass` en kernel (`8fcd722ac`) y CI (`38d227c`, publicada en `origin`); candidato `E8-DUT-GPU-PROBE-320MHZ` (`8f16f94d...`) preservado intacto.
- **Cero cambios al kernel / ramas:** kernel `6.6.163-00076-ge053c9c76ffb` (`Image.gz` `2394ca52...`) y DTB OPP único `320 MHz` (`aedeeb38...`) reutilizados bit-a-bit sin recompilación; `clk_zonda_pll_set_rate()` mantenido sin parchear para evaluar su impacto en vivo; `0` ramas nuevas, `0` worktrees nuevos.
- **Cliente diagnóstico freestanding DRM/MSM (`gpu_diag.h` / `gpu_diag.c`):** implementados `gpu_info`, `gpu_probe_submit` (PM4 Type-7 `CP_NOP` + `CP_MEM_WRITE` + `4× CP_MEM_TO_MEM` + `CP_REG_TO_MEM(ALWAYS_ON)` + `CP_WAIT_MEM_WRITES`, fence acotado `2000 ms`, verificación de centinelas y deltas IRQ/SMMU) y `gpu_render_visual` (framebuffer PRIME `1080×2408` puesto a cero por CPU, escrito al **100 % por Adreno 610** en 8 envíos PM4 a través de SMMU CB0, verificado contra SHA-256 determinista `f183cedb3e2d5eda67b751a8e218569a8c0e3f86fadd398fc5637372ccc8ebbf` y presentado vía KMS a `90 Hz`).
- **Validaciones offline 100 % PASS (`NO FLASHEADO`):** `96/96` pruebas host PASS (`-Wall -Wextra -Werror`), static AArch64 ELF (`0` warnings, `GNU_STACK RW`), `6/6` firmwares privados verificados en initramfs local (`cf90ac03...`), `E8-DUT-GPU-FIRST-RENDER-320MHZ` (`BOOT f1b83dca...` + `DTBO E3-G 2758b258...`) validado con mapa físico sin solapes, `unpack_bootimg 3/3`, `fdtoverlay` y `4/4 libufdt` (`slack=3870`). **Pendiente autorización física; NO se declara `FIRST-RENDER-PASS`.**
- **Validación física `E8-DUT-GPU-FIRST-RENDER-320MHZ` (`2026-12-13`):** **`FIRST-RENDER-PASS` EN SILICIO REAL (`uptime 248.28 s`, OPP único `320 MHz`)!**
  - `gpu_info` OK (`GPU_ID=610`, `CHIP_ID=0x6010001`, `MAX_FREQ=320 MHz`, `VA=0x100000000..+4 GiB`, `FAULTS=0`).
  - `gpu_probe_submit` **`3/3 PASS`** (`1.87–2.01 ms`, `CP_MEM_WRITE 16/16`, `CP_MEM_TO_MEM 4/4`, `CP_REG_TO_MEM ALWAYS_ON` vivo `0x15544 -> 0x18ae3 -> 0x17fe1`, `guards=OK`).
  - `gpu_render_visual` **`PASS` con confirmación visual humana:** framebuffer PRIME `1080×2408` puesto a cero por CPU (`cpu_pre_nonzero=0`) y escrito al **100 % por Adreno 610** en `8/8` envíos PM4 (`1.38 s`, `mismatches=0/2600640`, SHA-256 bit-exacto `f183cedb3e2d5eda67b751a8e218569a8c0e3f86fadd398fc5637372ccc8ebbf`), escaneado zero-copy a `89.919 Hz` (`gpu:init 0x100000000` + `mdp_kms 0x00a01000`).
  - **Estabilidad y coexistencia:** `IRQ 107` (`gpu-irq`) = `11` exactas por 11 envíos; `IRQ 91/92` (`adreno_smmu`) = `0`, `IRQ 17..22` (`apps_smmu`) = `0`, `MSM_PARAM_FAULTS=0`, `MSM_PARAM_SUSPENDS=14`; `clk_zonda_pll_set_rate` solo `1` vez al arranque (`0` recurrencias durante envíos/runtime PM); TSENS `30.8–32.8 °C` (`gpu-thermal=31.6 °C`); `SamsungREF66-v3` intacto (`0` errores SPI); `OpenUFS RO` `6/6 LUNs MATCH`.
  - **Recuperación Stock `4.19.157-perf`:** restaurado y verificado **`8/8 MATCH`** vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT, `Enforcing`, `MPON`, `pstore` sin crashes, `37 %`, `29.9 °C`).


## Misión 7.40.3 — `FIRST-3D` (Mesa 24.3.4 Freedreno + Turnip + Video H.264 @ 320 MHz, `2026-12-14`)
- **Validación física `E8-DUT-GPU-FIRST-3D-320MHZ` (`BOOT 3b57c835...` + `DTBO E3-G 2758b258...`, kernel congelado `6.6.163` sin cambios):** **`FIRST-3D-PASS` EN SILICIO REAL (`uptime 143.62 s`, OPP único `320 MHz`)!**
  - **OpenGL ES 3.2 (`gpu_3d_test 15`):** `EGL 1.5`, `GL_VENDOR=freedreno`, **`GL_RENDERER=FD610`**, **`OpenGL ES 3.2 Mesa 24.3.4`** (ZERO LLVM / ZERO `llvmpipe`), shaders vertex+fragment + textura `256×256` mipmapped + `GL_DEPTH_TEST`, `READPIXELS PASS`, **`667` frames = `44.45 FPS` a `1080×2408`**, `gl_err=0x0`, `gpu_irq=+670`, `smmu_faults=0`, **confirmado visualmente por el propietario**.
  - **Video H.264 por shader GPU (`gpu_video_test 900`):** `1024×576@30fps` convertido `BT.709 YUV420p→RGB` en el fragment shader de Adreno 610: **`862` frames en `28.73 s` = `30.00 FPS` exactos**, `gl_err=0x0`, `gpu_irq=+929`, `smmu_faults=0`, `TSENS=42.4 °C`, **confirmado visualmente por el propietario**.
  - **Vulkan (`gpu_vk_test`):** **`Turnip Adreno (TM) 610`** (`vendor=0x5143`, `device=0x06010001`, `api=1.0.296`, `INTEGRATED_GPU`), `vkCmdFillBuffer` verificado **`1024/1024`**, `gpu_irq=+1`, `smmu_faults=0`.
  - **Estabilidad, coexistencia y recuperación:** `IRQ 107 (gpu-irq) = 1 600` exactas (`43.96 s` GPU activa), `0` fallos SMMU (`IRQ 91/92=0`, `IRQ 17..22=0`), `0` hangs, `clk_zonda_pll_set_rate` solo `1` vez al arranque, TSENS `38.6–40.1 °C`, `SamsungREF66-v3` intacto (`0` SPI errors), `OpenUFS RO 6/6 MATCH`. Stock `4.19.157-perf` restaurado y verificado **`8/8 MATCH`** (`Enforcing`, `MPON`, `pstore` vacío).


---

## Misiones 7.40.4 + 7.40.5 — OpenGPU-A23 GPU DVFS, Estabilidad Sostenida y Cierre Oficial (2026-12-14)

- **Estado:** **`OPENGPU-A23 COMPLETE & FROZEN`** (`e8-dut-gpu-dvfs-stable`)
- **Candidato congelado:** `E8-DUT-GPU-DVFS` (`BOOT 7544f48ae6631696eeb9dcf80fce8b2a862036a636c29f8a2e9aef3c1c84b339`, `DTBO 2758b258...`, `Linux 6.6.163-00078-g49c896ddda90`, CI Run `49346139988`, `ccache 87.27 %`, `0` advertencias `W=1`).
- **Misión 7.40.4 (GPU DVFS):**
  - Parche `9110` (`clk_zonda_pll_set_rate`, auditado frente a upstream `85e8ee59dfde1a7b847fbed0778391392cd985cb`): **`0` advertencias Zonda PLL y `0` advertencias `devfreq`**.
  - Parche `9111` (6 OPPs originales de Samsung, sin OC/UV): `320` (`39.86 FPS`), `465` (`41.89 FPS`), `600` (`42.07 FPS`), `785` (`45.42 FPS`), `1025` (`60.09 FPS`), `1114.8 MHz` (**`84.89 FPS`** @ `1080×2408` OpenGL ES 3.2 `FD610`), descensos `1114 → 600 → 320` y DVFS `simple_ondemand` (`60.14 FPS`) — **`6/6 PASS`**.
  - Hallazgo técnico documentado: residuo `+97/+98 Hz` del PLL Zonda en `320/785/1025 MHz` frente a `msm_devfreq_active()` (`dev_pm_opp_find_freq_ceil()`).
- **Misión 7.40.5 (Estabilidad y Coexistencia):**
  - `gpu_3d_test 30` (`44.08 FPS`, `1323` frames, 1 `KMS_PAGEFLIP_TIMEOUT` puntual en `frame=261` recuperado), `gpu_video_test 900` (`30.00 FPS` exactos, `862` frames), `gpu_vk_test` (`Turnip 1024/1024`), `gpu_probe_submit` (`16/16 + 4/4`).
  - `30` ciclos `MSM_PARAM_SUSPENDS`, `310` transiciones DVFS por los 6 OPPs, `4259` `gpu-irq`, `0/8` fallos SMMU, `TSENS 37.8–42.8 °C`, OpenDisplay `90 Hz` + `SamsungREF66-v3` + OpenUFS RO `6/6 MATCH` + Dual-ACM intactos (`uptime 205.67 s`).
- **Recuperación Stock `4.19.157-perf`:** restaurado (`BOOT` + `DTBO`) y verificado por KernelSU **`8/8 MATCH`**, `Enforcing`, `MPON`, `pstore = 0`.
- **Auditoría Android 17:** completada sobre `extract-ikconfig` + hardware real (`first-boot/mission-7.40.5/KHAJE_CORE_6_6_ANDROID_17_COMPATIBILITY_AUDIT.md`).


---

## Fase A17-0 + Fase A17-1 — Preparación del Kernel para Android 16/17 (`khaje-core-a17.config`, Parche `9201`, 2026-12-14)

- **Recuperación de contexto (A17-0):** Verificados worktrees, etiqueta congelada `e8-dut-gpu-dvfs-stable` (`ebeff0f91` kernel / `eb22491` CI) y `6/6` candidatos privados congelados bit-a-bit (`7544f48a...`, `3b57c835...`, `f1b83dca...`, `8f16f94d...`, `0c94b121...`, `56cd1654...`) sin repetir auditorías físicas.
- **Contraste oficial ACK `android15-6.6` y `kernel/configs` (`v/android-6.6`, `b/android-6.12` A16, `c/android-6.12` A17):**
  - Confirmado que `b/android-6.12` (Android 16) y `c/android-6.12` (Android 17) son idénticos en `android-base.config` y solo añaden `CONFIG_IP_NF_MATCH_RPFILTER=y` (y promueven `CONFIG_BPF_JIT_ALWAYS_ON=y`) frente a `v/android-6.6`.
  - Corregida discrepancia preliminar: AOSP `v/android-6.6/android-base.config` exige explícitamente **`# CONFIG_PM_AUTOSLEEP is not set`** (junto con `CONFIG_PM_WAKELOCKS=y`).
  - Detectadas y resueltas dependencias reales de `olddefconfig` en Linux `6.6.163`: `CONFIG_EXPERT=y` desactivaba `CONFIG_NAMESPACES` (`default !EXPERT`), corregido declarando `NAMESPACES` + `UTS/IPC/USER/PID/NET_NS=y`, `LEDS_CLASS_MULTICOLOR=y` (para `HID_PLAYSTATION=y`) y `NET_ACT_MIRRED=y` (para `IFB=y`).
- **Fragmento independiente `arch/arm64/configs/khaje-core-a17.config` (Parche `9201`, commit `b8f6137e0`, sin ramas ni worktrees nuevos):**
  - **`283/283` símbolos resueltos (`0` discrepancias)**, **`69/69` símbolos hardware E8 sin regresiones (`0` errores)**, **`267/279` símbolos oficiales AOSP `v/6.6 + c/6.12 + cond ARM64` cumplidos** (únicas `12` brechas documentadas: `5` de toolchain Clang/LLVM + `7` de código ACK-only: `DM_DEFAULT_KEY`, `CPU_FREQ_TIMES`, `UID_SYS_STATS`, `TRACE_GPU_MEM`, `ASHMEM`, `NF_XT_MATCH_QUOTA2/_LOG`).
  - Seguridad íntegra: `SELinux` + `SECURITY_NETWORK` + `LSM` activos; `ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y`, `QCOM_TSENS=y`, `QCOM_WDT=y` preservados; `# CONFIG_SCSI_UFS_CRYPTO is not set` y `# CONFIG_QCOM_ICE is not set` mantenidos hasta auditoría dedicada TrustZone/SCM (protegiendo `userdata` de Stock).
- **Compilación y validación offline completa (`CI Run 49357078116`, `ci/a235m-e8-mission-7.39.18-ft10` @ `887b7e0`):**
  - `build`: **`PASS (41m43s)`** (`6.6.163-00079-g7d59bda3b275`, `KCONFIG AUDIT PASSED: 95 =y, 6 =m, 5 disabled`, `1 235` módulos, `19 392` símbolos, `7/7` nuevos símbolos A17-1 verificados en `vmlinux`: `selinux_init`, `init_f2fs_fs`, `erofs_module_init`, `dm_init`, `system_heap_create`, `psi_init`, `pm_wake_lock`, `ccache 2.0/4.0 GB` almacenado).
  - `devicetree`: **`PASS (6m9s)`** (`10/10` bindings `rc=0`, `11/11` DTBs `rc=0`).
- **Informes generados:** `first-boot/mission-a17-1/A17_1_ACK_COMPARISON_AND_SUBSYSTEM_AUDIT.md`, `A17_1_OPEN_GRAPHICS_STACK_PREP.md` y `MISSION_A17_1_SHA256SUMS.txt`. **Cero flasheos, reinicios ni modificaciones a `userdata`.**

- **Validación física DUT Regression (`A17-1`, `BOOT 81d2fae7...`, `DTBO 2758b258...`, 2026-12-14):** **`DUT-NO-GO` (1 regresión crítica aislada; pruebas detenidas y evidencias preservadas).**
  - **Causa raíz probada:** `CONFIG_DRM_VGEM=y` en `khaje-core-a17.config` (no requerido por AOSP `v/6.6` ni `c/6.12`) inicializó `vgem` a `t=0.458 s` tomando **`minor 0`** (`/dev/dri/card0`, `/dev/dri/renderD128`) y desplazando `drm/msm` (`t=1.245 s`) a **`minor 1`**, provocando `GETRESOURCES failed` en `drm_pattern` y `MSM_PARAM_* = ERR(-22)` en `gpu_info`.
  - **Sin regresiones en el resto de subsistemas verificados:** arranque `+22 s` con offsets de Stock (`ramdisk_offset=0x02000000`, `Image.gz 16.32 MiB`), `8/8` CPUs, `deferred=0`, `OpenUSB` Dual-ACM, `OpenUFS RO 6/6 MATCH`, `NVT-ts-samsungref` en `/dev/input/event0`, `bl_set 76 rc=3`, `adreno` + `6/6` OPPs + `0` fallos SMMU + `0` warnings `zonda`/`pll0`, `16/16` TSENS `34.3–35.9 °C`, `system_heap_create` + `add_default_cma_heap` + `device-mapper 4.48.0` + `zram0` + `binder_init`.
  - **Recuperación Stock `4.19.157-perf`:** restaurado y verificado **`8/8 EXACT MATCH`** vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT `sda..sdf`, `SELinux Enforcing`, `pstore=0`). Informes: `first-boot/mission-a17-1/A17_1_DUT_REGRESSION_REPORT.md`, `A17_1_E8_COMPARISON.md`, `A17_1_DUT_SHA256SUMS.txt`. **A17-2 detenido hasta corregir `DRM_VGEM` y repetir DUT Regression.**

- **Misión `A17-1-FIX1-NOVGEM` (Parche `9202`, CI Run `49373837449`, `6.6.163-00080-g13037a7b9914`, 2026-12-14):** **`DUT-GO` (8/8 subsistemas `PASS`, 0 regresiones frente a `E8-DUT-GPU-DVFS-STABLE`)!**
  - Corrección mínima de 1 línea en `khaje-core-a17.config` (`# CONFIG_DRM_VGEM is not set`, diff de solo 2 líneas en `.config`: `DRM_VGEM=y→n`, `DRM_GEM_SHMEM_HELPER=y→m`; Parche `9201` preservado). Compilado en `20m8s` (`ccache 86.64 %`), `vgem_init` ausente, `DTB EXACT_BIT_FOR_BIT`.
  - Validación física completa (`BOOT 2f0059cd...`, `DTBO 2758b258...`, `uptime 191.60 s`): `drm/msm` en **`minor 0`** (`0` `vgem`), `OpenDisplay` **`89.928 Hz`**, brillo `32→127→76` confirmado en `bl/actual_brightness` (`rc=3/4` = bytes escritos por `write()`), `OpenTouch` **`10` dedos (`0x3ff`, `1 727` tramas, `1 995` IRQs)**, `OpenGPU` Freedreno ES 3.2 `6/6` OPPs (`33.15→71.89 FPS`) + `auto` (`52.87 FPS`, **`112` transiciones DVFS**, `21` suspends) + Video H.264 **`30.00 FPS`** + Vulkan Turnip **`1024/1024`** + `1 922` `gpu-irq` + **`0` fallos SMMU** + **`0` warnings `zonda`/`pll0`**, `OpenUFS RO` **`6/6 MATCH`** (`3/3` ciclos), `TSENS 37.8–41.7 °C`, `deferred=0`.
  - Recuperación Stock `4.19.157-perf`: **`8/8 EXACT MATCH`** vía KernelSU (`Enforcing`, `pstore=0`, `userdata` intacto). Informe: `first-boot/mission-a17-1/fix1-novgem/A17_1_FIX1_NOVGEM_REPORT.md`. **Listo para autorización de Fase A17-2.**


---

## Misión A17-2 — Backports ACK `android15-6.6` y Handoff Gráfico Android (`OFFLINE-GO`, 2026-12-14)

- **Base congelada preservada:** etiqueta anotada `a17-1-fix1-novgem-dut-go` creada y publicada en `origin` (`cd91b553a` kernel / `8c6b9e4` CI, `BOOT 2f0059cd...` `chmod 0444`, `DTBO 2758b258...`), preservando los `6/6` candidatos E8 intactos.
- **Backports ACK atómicos (`9203–9207`, `W=1` `0` warnings en los 4 backports):**
  - `9203` (`ce8a4775b`): `CONFIG_DM_DEFAULT_KEY` (`dm-default-key.c` + `bi_skip_dm_default_key` en `blk_types.h`/`blk-crypto.h`/`bio.c`, claves estándar `v2`; `wrappedkey_v0` → `-EOPNOTSUPP`; sin activar `QCOM_ICE` ni `SCSI_UFS_CRYPTO`).
  - `9204` (`bf59757b3`): `CONFIG_CPU_FREQ_TIMES` (`cpufreq_times.c`/`.h` + hooks `sched.h`/`fork.c`/`cputime.c`/`cpufreq.c`/`fs/proc/base.c`, sin vendor hook GKI).
  - `9205` (`9b4ee5b0e`): `CONFIG_UID_SYS_STATS` (`uid_sys_stats.c` + `syscfs` en `task_io_accounting`/`fs/sync.c` + hook limpio `uid_sys_stats_task_exit()` en `kernel/exit.c`).
  - `9206` (`0719a8b5d`): `CONFIG_TRACE_GPU_MEM` (prompt en `drivers/gpu/trace/Kconfig` para `trace_gpu_mem.c` in-tree).
  - `9207` (`c4e5bbdc8`): habilitación de los 4 símbolos en `khaje-core-a17.config` (diff exacto de 4 líneas en `.config`, `# CONFIG_DRM_VGEM is not set` preservado).
- **Contraste con `compatibility_matrix.202404.xml` de la GSI AOSP 17 QPR2 (`OpenAndroid-A23`):** **`270 / 278` PASS en GCC** (solo `5` de Clang/LLVM + `3` legacy diferidas `ASHMEM`/`QUOTA2`) y **`275 / 278` diseñados en la variante independiente Clang/LLVM** (`.github/workflows/a235m-a17-clang-llvm.yml`, preparada y commiteada sin tocar el baseline GCC).
- **CI Run [`49386472931`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49386472931) (`6.6.163-00085-gb4005532f5a0`, `635083f3`):** `build` **`PASS (39m23s)`** (`KCONFIG AUDIT PASSED: 99 =y, 6 =m, 6 disabled`, `default_key_ctr`/`cpufreq_times_create_policy`/`proc_uid_sys_stats_init`/`TRACE_GPU_MEM` en `vmlinux`, `0` `vgem_init`), `devicetree` **`PASS (6m36s)`** (`10/10` bindings, `11/11` DTBs `rc=0`, `DTB EXACT_BIT_FOR_BIT`), `1 266/1 266` `SHA256SUMS OK`.
- **Entregables (`first-boot/mission-a17-2/`):** `A17_2_ACK_BACKPORT_REPORT.md`, `A17_2_ANDROID_GRAPHICS_HANDOFF.md`, `A17_2_COMPATIBILITY_MATRIX.md`, `A17_2_SHA256SUMS.txt` (`23/23` verificados). **Veredicto: `OFFLINE-GO` (sin flasheo ni inicio de Android).**


---

## Actualización Misión A17-2 — DUT Backport Validation (`6.6.163-00085-gb4005532f5a0`, 2026-12-14)

- **Candidato probado:** A17-2 GCC (CI Run [`49386472931`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49386472931), `boot-a17-2-dut-validation-private-linux-6.6.img` SHA-256 `80c7ef32...`, DTBO congelado `2758b258...`).
- **Regresión de hardware (`8/8` subsistemas):** **0 regresiones** — Boot (`8/8` CPUs, `deferred=0`, `0` fallos SMMU/NOC/XPU/TZ/Zonda/PLL0), OpenUSB (`4e00000.usb` high-speed Dual-ACM), OpenDisplay (`drm/msm` `minor 0`, `vgem=0`, `1080×2408@89.851Hz`, brillo `32→127→76`), OpenTouch (`10/10` dedos `0x3ff`, `1576` IRQs), OpenGPU (PM4 PASS, Freedreno ES 3.2 `79.88 FPS`, Video `30.00 FPS`, Turnip Vulkan `1024/1024`), GPU DVFS (`6/6` OPPs `320..1114.8 MHz`, `54` transiciones), OpenUFS RO (`6/6 MATCH`), OpenPower (`16/16` TSENS `36.6–42.4 °C`).
- **Backports ACK en silicio:**
  - `DM_DEFAULT_KEY` + `blk-crypto-fallback` (RAM-only `/tmp/synth_ram.img` → `/dev/loop0` → `/dev/dm-0`, 0 escrituras UFS): **PASS** (`wrappedkey_v0` rechazado `-95`/`-EOPNOTSUPP`, clave inválida rechazada `-22`/`-EINVAL`, round-trip `65 536 B` `0/65536` errores, `0/16` bloques en claro en respaldo).
  - `UID_SYS_STATS` (`syscfs`): **PASS** (`/proc/uid_cputime/show_uid_stat`, `/proc/uid_io/stats` `syscfs 2→3`, `/proc/uid_procstat/set` activos).
  - `CPU_FREQ_TIMES`: **INCOMPLETE** (`/proc/self/time_in_state` vacío porque `cpu0..7` aún carecen de driver `cpufreq` / `qcom-cpufreq-hw` en el DTB congelado E8).
  - `TRACE_GPU_MEM`: **INCOMPLETE** (`CONFIG_FTRACE` deshabilitado → sin `tracefs`, y `0` llamadas a `trace_gpu_mem_total()` en `drivers/gpu/drm/msm/`).
- **Workflow paralelo Clang/LLVM:** CI Run [`49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716) terminó con fallo de validación exit 74 después de compilar; la causa `llvm-nm | grep -q` con `pipefail` se corrigió guardando la salida en archivo. El fix fue verificado en Clang A17-3 run `49467385056`.
- **Restauración Stock `4.19.157-perf`:** **8/8 EXACT MATCH** (`BOOT`, `DTBO`, `sda..sdf`, `SELinux Enforcing`, `pstore` vacío).
- **Veredicto Misión A17-2 DUT:** **`DUT-INCOMPLETE`** (0 regresiones; informes en `first-boot/mission-a17-2/A17_2_DUT_VALIDATION_REPORT.md`, `A17_2_CRYPTO_TEST_REPORT.md`, `A17_2_DUT_SHA256SUMS.txt`).


## A17-3 — seguimiento offline y gate físico (2026-12-15)

- **Kernel:** rama `khaje-core/sm6225-6.6-e8-ft10`, HEAD `2cf39cf8c`, tree `a0168fdea5540240994c7a77ab189ed3b8f03036`; patches `9208–9213` en CI. La serie `9201–9213` se reconstruyó desde `e2bb30811` con tree idéntico al `EXPECTED_TREE`. El DTS CPUFreq experimental permanece separado de los candidatos congelados.
- **CPUFreq:** captura Stock ADB RO guardada en `first-boot/mission-a17-3/stock-cpufreq-capture.txt`. Confirma policies 0–3/4–7, driver `qcom-cpufreq-hw`, siete frecuencias por policy, límites y governors. No hay debugfs ni interfaz LUT segura, así que no se declara coincidencia exacta de índices, clocks, multiplicadores ni voltajes. Falta cotejo físico con el candidato y prueba controlada de `time_in_state` tras revisión/autorización.
- **GPU:** patch `9212` deduplica por GEM/DMA-BUF identity y contabiliza size virtual por PID y global único; patch `9213` corta cierres no emparejados antes de decrementar. PID refs, DMA-BUF refs, mutex y snapshots de cero inspeccionados estáticamente. El global no es RAM residente; runtime/gpuservice pendiente.
- **CI:** GCC [`49467366397`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467366397), Clang [`49467385056`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467385056) y job `devicetree` terminaron PASS sobre `EXPECTED_TREE=a0168f…`. Artifacts locales verificados: GCC `1,268/1,268` y Clang `1,254/1,254` SHA; ambos `.config`, `vmlinux.nm`, `1,236` módulos y DTB experimental separado. El primer artifact Clang `49460721237` omitió `.config` al subir; se corrigió con `include-hidden-files: true` y se revalidó en `49467385056`.
- **Integración OpenAndroid-A23:** handoff de Khaje actualizado con requisitos tracefs/gpuservice, snapshot por PID y cero final, definición global virtual, CPUFreq policy/time_in_state. No se modificó el workspace OpenAndroid.
- **Preparación DUT offline:** initramfs diagnóstico A17-2 reutilizado; 27 ficheros no-init idénticos, `/init` extendido con `cpufreq_info`, carga pinneada CPU0/4 de 1–30 s, control `gpu_mem_total` tracefs y GEM 4/8 KiB con dos DRM files + PRIME import. Solo pseudo-filesystems se montan; UFS/particiones físicas quedan sin montar.
- **Candidato GCC:** BOOT `first-boot/mission-a17-3/private-candidate/boot-a17-3-gcc-cpufreq-experimental-private-linux-6.6.img`, SHA-256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`, tamaño `26,021,888` bytes (BOOT respaldado `100,663,296` bytes). Usa el `Image.gz` del artifact GCC ya verificado y el DTB CPUFreq experimental separado. `unpack_bootimg` + `cmp` kernel/ramdisk/DTB pasó `3/3`; offsets documentados y hashes en `preflight-a17-3-boot/`. Clang queda independiente; no se lanzó CI nuevo ni se recompiló kernel.
- **Gate físico intentado:** teléfono Stock `4.19.157-perf`; `/proc/partitions` informa BOOT `96 MiB` y DTBO `8 MiB`, iguales en tamaño a los respaldos Stock. Último hash live exacto de ambos más GPT es del 2026-12-12; en esta sesión SELinux impidió releer bloques/flags `ro`. Stock tenía `/data`, `metadata`, `cache`, `persist` y `efs` RW.
- **Bloqueo DTBO/DTB:** el DTBO Stock activo más reciente usa `dtbo_idx=1`; Entry 1 coincide en MSM/board IDs con el candidato, pero external-fixup `bolero` no se resuelve: el DTB GCC autorizado no tiene `/__symbols__`; el test `fdtoverlay` falla `FDT_ERR_BADOFFSET`. Al DTB temporal `-@` también le falta nodo/símbolo `bolero` (`FDT_ERR_NOTFOUND`). Preflight `/first-boot/mission-a17-3/preflight-physical/`. No se flasheó/reinició; ADB se desconectó durante el gate. No se ejecutó ninguna prueba A17-3, no se necesitó restauración.
- **Resultado:** flash gate **BLOCKED** y DUT **`DUT-INCOMPLETE`**. La autorización anterior fue para el hash `26f078f4…` condicionada a DTBO compatible; esa condición no se cumplió. Hace falta revisar/crear un DTB compatible, obtener hash nuevo y nueva autorización antes de flashear. Stock `8/8 EXACT MATCH` más reciente es el del 2026-12-12; esta sesión no pudo repetir lectura actual bajo SELinux. Espacio libre `8.8 GiB/74 GiB`.

## Addendum: preflight simplificado con DTBO E3-G de control (2026-12-15)

La incompatibilidad observada era específica del DTBO Stock Entry 1, que requiere `bolero`. A petición del propietario se probó el DTBO E3-G de control previamente validado, sin alterar su artefacto congelado. La Entry 1 extraída del contenedor Android DTBO coincide con el candidato en `compatible` (`samsung,a235m`, `qcom,sm6225`), MSM ID (`0x206/0x10000`) y board ID (`0x10022/0x09`); no contiene fixups externos. `fdtoverlay` la aplica al DTB GCC A17-3 y el resultado es idéntico byte por byte al DTB embebido. **Compatibilidad básica PASS para el par propuesto**; esto no sustituye la comprobación del selector activo en el DUT ni autoriza por sí mismo una escritura.

Par propuesto para autorización expresa: BOOT GCC A17-3 SHA-256 `26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41` y DTBO E3-G control SHA-256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`. Evidencia reproducible: `first-boot/mission-a17-3/preflight-physical/control-dtbo-a17-3/COMPATIBILITY_PREFLIGHT.txt`. No se flasheó ni reinició. El teléfono se desconectó durante una consulta anterior; en la consulta de cierre ADB vuelve a detectar `R58T43LK9LJ` (`SM-A235M`), a reconfirmar al iniciar pruebas. No se ejecutaron pruebas A17-3; veredicto actual `DUT-INCOMPLETE`. El `8/8 EXACT MATCH` vigente sigue siendo la evidencia histórica del 2026-12-12.

## Ejecución física A17-3 — flash GCC y parada segura (2026-12-15)

Con autorización expresa se flashearon únicamente BOOT GCC A17-3 (`26f078f41e859839fccfaa4fdd7a1edd50962a660e77692ae691c21f236c1d41`) y DTBO E3-G de control (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`). PIT confirmó BOOT 24,576 bloques (96 MiB) y DTBO 2,048 bloques (8 MiB). Heimdall confirmó `BOOT upload successful`, `DTBO upload successful` y reinició el DUT.

Después del reinicio, durante más de 30 s ADB no enumeró el SM-A235M, `lsusb` no mostró dispositivo Samsung y no aparecieron `/dev/ttyACM0/1`; por ello no fue posible iniciar la consola diagnóstica. Se detuvieron las pruebas antes de ejecutar cargas de CPU/GPU o regresiones. No se tocaron SUPER ni userdata. Stock tenía montajes `/data`, `/metadata` y `/cache` RW; no se accedió a ellos desde la sesión experimental.

**Estado:** `DUT-INCOMPLETE`; las pruebas A17-3 no empezaron y no se puede concluir si el kernel arrancó. La restauración Stock está pendiente de que el propietario ponga el teléfono en Download Mode. Después se restaurarán solo BOOT/DTBO Stock y se verificará `8/8 EXACT MATCH`; el último `8/8` previo sigue siendo histórico (2026-12-12). Evidencias: `first-boot/mission-a17-3/logs/dut-gcc-e3-g/`.

## Recuperación A17-3 y análisis del fallo (2026-12-15)

Se restauraron BOOT/DTBO Stock tras el candidato GCC A17-3 no exponer ADB/ACM. SM-A235M vuelve a `4.19.157-perf`, `boot_completed=1`, SELinux Enforcing; hashes BOOT, DTBO y GPT `sda`–`sdf`: `8/8 EXACT MATCH`. No se tocaron ABL, SUPER ni userdata. CPUFreq, GPU accounting y regresiones no llegaron a probarse. El análisis estático separa `CPU_FREQ_TIMES`, habilitación DTS de `qcom-cpufreq-hw`, hooks de accounting GEM/DMA-BUF y el nuevo montaje tracefs; no hay logs del kernel candidato para atribuir causa. Ver `docs/A17_3_FAILURE_ISOLATION.md`.

## A17-3-FIX1 — secuencia incremental preparada (2026-12-15)

Tres BOOT GCC se prepararon sin recompilar kernel, con E3-G constante: (1) kernel A17-3 + DTB E8 extraído del BOOT A17-2 físicamente probado + initramfs A17-2 validado, SHA b327c508…; (2) mismo kernel/initramfs y DTB CPUFreq A17-3, SHA b58a1eee…; (3) kernel + DTB CPUFreq + initramfs A17-3, SHA 26f078f4…. La tercera imagen reproduce el candidato que no expuso consola. Los tres paquetes pasaron desempaquetado y cmp exacto 3/3. No se flashearon. Preflight completo: first-boot/mission-a17-3-fix1/PREFLIGHT.md.

La recuperación Stock sigue limitada a BOOT/DTBO y al control 8/8. El initramfs diagnóstico deniega reboot; entre etapas que arranquen se requiere Download Mode físico para aplicar el siguiente BOOT. Se solicita autorización para ejecutar esta secuencia escalonada, detenerse ante la primera falla y restaurar Stock.

## A17-3-FIX1 — resultado físico (2026-12-15)

La etapa 1 (kernel GCC A17-3 + DTB E8 conocido + initramfs A17-2) pasó enumeración y comprobaciones básicas. La etapa 2 cambió solo el DTB al CPUFreq A17-3 y no expuso ADB/ACM tras 28 s; se detuvo la secuencia y no se flasheó etapa 3. Esto aísla la falla al DTB CPUFreq habilitado o su interacción con el kernel. Se restauraron BOOT/DTBO y ADB verificó LineageOS 23.2 GSI arrancado sobre kernel 4.19.157-perf, SELinux Enforcing y hashes exactos de ambos bloques. No se repitió 8/8 ni suites completas. Informe: docs/A17_3_FIX1_REPORT.md.


---

## Actualización Final Misión A17-3 / A17-3-FIX1 — Congelación `a17-3-backports-dut-go` (2026-12-15)

- **GPU Memory Accounting (`6b5b97c2...`, kernel `ecdb577f...`):** **PASS completo** en silicio (`gpu_probe_submit`, `gpu_mem_account_probe` PRIME deduplicado con `G_MSM_BO_WC`, Freedreno ES 3.2 `144` eventos y Turnip Vulkan `20` eventos `0→176128→0`, `0` fallos SMMU).
- **Resolución CPUFreq y aislamiento modular (`=m`) vs integrado (`=y`):**
  - Se demostró mediante `/proc/last_kmsg` que `44b64ff0` (y `26f078f4`/`b58a1eee`) fallaron en ABL (`Error: Dtb overlay failed`) por falta de `/__symbols__` (`DTC_FLAGS="-@"`). Tras recompilar el DTB con `-@` (`628d395e...`, `libufdt 780c3b0f` PASS `+3 870 B`) y aislar `1c16145d...` / Candidato A (`d67dc4b0...`, `=m` sin Dual-ACM) frente a **Candidato B (`42802314...`, `=y` + DTB `-@`)**, este último arrancó Dual-ACM en `23 s` con `deferred: 0` y validó **`14/14` frecuencias Stock** (`policy0` `300000..1900800`, `policy4` `300000..2400000`, `qcom-cpufreq-hw`, `schedutil`) más **`4/4` backports ACK** (`DM_DEFAULT_KEY`, `UID_SYS_STATS`, `TRACE_GPU_MEM`, `CPU_FREQ_TIMES`).
- **Congelación y Handoff:** Candidato B congelado como **`a17-3-backports-dut-go`** (`first-boot/mission-a17-3-backports-dut-go/`, `42802314...`), handoff definitivo para `OpenAndroid-A23` publicado en [`A17_3_OPENANDROID_A23_HANDOFF.md`](A17_3_OPENANDROID_A23_HANDOFF.md), Stock `4.19.157-perf` restaurado.
