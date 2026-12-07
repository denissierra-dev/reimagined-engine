# MISIÓN 7.35.1 — Validación física de integridad y estabilidad prolongada `E8-U4-RO` — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, `R58T43LK9LJ`, Qualcomm SM6225 / Khaje)  
**Candidato validado:** [`boot-e8-u4-ro-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/boot-e8-u4-ro-linux-6.6.img) (`67acb25f...`) + DTBO `E3-G` (`2758b258...`)  
**Kernel:** `Linux 6.6.163-00040-g63ab7e50eab6` (sin cambios frente a `E8-U4`)

---

## 1. Veredictos independientes R1–R4

| Etapa | Veredicto | Evidencia física directa |
|---|---|---|
| **R1 — Arranque físico** | **PASS** | `6.6.163-00040-g63ab7e50eab6`, `8/8 CPUs`, RAM `3.53 GB`, Dual-ACM estable `720.54 s` (`144` ticks), `6/6` `qnoc-sm6225`, `4804000.ufs: Adding to iommu group 1` (SID `0x100`), `6/6` LUNs + `78` GPT, `0` Oops/panic/watchdog/SMMU, `pstore=0`. |
| **R2 — Integridad de lectura** | **PASS (`100 %`)** | **`12` ciclos × `6` LUNs × `3` pasadas = `216/216` lecturas SHA-256 `consistent=YES` y `ref_match=MATCH`** contra Samsung Linux `4.19.157`, `ro=1` (`BLKROGET`), `lbs=4096`, `0` `MISMATCH`, `0` errores. |
| **R3 — Estabilidad prolongada (`120 s` + `10 min`)** | **PARCIAL (`PASS` integridad/térmica/USB — hallazgo UIC recurrente en Hibern8)** | `720.54 s` continuos sin reinicios, TSENS **`32.8–42.0 °C`** (`851` muestras), `0` fallos SMMU/DMA, `0` corrupción. Hallazgo real: `saved_err=0x4 saved_uic_err=0x42` (`pa_err`/`dl_err` → `host_reset`) **reaparece en cada salida de Hibern8/clock-gating** (`~726 ms` en pasada 1 tras inactividad; `166–281 µs` en pasadas 2–3), recuperándose al 100 % sin pérdida de datos. Candidato a optimizar (`limit-hs-gear = <3>;` / Hibern8) en misión dedicada posterior. |
| **R4 — Recuperación** | **PASS (`100 %`)** | Stock `4.19.157-perf`, `sys.boot_completed=1`, batería `86 %`, temp `32.1 °C`, `/dev/block/by-name/boot` (`fdf58351...`) y `dtbo` (`9d490f7e...`) exactos vía KernelSU, `MPON`, `pstore=0`, y **6/6 regiones GPT post-restauración idénticas bit-a-bit** a la referencia previa. |
