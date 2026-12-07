# Informe de Integridad de Lectura OpenUFS (`E8-U4-RO`) — Misión 7.35.1

**Veredicto R2:** **`PASS` (`216/216` lecturas SHA-256 `MATCH` contra Samsung Linux `4.19.157`, `0` errores)**

---

## 1. Resumen de verificación ejecutada en silicio (`SM-A235M`, `6.6.163-00040-g63ab7e50eab6`)

- **Comandos ejecutados:** exclusivamente `ufs_ro_info` y `ufs_ro_verify` (allowlisted, sin argumentos).
- **Ciclos completos de `ufs_ro_verify`:** **`12` ciclos × `6` LUNs × `3` pasadas consecutivas = `216` lecturas verificadas** (`24 576 B` por lectura = `5 308 416 B` totales verificados).
- **Estado `BLKROGET`:** **`ro=1`** confirmado en las 6 LUNs (`sda–sdf`), **`lbs=4096`** confirmado en las 6 LUNs.
- **Consistencia y coincidencia:** `consistent=YES` en `100 %`, `ref_match=MATCH` en `100 %` (`0` `MISMATCH`, `0` lecturas incompletas, `0` errores de lectura).
- **Latencias observadas (`µs`):**
  - Pasadas calientes (2 y 3): **`166–281 µs`** por `24 576 B`.
  - Primera lectura tras salida de Hibern8 (LUN 0, pasada 1): `~726 ms` (incluye recuperación UIC no fatal `0x42`); LUN 1–5 pasada 1: `20–51 ms`.
