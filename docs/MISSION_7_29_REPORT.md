# MISIÓN 7.29 — Integración y Compilación General de Khaje Core A23 (Generación E8) — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm Snapdragon 680 / SM6225 / Khaje)  
**Base del kernel:** Linux `6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`, congelada)  
**Referencia física preservada:** `E7-TI` (`khaje-core/sm6225-6.6-e7`, commit `a7cf92be5`, `60 min` PASS físico en M7.28, `3 710.09 s` uptime, `0` desconexiones/EPROTO, `16/16` TSENS, `6/6` Interconnect)

---

## 1. Veredictos independientes

| Puerta | Veredicto | Fundamento técnico |
|---|---|---|
| **`INTEGRATION-GO`** | **`GO`** | Integración limpia de los 7 subsistemas (Khaje Core/E7-TI, OpenUSB, OpenDisplay D3–D5.1, OpenUFS U0–U4, OpenPower P3, OpenModem, OpenBluetooth) + Interconnect nativo SM6225 Stage I2 (`sm6225.c`) en worktree exclusivo [`linux-6.6-e8`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8) (rama `khaje-core/sm6225-6.6-e8`, commit `8de0bead6`, árbol `1c2a8fcf39058c68fe6432825e68bf7f2a59b7f0`, `36` commits sobre `v6.6.163`, `git diff --check` limpio). `E7-TI` y demás ramas/worktrees permanecen intactos. |
| **`BUILD-GO`** | **`GO` (con diagnósticos `dtbs_check` abiertos y registrados)** | Compilación ARM64 in-tree completa en GitHub Actions ([run `47694863284`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47694863284), `38m46s`): `Image`, `Image.gz`, `vmlinux`, `System.map`, `1 141` módulos `.ko` AArch64 con `vermagic` exacto (`6.6.163-00036-g6583ebc0fce8`), `19 398` símbolos en `Module.symvers`, `0` errores/warnings MODPOST en código propio, `5/5` DTBs con `W=1`, y `8/8` `dt_binding_check` PASS (`0` diagnósticos). `dtbs_check` reportó `28` diagnósticos `from schema` por DTB (vs `27` en baseline `47400816731`), documentados sin ocultación en [`E8_BUILD_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_BUILD_REPORT.md). |
| **`DISPLAY-ENABLE-GO`** | **`NO-GO`** | Código OpenDisplay D3–D5.1 integrado, corregido (desfase IDs `SM6225_DISP_CC_*`, transporte DSI `nt36672c_dsi_transfer`, `DRM_MSM_*=y`) y compilado in-tree (`dispcc-sm6225.ko`, `msm.ko`, `panel-novatek-nt36672c-pm6585jb3.ko`, `s2dps01a01.ko`) preservando los 396 registros CSO PM6585JB3, pero persisten bloqueos vinculantes de hardware (ownership del power-domain externo de MDSS, máscaras compartidas DPU 6.10/VBIF/IRQ, transición continuous-splash→DRM, bus I²C 35 vs `i2c2`, temporización 60 Hz). **No se generan `E8-D` ni `E8-DU`.** |
| **`UFS-ENABLE-GO`** | **`CONDITIONAL-GO` (solo probe de lectura controlada)** | OpenUFS U0–U4 + Interconnect nativo SM6225 Stage I2 (`MASTER_UFS_MEM=167`, `SLAVE_UFS_MEM_CFG=262`, `slv_bimc_snoc bw=8`, `ap_owned=false`) compilados built-in (`SCSI`, `BLK_DEV_SD`, `SCSI_UFSHCD`, `SCSI_UFSHCD_PLATFORM`, `SCSI_UFS_QCOM`, `PHY_QCOM_QMP_UFS`, `INTERCONNECT_QCOM_SM6225`), con ICE/crypto deshabilitados y sin `iommus` no verificado (coincidiendo con FDT stock). Candidato `E8-U` validado offline (`4/4` motores `libufdt` PASS) con initramfs E6 de solo lectura (sin escrituras, formateo, discard ni montajes). Condicionado a observación en vivo de DMA/SMMU y autorización física explícita. |
| **`PHYSICAL-TEST-GO`** | **`NO-GO` (pendiente de autorización explícita)** | `E8-BASE` y `E8-U` están listos offline (`4/4` motores `libufdt` PASS contra DTBO `E3-G`, `+3 870 B` slack, `0` solapamientos `reserved-memory`, TLMM `<14 4>` preservado). Misión 7.29 no autoriza flasheo, reinicio ni pruebas físicas sin aprobación explícita posterior. |

---

## 2. Identidad reproducible y entregables

- **Worktree kernel exclusivo:** [`/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8)
  - Rama: `khaje-core/sm6225-6.6-e8`
  - HEAD local: `8de0bead646af7250716d3c17cee1d88b8fcb740` (`36` commits sobre `v6.6.163`)
  - Tree SHA: `1c2a8fcf39058c68fe6432825e68bf7f2a59b7f0` (idéntico bit-a-bit al árbol reconstruido en GitHub Actions)
- **Worktree CI exclusivo:** [`/mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8)
  - Rama remota: `ci/a235m-e8-mission-7.29` en `denissierra-dev/reimagined-engine`
  - Commit CI: `aa903cbaf598ff8025f39f33dfd31adfe52468cc`
  - Run GitHub Actions: [`47694863284`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47694863284) (`build`: `success` `38m46s`, `devicetree`: `success` `3m55s`)
- **Artefactos CI descargados:** [`ci-artifacts/`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/ci-artifacts/) y [`schema-logs/`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/schema-logs/)
- **Candidatos experimentales validados offline:**
  - `E8-BASE`: [`boot-e8-base-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-base-linux-6.6.img) (`14 966 784 B`, SHA256 `c93080212e03dfed962ad017600fb26863dbfafc6b9d1c71b5335b6425f9add3`)
  - `E8-U`: [`boot-e8-u-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-u-linux-6.6.img) (`14 966 784 B`, SHA256 `66981a0ed9534fec98b002dc59cf5ec98d81d3dc52390c079cf27eda4ce3c824`)
  - DTBO compartido (`E3-G`): [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/dtbo-control-e3-g.img) (`4 096 B`, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`)
  - `E8-D` y `E8-DU`: **no generados** por bloqueos críticos abiertos en OpenDisplay (`DISPLAY-ENABLE-GO: NO-GO`).

---

## 3. Índice de informes obligatorios de Misión 7.29

1. [`MISSION_7_29_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/MISSION_7_29_REPORT.md) — Informe maestro y veredictos independientes.
2. [`E8_INTEGRATION_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_INTEGRATION_REPORT.md) — Inventario, resolución de conflictos, SM6225 Stage I2 Interconnect y trazabilidad de los 36 commits.
3. [`E8_BUILD_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_BUILD_REPORT.md) — Compilación ARM64 completa in-tree en GitHub Actions, MODPOST, módulos, símbolos, `dt_binding_check`, `dtbs_check` y comparación con `47400816731` / `E7-TI`.
4. [`E8_BOOT_READINESS_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_BOOT_READINESS_REPORT.md) — Empaquetado ABL v2, validación 4 motores `libufdt` contra DTBO `E3-G`, auditoría DTB y plan de recuperación.
5. [`E8_DEPENDENCY_MATRIX.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_DEPENDENCY_MATRIX.md) — Matriz completa de 5 niveles (Integrado / Compilado / Habilitado / Inicializado / Validado) y procedencia de recursos críticos.
6. [`E8_KNOWN_LIMITATIONS.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/E8_KNOWN_LIMITATIONS.md) — Bloqueos pendientes por subsistema y evidencia física requerida.
7. [`MISSION_7_29_SHA256SUMS.txt`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/MISSION_7_29_SHA256SUMS.txt) — Manifiesto criptográfico de artefactos, candidatos y reportes.
