# Informe de Protección contra Escrituras (`E8-U4-RO`) — Misión 7.35.1

**Veredicto:** **`PASS` — Cero escrituras, cero descartes, integridad post-restauración verificada.**

---

## 1. Evidencia de protección de extremo a extremo

1. **Nivel espacio de usuario (`E6-UFS-RO`):**
   - `ufs_ro_verify` abrió cada LUN exclusivamente con `O_RDONLY | O_NOFOLLOW`, aplicó `BLKROSET=1` y confirmó **`ro=1`** (`BLKROGET`) en las 6 LUNs (`sda–sdf`) en los 12 ciclos (`72/72` aperturas con `ro=1`).
   - Ningún comando mutante ni montaje fue ejecutado (`SECURITY=READ_ONLY_ALLOWLIST`).
2. **Nivel kernel (`6.6.163-00040-g63ab7e50eab6`):**
   - Sin montajes de particiones internas, ICE deshabilitado, SMMU activo.
   - Nota de transparencia: `cat /proc/diskstats` fue bloqueado por la allowlist estricta de `security.c` de E6 (que solo permite rutas específicas en `/proc`), por lo que la ausencia de escrituras queda verificada doblemente mediante: (a) `ro=1` confirmado por `BLKROGET` en las 6 LUNs, (b) ausencia total de syscalls de escritura/descarte/montaje en `init`, y (c) coincidencia bit-a-bit post-restauración en `4.19.157` (R4).
