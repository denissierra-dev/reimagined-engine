# Auditoría de PHY QMP UFS v4 y Temporizaciones — Misión 7.35.2

- **Archivo auditado:** `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c` (Linux `6.6.163`, `worktrees/linux-6.6-e8`)
- **Configuración activa:** `sm6225_ufsphy_cfg` (`compatible = "qcom,sm6225-qmp-ufs-phy"`)
- **Objetivo:** Verificar si las tablas QMP v4 o temporizaciones del PHY contribuyen al fallo `saved_uic_err=0x42`, o si el problema reside exclusivamente en la invocación de `qmp_ufs_disable()` / `qmp_ufs_enable()` durante Hibern8.

---

## 1. Tablas de inicialización `sm6225_ufsphy_cfg`

En `drivers/phy/qualcomm/phy-qcom-qmp-ufs.c`:
- **TX (`sm6225_ufsphy_tx`, líneas 496–503):** 6 registros (`PWM_GEAR_1..4_DIVIDER_BAND0_1`, `LANE_MODE_1 = 0x35`, `TRAN_DRVR_EMP_EN = 0x0c`).
- **RX (`sm6225_ufsphy_rx`, líneas 505–540):** 35 registros de `SIGDET`, `UCDR`, `RX_TERM_BW`, `EQU_ADAPTOR`, `IDAC` y modos `RX_MODE_00/01/10`.
- **PCS (`sm6225_ufsphy_pcs`, líneas 542–558):** 14 registros con el orden exacto de la tabla QMP v4 de SM-A235M 4.19:
  - `QPHY_V4_PCS_UFS_RX_MIN_HIBERN8_TIME = 0xff` (margen máximo de tiempo mínimo de Hibern8 en PCS)
  - `QPHY_V4_PCS_UFS_TIMER_20US_CORECLK_STEPS_MSB = 0x16`, `LSB = 0xd8` (`0x16d8 = 5848` pasos para `20 µs`)
  - `QPHY_V4_PCS_UFS_TX_HSGEAR_CAPABILITY = 0x03`, `RX_HSGEAR_CAPABILITY = 0x03`
  - `QPHY_V4_PCS_UFS_MULTI_LANE_CTRL1 = 0x02` (2 lanes)

### Resultado de auditoría de tablas
- Durante el enlace activo (probe inicial y `Pass 2` / `Pass 3` de las `216/216` lecturas SHA-256 en M7.35.1), el enlace operó a `166–281 µs` por lectura de `24 576 B` con **cero errores** de señalización ni corrupción de datos.
- Esto demuestra que las tablas `sm6225_ufsphy_tx/rx/pcs` son eléctricamente sanas para entrenamiento y transferencia de datos.

---

## 2. Auditoría crítica de `qcom_qmp_ufs_phy_ops` (líneas 1364–1506)

A diferencia del driver downstream QCOM 4.19 (que separa el gating ligero de relojes/retención del apagado completo del PHY), en Linux `6.6.163` el driver upstream `phy-qcom-qmp-ufs.c` combina `init` + `power_on` en `.power_on` y `power_off` + `exit` en `.power_off`:

```c
static const struct phy_ops qcom_qmp_ufs_phy_ops = {
    .power_on  = qmp_ufs_enable,   /* qmp_ufs_init() + qmp_ufs_power_on() */
    .power_off = qmp_ufs_disable,  /* qmp_ufs_power_off() + qmp_ufs_exit() */
    .set_mode  = qmp_ufs_set_mode,
    .owner     = THIS_MODULE,
};
```

### Qué ejecuta cada llamada sobre el hardware QMP v4:
1. **`qmp_ufs_disable()` (`phy-qcom-qmp-ufs.c:1481-1489`):**
   - `qmp_ufs_power_off()` (línea 1438): escribe `SW_RESET`, detiene `SERDES_START` y `SW_PWRDN`.
   - `qmp_ufs_exit()` (línea 1457): deshabilita todos los relojes del PHY y desactiva reguladores `vdda-phy` y `vdda-pll`.
2. **`qmp_ufs_enable()` (`phy-qcom-qmp-ufs.c:1466-1479`):**
   - `qmp_ufs_init()` (línea 1364): reactiva reguladores y relojes y ejecuta **`reset_control_assert(qmp->ufs_reset)`** (línea 1393).
   - `qmp_ufs_power_on()` (línea 1405): reescribe todas las tablas SerDes/TX/RX/PCS desde cero (`qmp_ufs_init_registers`) y espera `PCS_READY_STATUS`.

### Impacto temporal y eléctrico
- Llamar a `phy_power_off()` / `phy_power_on()` mientras el enlace UniPro está en `UIC_LINK_HIBERN8_STATE` **destruye el estado eléctrico del PHY y afirma `ufs_reset`**, violando el contrato de Hibern8 del protocolo MIPI M-PHY / UniPro.
- Por ello, `ufshcd_uic_hibern8_exit()` siempre recibía `pa_err = 0x80000010` y expiraba tras timeout (`-110`), sin importar qué valores de `RX_MIN_HIBERN8_TIME` estuvieran en la tabla PCS.

---

## 3. Conclusión de la auditoría PHY

- **Tablas QMP v4 SM6225:** Sanas; **no requieren modificación** en esta misión.
- **Defecto demostrado:** Invocación impropia de `phy_power_off()` / `phy_power_on()` en `ufs_qcom_setup_clocks()` durante `UIC_LINK_HIBERN8_STATE`.
- **Decisión de ingeniería:** Mantener intacto `phy-qcom-qmp-ufs.c` y corregir únicamente el guardián de estado de enlace en `drivers/ufs/host/ufs-qcom.c` (principio de mínima intervención de una sola variable).
