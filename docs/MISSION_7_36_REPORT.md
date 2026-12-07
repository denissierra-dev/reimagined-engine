# MISIÓN 7.36 — Integración de OpenDisplay-A23 sobre `E8-U5-RO` (Informe Maestro)

- **Fecha:** 2026-12-06
- **Baseline congelado preservado:** `E8-U5-RO` (`6.6.163-00041-g660740a487d2`, commit `8fbec82`, `OPENUFS-STABLE-GO = GO`)
- **Kernel integrado:** `6.6.163-00045-g4e1d0d8663f9` (`45` parches, CI run `47727170811`, `build` + `devicetree` = `success`)

---

## 1. Resumen ejecutivo

La auditoría D1–D6 contrastada contra `backup-live-2026-12-04/running.dts` y el dispositivo vivo (`4.19.157-perf` vía KernelSU de solo lectura) identificó y resolvió **5 defectos bloqueantes reales** mediante 4 commits independientes (`0042`–`0045`):

1. **D1 (`0042`):** Añadido `mdss_gdsc` en offset `0x1004` (`reg = <0x5f01004 0x04>` en `running.dts`, distinto de SM6115 `0x3000`) en `dispcc-sm6225.c` y `power-domains = <&dispcc SM6225_MDSS_GDSC>` en `sm6225.dtsi`.
2. **D3 (`0043`):** Corregido `.qseed_type = DPU_SSPP_SCALER_QSEED3LITE` en `dpu_6_10_sm6225.h` (100 % de offsets verificados 1:1 contra `running.dts`).
3. **D4 (`0044`):** Corregidos en `panel-novatek-nt36672c-pm6585jb3.c` la discrepancia de nombres de reguladores (`lcd_vddi/vsp/vsn` → `vddi/vsp/vsn`) y el recorte de espacios iniciales antes de `W 0x11` (evitando `-EINVAL` garantizado en `nt36672c_prepare()`); se mantiene exclusivamente el modo nativo **90 Hz** (`1080x2408@90Hz`, DSC 1.1 `540x8` 8bpp, 60 Hz deshabilitado).
4. **D2 + D5 + D6 (`0045`):**
   - Demostrado físicamente en `4.19.157` que `i2c-35` (`35-0066`) == **`&i2c2` (`4a88000.i2c`, `gpio6`/`gpio7`, `qup2`)**.
   - Cableados `vdda-supply = <&vreg_l18a>` (DSI0) y `vdds-supply = <&vreg_l4a>` (DSI PHY0, compartidos por refcount con UFS PHY), `enable-active-high` + `regulator-boot-on` en `lcd_vddi/vsp/vsn` (`tlmm 47/48/49`), `interconnects` MDSS (`mdp0-mem`, `cpu-cfg`), SMMU activo (`0x420/0x421`), `cont_splash_memory@5c000000` (`no-map`), `SIMPLEDRM`/`FB_SIMPLE` deshabilitados, GPU `&gpu` deshabilitada, drivers OpenDisplay promovidos a `=y`, y candidatos DTS **`E8-D`** y **`E8-DU`**.

---

## 2. Veredictos independientes (7/7 — diferenciando estático, offline y físico)

| Veredicto | Estado | Alcance de validación |
|---|---|---|
| **`DISPLAY-INTEGRATION-GO`** | **GO (ESTÁTICO / OFFLINE)** | D1–D6 auditados y resueltos en 4 commits independientes; `8/8` bindings y `6/6` `dtbs_check` `rc=0` sin diagnósticos nuevos. |
| **`DISPLAY-POWER-GO`** | **GO (ESTÁTICO / OFFLINE)** | `mdss_gdsc` (`0x1004`), `vreg_l18a`/`vreg_l4a` y `lcd_vddi/vsp/vsn` (`enable-active-high`, `regulator-boot-on`) confirmados contra `running.dts`; convivencia con OpenUFS analizada; verificación física pendiente. |
| **`DPU-CATALOG-GO`** | **GO (ESTÁTICO)** | 100 % de offsets DPU `6.10.0`, `QSEED3LITE`, UBWC (`sm6115_data`) e IRQs verificados 1:1 contra `running.dts`. |
| **`PANEL-90HZ-GO`** | **GO (ESTÁTICO / OFFLINE)** | Panel `CSO_4bf240` (`NT36672C_PM6585JB3`) confirmado en hardware vivo, temporizaciones 90 Hz + DSC 1.1 exactas, 2 bugs bloqueantes corregidos, 60 Hz deshabilitado; encendido físico pendiente. |
| **`BUILD-GO`** | **GO (CI + OFFLINE)** | CI `47727170811` `success` (`6.6.163-00045-g4e1d0d8663f9`, `1 130` módulos, `19 398` símbolos, `7` DTBs), `E8-D` (`6a438032...`) y `E8-DU` (`0a6e7461...`) validados con `unpack_bootimg` + `fdtoverlay` + `libufdt` A12/A15. |
| **`OPENUFS-REGRESSION-GO`** | **GO (ESTÁTICO) / NOT VERIFIED (FÍSICO EN `E8-DU`)** | Parche `0041` intacto en `vmlinux`, DTB `E8-U` sin regresiones de esquema; convivencia física en `vreg_l4a`/`vreg_l18a` pendiente de prueba en `E8-DU`. |
| **`DISPLAY-PHYSICAL-TEST-GO`** | **GO (CONDICIONADO A AUTORIZACIÓN EXPRESA)** | Candidatos `E8-D` (primero) y `E8-DU` (segundo) listos; **no se ha flasheado ni reiniciado el dispositivo.** |

---

## 3. Entregables de Misión 7.36 (10/10)

1. `MISSION_7_36_REPORT.md`
2. `OPENDISPLAY_DEPENDENCY_MATRIX.md`
3. `SM6225_DISPCC_VALIDATION_REPORT.md`
4. `DPU_6_10_HARDWARE_AUDIT.md`
5. `MIPI_DSI_PANEL_90HZ_REPORT.md`
6. `BACKLIGHT_POWER_VALIDATION_REPORT.md`
7. `DRM_SPLASH_HANDOFF_REPORT.md`
8. `OPENDISPLAY_BUILD_REPORT.md`
9. `OPENDISPLAY_BOOT_READINESS_REPORT.md`
10. `MISSION_7_36_SHA256SUMS.txt`
