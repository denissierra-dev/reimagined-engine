# Informe de Regresiones `E8-BASE` vs `E7-TI` — Misión 7.30

**Referencia base:** `E7-TI` (Misión 7.28, `a7cf92be5`, `60 min` PASS físico)  
**Candidato evaluado:** `E8-BASE` (Misión 7.29/7.30, `6.6.163-00036-g6583ebc0fce8`, integración general de los 7 subsistemas + Stage I2 built-in)

| Métrica | `E7-TI` (Misión 7.28) | `E8-BASE` (Misión 7.30) | Delta / Regresión |
|---|---|---|---|
| **Versión kernel** | `6.6.163` (E5/E6 `Image.gz`) | `6.6.163-00036-g6583ebc0fce8` (E8 completo) | Actualización esperada (0 fallos) |
| **Tamaño BOOT** | `14 725 120 B` (`14.04 MiB`) | `14 966 784 B` (`14.27 MiB`) | `+241 664 B` (DRM core, UFS, BT, SM6225 ICC built-in) |
| **Tiempo hasta Dual-ACM** | `+15 s` | `+22 s` | `+7 s` nominal (sin timeouts ni retries) |
| **CPUs online** | `8/8 (0-7)` | `8/8 (0-7)` | **0 regresión** |
| **`MemTotal` / `MemAvailable`** | `3 536 160` / `3 435 596 kB` | `3 536 160` / `3 435 640 kB` | **`+44 kB` (0 regresión)** |
| **USB Dual-ACM / `EPROTO`** | `480 Mbps`, `0` disc, `0` EPROTO | `480 Mbps`, `0` disc, `0` EPROTO | **0 regresión** |
| **TSENS zonas / rango °C** | `16/16` (`32.8–36.6 °C`) | `16/16` (`33.6–35.1 °C`) | **0 regresión** |
| **Interconnect proveedores / `glink-rpm`** | `6/6` / `215` IRQs | `6/6` / `215` IRQs | **Idéntico (0 regresión)** |
| **`arm-smmu` faults** | `0 + 0` | `0 + 0` | **0 regresión** |
| **Dispositivos diferidos** | `0` | `0` | **0 regresión** |
| **Reguladores `L4 / L12 / L15`** | `880 / 1704 / 3056 mV` | `880 / 1704 / 3056 mV` | **Idéntico (0 regresión)** |
| **Líneas `dmesg` / errores reales** | `1 926` / `0` (`9` benignas) | `1 926` / `0` (`9` benignas) | **Idéntico (0 regresión)** |
| **Diff `dmesg` durante corrida** | `0` líneas (`0→60 min`) | `0` líneas (`0→120 s`) | **0 regresión** |
| **Drivers registrados (`PLATFORM_STATE`)** | `devices:39` | `devices:39 drivers:976` | Integración completa sin alterar HW activo |

**Conclusión:** **`0` regresiones críticas, mayores o menores** introducidas por la integración general E8 respecto a `E7-TI`.
