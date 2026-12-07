# SHARED_REGULATOR_AUDIT — Coexistencia de Reguladores y PHY (`E8-DU-STABLE`)

- **Fecha:** 2026-12-06
- **Candidato auditado:** `E8-DU-STABLE` (`Linux 6.6.163-00050-gaf82a779478f`, DTB derivado de `DIAG7` + nodos UFS de `E8-U5-RO`)
- **Referencias primarias:**
  - Linux `6.6.163` local: `drivers/regulator/core.c`, `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c`, `drivers/ufs/host/ufs-qcom.c`, `drivers/gpu/drm/msm/dsi/dsi_cfg.c`, `drivers/gpu/drm/msm/dsi/phy/dsi_phy_7nm.c`, `drivers/phy/qualcomm/phy-qcom-snps-femto-v2.c`
  - Documentación oficial Linux 6.6: [UFS](https://docs.kernel.org/6.6/scsi/ufs.html), [Runtime PM](https://docs.kernel.org/6.6/power/runtime_pm.html), [DRM/KMS](https://docs.kernel.org/6.6/gpu/drm-kms.html)
  - Evidencia física medida en hardware (`SM-A235M`, `R58T43LK9LJ`): `DIAG7` `P2_REGULATORS` y `E8-U5-RO` (`734.91 s`)

---

## 1. Mapa completo de reguladores compartidos (`L4A`, `L18A`) y exclusivos

| Regulador RPM (`pm6125`) | Rango DTB (`DIAG7` / `E8-DU-STABLE`) | Voltaje medido en `DIAG7` | Consumidores activos en `E8-DU-STABLE` | Propiedad DTS | `use` en `DIAG7` | `use` esperado en `E8-DU-STABLE` |
|---|---|---|---|---|---|---|
| **`vreg_l4a` (`l4`)** | `880 mV – 1048 mV` (`0xd6d80 – 0x100590`) | **`880 mV`** | 1. `usb_hsphy` (`phy@1613000`)<br>2. `ufs_mem_phy` (`phy@4807000`)<br>3. `mdss_dsi0_phy` (`phy@5e94400`, ver nota §2) | `vdda-pll-supply`<br>`vdda-phy-supply`<br>`vdds-supply` | `1` (`usb_hsphy`) | **`2`** (`usb_hsphy` + `ufs_mem_phy`) |
| **`vreg_l18a` (`l18`)** | `1104 mV – 1296 mV` (`0x10c8e0 – 0x13d620`) | **`1104 mV`** | 1. `mdss_dsi0` (`dsi@5e94000`)<br>2. `ufs_mem_phy` (`phy@4807000`) | `vdda-supply`<br>`vdda-pll-supply` | `1` (`mdss_dsi0`) | **`2`** (`mdss_dsi0` + `ufs_mem_phy`) |
| `vreg_l11a` (`l11`) | `1704 mV – 1944 mV` (`0x19f0a0 – 0x1dc130`) | `1704 mV` (`use=0`) | Exclusivo: `ufs_mem_hc` (`ufs@4804000`) | `vccq2-supply` | `0` | **`1`** |
| `vreg_l24a` (`l24`) | `2704 mV – 3544 mV` (`0x2932e0 – 0x3613c0`) | `2704 mV` (`use=0`) | Exclusivo: `ufs_mem_hc` (`ufs@4804000`) | `vcc-supply` | `0` | **`1`** |
| `lcd_vddi` / `lcd_vsp` / `lcd_vsn` | `regulator-fixed` (GPIOs `0x2f`, `0x30`, `0x31`) | Activos (`use=1`) | Exclusivos: `panel0` (`NT36672C`) | `vddi/vsp/vsn-supply` | `1` c/u | **`1` c/u** |

---

## 2. Hallazgo clave verificado en código fuente de Linux `6.6.163`

1. **`vreg_l4a` (`0.88 V`):**
   - `usb_hsphy` (`phy-qcom-snps-femto-v2.c:82`): consume `vdda-pll` (`regulator_bulk_enable` / `disable` en `power_on` / `power_off`), mantenido activo de forma continua mientras Dual-ACM está conectado (`use=1` confirmado físicamente en `DIAG7`).
   - `ufs_mem_phy` (`phy-qcom-qmp-ufs.c:875`): consume `vdda-phy` (`qmp_phy_vreg_l[] = { "vdda-phy", "vdda-pll" }`) sin fijar voltaje propio ni `load_uA` conflictivo (respeta la ventana RPM `880–1048 mV`).
   - `mdss_dsi0_phy` (`dsi_phy_7nm.c:1175-1193`, `dsi_phy_7nm_6375_cfgs`): aunque el DTS declara `vdds-supply = <&vreg_l4a>` conforme al hardware y bindings, la configuración `dsi_phy_7nm_6375_cfgs` tiene `.num_regulators = 0` en Linux `6.6.163` (no solicita ni apaga `vreg_l4a`).
   - **Resultado:** `vreg_l4a` no sufre ningún conflicto de voltaje, carga ni apagado prematuro.

2. **`vreg_l18a` (`1.2 V` nominal / `1104–1296 mV` ventana RPM):**
   - `mdss_dsi0` (`dsi_cfg.c:194`, `sc7280_dsi_regulators` usado por DSI 6G v2.5.0): solicita `vdda` con `init_load_uA = 8350` (`8.35 mA`), sin `regulator_set_voltage()`.
   - `ufs_mem_phy` (`phy-qcom-qmp-ufs.c:875`): solicita `vdda-pll` vía `regulator_bulk_enable()`, sin `regulator_set_voltage()`.
   - **Arbitraje de `drivers/regulator/core.c`:** el core de reguladores mantiene un contador atómico `rdev->use_count` protegido por `regulator_lock()`. Mientras `mdss_dsi0` mantenga la pantalla activa (`use_count >= 1`) o `ufs_mem_phy` permanezca encendido, ningún consumidor puede cortar físicamente `vreg_l18a`.

---

## 3. Balance de referencias de reguladores y PHY en Runtime PM / Hibern8

- **Hecho demostrado físicamente (`E8-U5-RO`, Parche `0041`, `42ea7f40d`):**
  En `drivers/ufs/host/ufs-qcom.c`, `ufs_qcom_setup_clocks()` **NO** invoca `phy_power_off(phy)` cuando el enlace entra en `UIC_LINK_HIBERN8_STATE` durante `CLK_GATING` / `HIBERN8_WITH_CLK_GATING` (`rpm_lvl = 3`, `auto_hibern8 = 150 ms`). Solo invoca `phy_power_off()` en `UIC_LINK_OFF_STATE` (suspend profundo), balanceado 1:1 con `ufs_qcom_suspend()`.
- **Consecuencia para la coexistencia Display + UFS:**
  1. Durante operación normal con `auto_hibern8` (`94.6 %` del tiempo en `E8-U5-RO`), `ufs_mem_phy` **no** ejecuta `qmp_ufs_disable()`, no dispara `SW_RESET`, y no realiza transiciones repetidas `regulator_disable()` / `regulator_enable()` sobre `vreg_l4a` ni `vreg_l18a`.
  2. Incluso en una transición de suspend profundo (`UIC_LINK_OFF_STATE`), `regulator_bulk_disable()` solo decrementa `use_count` (`2 → 1`) sobre `vreg_l4a` y `vreg_l18a`, dejando intacta la alimentación física de `usb_hsphy` y `mdss_dsi0`.
  3. **Invariante de seguridad:** `vcc` (`vreg_l24a`) y `vccq2` (`vreg_l11a`) son exclusivos de UFS; `lcd_vddi/vsp/vsn` son exclusivos del panel `NT36672C`. No existe ningún riel compartido entre el panel LCD (`S2DPS01A01`/`NT36672C`) y la memoria flash UFS.

---

## 4. Distinción Hechos Demostrados vs Hipótesis

- **Demostrado físicamente:** `l4` (`880 mV`, `use=1`) y `l18` (`1104 mV`, `use=1`) estables en `DIAG7` durante `120 s` a 90 Hz; `ufs_mem_phy` + Parche `0041` estable durante `734.91 s` con `695.44 s` en Hibern8 y `0` errores UIC en `E8-U5-RO`.
- **Hipótesis a validar físicamente en `E8-DU-STABLE` (Etapas C2, C5, C7, C8, C9–C10):** que la suma simultánea de corriente y ruido transitorio sobre `vreg_l4a` (`usb_hsphy` + `ufs_mem_phy`) y `vreg_l18a` (`mdss_dsi0` + `ufs_mem_phy`) bajo lecturas UFS + vídeo 90 Hz + barrido de brillo mantenga `0` errores DSI FIFO, `0` errores UIC y `use_count` balanceado (`l4=2`, `l18=2`, `l11=1`, `l24=1`).

**Veredicto de auditoría de reguladores:** **`SHARED-REGULATOR-AUDIT = PASS (OFFLINE)`**
