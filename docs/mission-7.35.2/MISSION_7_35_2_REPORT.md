# MISIÓN 7.35.2 — OpenUFS Hibern8/UIC Root Cause & Stabilization (Informe Maestro)

- **Fecha:** 2026-12-06
- **Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje)
- **Baseline preservado:** `E8-U4-RO` (`6.6.163-00040-g63ab7e50eab6`, Misión 7.35.1, commit `8ae2292`)
- **Candidato estabilizado generado:** `E8-U5-RO` (`6.6.163-00041-g660740a487d2`, CI run `47720357934`)

---

## 1. Resumen ejecutivo

1. **Causa raíz demostrada (H2/H7):** En Misión 7.35.1 (`720.54 s`), los `13` ciclos de error UIC `saved_err=0x4 saved_uic_err=0x42`, `hibern8 exit failed -110`, `pa_err=84`, `dl_err=70`, `host_reset=26` y `hibern8_exit_cnt=1` (0 salidas limpias de Hibern8 tras el probe) fueron causados por la llamada incondicional a `phy_power_off(phy)` dentro de `ufs_qcom_setup_clocks()` (`drivers/ufs/host/ufs-qcom.c`) durante clock-gating en estado `UIC_LINK_HIBERN8_STATE`. Al estar `.power_off = qmp_ufs_disable` en `phy-qcom-qmp-ufs.c`, cada ciclo de clock-gating (`150 ms`) ejecutaba `SW_RESET`, cortaba `vdda-phy`/`vdda-pll` y al despertar afirmaba `qmp->ufs_reset`, destruyendo el estado eléctrico del enlace en Hibern8.
2. **Corrección mínima de una sola variable:** Parche `0041` (`42ea7f40dd097ca142382246f13650626c2c9464`) en `drivers/ufs/host/ufs-qcom.c` (`+36 / -22` líneas) restringe `phy_power_off()` / `phy_power_on()` al estado `UIC_LINK_OFF_STATE` y lo balancea en `ufs_qcom_suspend()`, preservando `UFSHCD_CAP_CLK_GATING`, `UFSHCD_CAP_HIBERN8_WITH_CLK_GATING`, `UFSHCD_CAP_RPM_AUTOSUSPEND`, SMMU (`SID 0x100`), Interconnect SM6225, DTB, DTBO `E3-G` e initramfs `E6-UFS-RO`.
3. **Compilación y validación en host:** GitHub Actions run `47720357934` (`build` + `devicetree`) finalizó `success` (`6.6.163-00041-g660740a487d2`, `1 141` módulos, `5/5` DTBs idénticos byte a byte a `E8-U4`, `8/8` `dt_binding_check`, `4/4` `dtbs_check`). `boot-e8-u5-ro-linux-6.6.img` fue empaquetado, verificado por `unpack_bootimg` + `cmp` y validado con `fdtoverlay` + `libufdt` A12 + A15 (`rc=0`).
4. **Transparencia de protocolo:** Se documenta formalmente en `OPENUFS_STABILIZATION_TEST_PLAN.md` la desviación de protocolo ocurrida en M7.35.1 (continuar hasta 12 min pese a `saved_uic_err=0x42` recurrente) y se añade un umbral estricto de aborto UIC / `host_reset` + monitoreo continuo de TSENS para la futura prueba física de `E8-U5-RO`.
5. **Seguridad y preservación:** No se realizó ningún flasheo, reinicio, escritura a UFS ni inicio de OpenDisplay. Todos los candidatos anteriores y respaldos Stock `4.19.157` permanecen intactos.

---

## 2. Candidatos exactos preparados para futura validación física (NO flasheados)

Directorio: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35.2/candidates/`

| Archivo | SHA-256 | Estado respecto a `E8-U4-RO` |
|---|---|---|
| `boot-e8-u5-ro-linux-6.6.img` | `28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a` | Nuevo (`Image.gz` con parche `0041`) |
| `dtbo-control-e3-g.img` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | **Idéntico byte a byte** |
| `initramfs-e6-ufs-ro.cpio.gz` | `05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e` | **Idéntico byte a byte** |
| `sm6225-samsung-a235m-e8-u4-symbols.dtb` | `7e9f0e20faabeda4121fa14194364dd6da9f84c0a0273261f69c644394fa5ad2` | **Idéntico byte a byte** |

---

## 3. Veredictos independientes (5/5)

| Veredicto | Estado | Justificación |
|---|---|---|
| **`ROOT-CAUSE-GO`** | **GO** | Causa raíz H2/H7 demostrada con convergencia total entre logs M7.35.1 (`hibern8_exit_cnt=1`, `-110`, `pa_err=84`, `dl_err=70`, `host_reset=26`), captura Stock `4.19.157` y código fuente de `ufs-qcom.c` + `phy-qcom-qmp-ufs.c`. |
| **`FIX-GO`** | **GO** | Parche `0041` mínimo de una sola variable en `ufs-qcom.c`, sin modificar DTB/DTBO/PHY/SMMU/Interconnect y preservando todas las capacidades de energía. |
| **`BUILD-GO`** | **GO** | CI run `47720357934` `success` (`6.6.163-00041-g660740a487d2`, `1 141` módulos, `5/5` DTBs idénticos, `8/8` bindings, `4/4` `dtbs_check`), `boot-e8-u5-ro-linux-6.6.img` validado con `unpack_bootimg` + `fdtoverlay` + `libufdt` A12/A15. |
| **`PHYSICAL-TEST-GO`** | **GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)** | Candidato `E8-U5-RO` y plan estricto con monitoreo TSENS continuo listos; no se ejecuta sin autorización explícita del usuario. |
| **`OPENUFS-STABLE-GO`** | **NOT VERIFIED (PENDIENTE VALIDACIÓN FÍSICA DE `E8-U5-RO`)** | No puede declararse `GO` hasta verificar físicamente en el SM-A235M que `E8-U5-RO` logra `0` `saved_uic_err=0x42`, `0` `host_reset` y `hibern8_exit_cnt > 1` durante 12 minutos continuos. |

---

## 4. Entregables de Misión 7.35.2 (8/8)

1. `MISSION_7_35_2_REPORT.md`
2. `UFS_HIBERN8_ROOT_CAUSE_REPORT.md`
3. `UFS_POWER_TRANSITION_COMPARISON_419_66.md`
4. `UFS_PHY_TIMING_AUDIT.md`
5. `UFS_HIBERN8_HYPOTHESIS_MATRIX.md`
6. `OPENUFS_STABILIZATION_REPORT.md`
7. `OPENUFS_STABILIZATION_TEST_PLAN.md`
8. `MISSION_7_35_2_SHA256SUMS.txt`
