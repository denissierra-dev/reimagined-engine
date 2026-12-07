# OpenUFS Extended Stability Report (`734.91 s`) — Misión 7.35.3 (`E8-U5-RO`)

- **Duración continua:** `734.91 s` (`12 min 15 s`, `uptime : 734.91 5844.17`, `loadavg: 0.08 0.07 0.02`)
- **Estado de ejecución:** `0` abortos, `0` desconexiones USB Dual-ACM (`acm0 = 97 602 B`, `acm1 = 93 868 B`, `final_snap = 144 638 B`)

---

## 1. Estabilidad de almacenamiento y subsistemas

| Subsistema / Indicador | Resultado en `734.91 s` |
|---|---|
| Ciclos `ufs_ro_verify` (`passed=6/6`) | **`14/14` (`252/252` lecturas SHA-256 `MATCH`)** |
| Errores UIC / PA / DL / `hibern8 exit failed` | **`0`** |
| `host_reset` / `dev_reset` | **`0`** |
| Fallos SMMU (`c600000.iommu`, SID `0x100`) / DMA | **`0`** |
| Errores Interconnect (`qnoc-sm6225`) / RPM-SMD | **`0`** |
| Oops / Kernel panic / Watchdog / NULL deref | **`0`** |
| Protección solo lectura (`sysfs_ro=1`, `BLKROGET=1`) | **`6/6` LUNs protegidas (`0` escrituras)** |
| Verificación post-restauración GPT en `4.19.157` | **`6/6` regiones GPT idénticas bit-a-bit** |

---

## 2. Perfil térmico TSENS continuo (16 zonas)

Se capturaron **`226` muestras TSENS** a lo largo de los `734.91 s`:
- **Mínima:** `30.8 °C`
- **Promedio:** **`32.71 °C`**
- **Máxima:** **`35.9 °C`** (muy por debajo del umbral de aborto de `65.0 °C` y **`6.1 °C` más fría** que el pico de `42.0 °C` en `E8-U4-RO`)
- **Snapshot final (`734.91 s`, 16/16 zonas):** entre **`31.2 °C`** (`mapss`, `cpu5`, `modem1`, `cdsp-hvx`, `modem0`) y **`32.0 °C`** (`display`, `cpu0123`).
- **Temperatura de batería post-restauración en Android `4.19.157`:** `31.3 °C`, batería `83 %` (consumo total durante toda la prueba de 12 min + flasheo + restauración: `~1 %`).

---

## 3. Veredicto de estabilidad extendida (S3)

**S3 = PASS.** Todos los criterios de estabilidad prolongada (`>= 720 s`, `>= 216` SHA-256 `MATCH`, transiciones Hibern8 verificadas, `0` errores UIC, `0` `host_reset`, `0` fallos SMMU, perfil térmico nominal) se cumplieron íntegramente.
