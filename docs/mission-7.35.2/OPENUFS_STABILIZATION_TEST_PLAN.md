# Plan de Prueba Física de Estabilización OpenUFS (`E8-U5-RO`) — Misión 7.35.2 / Futura Misión 7.36

> **ESTADO:** Preparado para revisión. **NO EJECUTAR FLASHEO NI REINICIO SIN AUTORIZACIÓN EXPRESA DEL USUARIO.**

---

## 1. Desviación de protocolo documentada de Misión 7.35.1 (Transparencia obligatoria)

Durante la Misión 7.35.1 (`E8-U4-RO`), el script de monitoreo automático extendió la captura desde los `120 s` iniciales hasta los `720.54 s` completos a pesar de la presencia de errores UIC recurrentes (`saved_err=0x4 saved_uic_err=0x42`), porque su regla de aborto inmediato evaluaba únicamente:
- discrepancias SHA-256 (`MISMATCH`),
- errores de lectura (`ERR_`),
- actividad de escritura (`ro=0` / write sectors > 0),
- Oops, panic, watchdog o fallos SMMU.

Aunque dicha extensión no causó ningún daño ni corrupción (`216/216` SHA-256 exactos, `0` escrituras, `0` fallos SMMU, restauración perfecta a Stock `4.19.157`), **se reconoce formalmente como desviación de protocolo** respecto al criterio estricto de pasar completamente la ventana inicial sin errores UIC recurrentes antes de prolongar.

### Corrección de procedimiento para la futura prueba de `E8-U5-RO`
1. **Monitor continuo de temperatura TSENS** en cada snapshot (requerimiento permanente del usuario; umbral de aborto preventivo si cualquier zona TSENS supera `65 °C`).
2. **Umbral estricto de aborto UIC / `host_reset` en la ventana inicial (`0–120 s`):**
   - Si en los primeros `120 s` aparece **más de 1 evento `ufshcd_check_errors`** o **cualquier `host_reset > 0`** o **cualquier `hibern8 exit failed`**, el monitor **NO extenderá** a 10 minutos; detendrá la prueba al finalizar los `120 s`, guardará todos los logs y procederá a restaurar Stock `4.19.157`.
3. **Verificación explícita de contadores Hibern8/UIC:** registrar `hibern8_exit_cnt`, `pa_err`, `dl_err`, `host_reset`, `dev_reset`, `auto_hibern8_err`, `fatal_err` en `t = 30 s`, `120 s` y cada `60 s` durante la extensión.

---

## 2. Candidato exacto a validar (cuando se autorice)

- **BOOT:** `first-boot/mission-7.35.2/candidates/boot-e8-u5-ro-linux-6.6.img` *(hash verificado en `MISSION_7_35_2_SHA256SUMS.txt`)*
- **DTBO:** `dtbo-control-e3-g.img` (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`, idéntico a `E8-U4-RO`)
- **DTB:** `sm6225-samsung-a235m-e8-u4-symbols.dtb` (`7e9f0e20...`, byte a byte idéntico a `E8-U4-RO`)
- **Initramfs:** `initramfs-e6-ufs-ro.cpio.gz` (`05b01782...`, byte a byte idéntico a `E8-U4-RO`)
- **Única variable modificada respecto a `E8-U4-RO`:** Parche `0041` en `drivers/ufs/host/ufs-qcom.c`.

---

## 3. Etapas y criterios de aprobación (`OPENUFS-STABLE-GO`)

| Etapa | Duración | Comandos allowlisted | Criterios obligatorios de PASS |
|---|---|---|---|
| **S1 — Arranque y topología** | `0–30 s` | `uname`, `ufs_ro_info`, `dmesg`, `tsens` | Kernel `6.6.163-00041-g...`, 8/8 CPUs, Dual-ACM, 6/6 `qnoc-sm6225`, SMMU `SID 0x100`, 6 LUNs, 78 particiones GPT, `ro=1`, `0` errores UIC en probe. |
| **S2 — Integridad SHA-256 + Transición Hibern8 limpia** | `30–120 s` | `ufs_ro_verify` (3 pasadas tras inactividad > `5 s`), `dmesg`, `tsens` | `18/18` SHA-256 `MATCH` vs `4.19.157`, **`hibern8_exit_cnt` incremental > 1**, **`0` `hibern8 exit failed`**, **`0` `host_reset`**, **`0` `pa_err` / `dl_err`**, latencia de primera lectura post-inactividad `< 50 ms` (esperado `< 10 ms`, vs `726 ms` en `E8-U4-RO`). |
| **S3 — Estabilidad prolongada (solo si S1 y S2 = PASS estricto)** | `+600 s` (total `720 s`) | `ufs_ro_verify` cada `60 s` + monitoreo TSENS continuo | `100 %` SHA-256 `MATCH`, **`0` `saved_uic_err=0x42`**, **`0` `host_reset`**, **`0` fallos SMMU/DMA**, **`0` escrituras**, TSENS `< 55 °C`. |
| **S4 — Restauración y verificación Stock** | Post-prueba | Heimdall restore + KernelSU read-only | BOOT (`fdf58351...`) y DTBO (`9d490f7e...`) restaurados, Android `4.19.157-perf` operativo, `6/6` hashes GPT idénticos a la referencia. |
