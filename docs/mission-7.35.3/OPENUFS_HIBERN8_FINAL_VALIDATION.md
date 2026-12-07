# OpenUFS Hibern8 Final Validation — Misión 7.35.3 (`E8-U5-RO`)

- **Kernel:** `6.6.163-00041-g660740a487d2` (con parche `0041` en `drivers/ufs/host/ufs-qcom.c`)
- **Duración total:** `734.91 s` (`12 min 15 s`)
- **Configuración activa verificada en sysfs (`/sys/bus/platform/devices/4804000.ufs/`):**
  - `rpm_lvl = 3`
  - `rpm_target_link_state = HIBERN8`
  - `clkgate_enable = 1`
  - `clkgate_delay_ms = 150`
  - `auto_hibern8 = 150000` (`150 ms`)

---

## 1. Demostración directa de transiciones Hibern8 / Runtime PM reales

En cada tick periódico de S2 y S3 (tras `~57 s` de inactividad entre barridos `ufs_ro_verify`), se leyó el estado de energía **inmediatamente antes** de despertar el enlace:

| Tick | `runtime_status` (pre-lectura) | `runtime_suspended_time` (`ms`) | `runtime_active_time` (`ms`) | `ufs_ro_verify` | Errores UIC / `host_reset` |
|---|---|---:|---:|---|---:|
| `S2_45s` | *(colisión MM en boot)* | `41 562` | `5 651` | `passed=6/6` | `0` |
| `S2_90s` | **`suspended`** | `84 143` | `8 042` | `passed=6/6` | `0` |
| `S2_115s` | **`suspended`** | `106 506` | `10 761` | `passed=6/6` | `0` |
| `S3_180s` | **`suspended`** | `168 739` | `13 532` | `passed=6/6` | `0` |
| `S3_240s` | **`suspended`** | `226 088` | `16 203` | `passed=6/6` | `0` |
| `S3_300s` | **`suspended`** | `283 367` | `18 887` | `passed=6/6` | `0` |
| `S3_360s` | **`suspended`** | `340 778` | `21 560` | `passed=6/6` | `0` |
| `S3_420s` | **`suspended`** | `398 209` | `24 126` | `passed=6/6` | `0` |
| `S3_480s` | **`suspended`** | `455 585` | *(crecimiento lineal)* | `passed=6/6` | `0` |
| **Final (`734.91 s`)** | **`suspended`** | **`695 439`** (`94.6 %` del uptime) | **`40 019`** (`5.4 %` del uptime) | **`14/14` ciclos** | **`0`** |

### Interpretación física
1. El controlador `4804000.ufs` pasó **`695.44 s` de `734.91 s` (`94.6 %`)** en estado `suspended` con `rpm_target_link_state = HIBERN8`, entrando y saliendo limpiamente en los `14` ciclos completos de verificación.
2. En todo el `dmesg` de `734.91 s` (`1 949` líneas, `E8_U5_RO_KERNEL_BOOT.log`) y en el stream `ACM0` (`97 602 B`), la cuenta de:
   - `ufshcd_check_errors`: **0**
   - `saved_uic_err`: **0**
   - `hibern8 exit failed`: **0**
   - `pa_err` / `dl_err`: **0**
   - `host_reset` / `dev_reset`: **0**
   - `auto_hibern8_err` / `fatal_err`: **0**

---

## 2. Conclusión

El parche `0041` (`42ea7f40d`) resuelve al `100 %` la causa raíz demostrada en Misión 7.35.2: al no invocar `phy_power_off(phy)` (`qmp_ufs_disable`) durante `UIC_LINK_HIBERN8_STATE`, el enlace UniPro + QMP UFS PHY v4 entra y sale de Hibern8 limpiamente sin errores UIC ni resets del host.
