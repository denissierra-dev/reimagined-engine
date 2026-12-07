# Comparación de Latencias OpenUFS: `E8-U4-RO` vs `E8-U5-RO` — Misión 7.35.3

Comparación directa sobre el mismo hardware (`SM-A235M`, `SAMSUNG KM5P9001DM-B424 rev 0002`), mismo DTB, mismo DTBO `E3-G`, mismo initramfs `E6-UFS-RO` y misma carga de lectura (`24 576 B` = 6 sectores de `4096 B` × 3 pasadas por LUN).

---

## 1. Latencia de primera lectura post-inactividad (LUN 0, Pass 1 — salida de Hibern8/RPM)

| Métrica (LUN 0 Pass 1) | `E8-U4-RO` (M7.35.1, `n=12`) | **`E8-U5-RO` (M7.35.3, `n=13`)** | Variación |
|---|---:|---:|---:|
| Mínima | `113 770 µs` (`113.77 ms`) | **`51 599 µs` (`51.60 ms`)** | **-54.6 %** |
| Promedio | `196 871 µs` (`196.87 ms`) | **`77 001 µs` (`77.00 ms`)** | **-60.9 % (2.56× más rápido)** |
| Máxima (pico) | `726 919 µs` (`726.92 ms`) | **`85 921 µs` (`85.92 ms`)** | **-88.2 % (8.46× más rápido)** |
| `host_reset` durante el despertar | `26` | **`0`** | **Eliminados** |

---

## 2. Latencia por LUN en `E8-U5-RO` (`13` ciclos limpios parseados + ciclo inicial `S2`)

| LUN | Bloque | Pass 1 mín (`µs`) | Pass 1 prom (`µs`) | Pass 1 máx (`µs`) | Pass 2/3 mín (`µs`) | Pass 2/3 prom (`µs`) | Pass 2/3 máx (`µs`) |
|---:|---|---:|---:|---:|---:|---:|---:|
| 0 | `sda` | `51 599` | `77 001` | `85 921` | `160` | `270` | `454` |
| 1 | `sdb` | `2 253` | `3 317` | `4 708` | `151` | `253` | `364` |
| 2 | `sdc` | `2 276` | `3 153` | `3 680` | `166` | `240` | `309` |
| 3 | `sdd` | `2 869` | `3 464` | `4 135` | `162` | `239` | `433` |
| 4 | `sde` | `2 856` | `3 435` | `3 998` | `157` | `246` | `367` |
| 5 | `sdf` | `3 470` | `4 229` | `5 854` | `158` | `233` | `399` |

---

## 3. Análisis técnico

- **Por qué desapareció la cola de `726.9 ms`:** En `E8-U4-RO`, cada despertar fallaba `DME_HIBERNATE_EXIT` por timeout (`-110`) y disparaba `host_reset` + `dev_reset`. En `E8-U5-RO`, el despertar ejecuta únicamente el resume limpio de `UFS_PM_LVL_3` (salida limpia de Hibern8 + `START STOP UNIT` del dispositivo Samsung `~51–85 ms`), acotado y determinista en los 14 ciclos.
- **Enlace activo (Pass 2 y Pass 3):** Promedio `233 – 270 µs` en las 6 LUNs, completamente equivalente a `E8-U4-RO` (`260 µs`), confirmando **cero regresiones** en rendimiento de enlace activo.
