# E8_DU_STABLE_PHYSICAL_TEST_PLAN — Plan de Validación Física (`C1`–`C11`)

- **Candidato:** `E8-DU-STABLE` (`boot-e8-du-stable-linux-6.6.img` + `dtbo-control-e3-g.img`)
- **Prerrequisito obligatorio:** **Autorización expresa del usuario** antes de reiniciar a Download Mode o flashear `BOOT` + `DTBO`.
- **Restricciones inviolables:** UFS estrictamente `O_RDONLY` (`sysfs_ro=1`), cero modificaciones a GPT/PIT/ABL/XBL/TZ/EFS/RPMB/`vendor`/`super`/`userdata`, SMMU activo, candidatos previos y backups Stock intactos.

---

## Matriz de etapas (`C1`–`C11`)

| Etapa | Prueba física | Comandos / Verificación | Criterio de PASS |
|---|---|---|---|
| **C1** | Arranque Linux 6.6 y Dual-ACM | `uname`, `uptime`, `/dev/ttyACM0` + `/dev/ttyACM1`, `regulators` | `6.6.163-00050-gaf82a779478f`, Dual-ACM activo, `l4 use=2`, `l18 use=2`, `l11 use=1`, `l24 use=1`, `lcd_vddi/vsp/vsn use=1`. |
| **C2** | Inicialización completa DRM/KMS | `drm_info`, `dmesg` (`NT36672C`, `msmdrmfb`, `s2dps01a01`) | `lines=396 cmds=395 delay_ms=105 pps=1 dcs11=1 dcs29=1`, `fb0: msmdrmfb`, `1080x2408@90Hz`, `0` errores DSI/SMMU. |
| **C3** | Enumeración de 6 LUNs y 78 particiones GPT | `ufs_ro_info` | `6/6` LUNs (`KM5P9001DM-B424`), `78` particiones GPT, `ro=1`, SMMU `SID 0x100`, `0` errores UIC. |
| **C4** | Patrón visual `1080×2408 @ 90 Hz` efectivos | `drm_pattern` + confirmación visual | `DRM_VBLANK: intervals=180 ok=180 rate=90.000Hz` (`dt_us ≈ 2 000 000`), `0` `DSI_ERR_STATE_FIFO`. |
| **C5** | Verificación SHA-256 UFS con pantalla activa | `ufs_ro_verify` (ciclo base, `18` lecturas) con `drm_pattern` activo en pantalla | `18/18` SHA-256 `MATCH` contra Stock `4.19.157`, `0` corrupción, `0` UIC, `0` DSI FIFO. |
| **C6** | Animación Tux simultánea con lecturas UFS controladas | `drm_penguin` intercalado/acompañado de `ufs_ro_verify` (registrando **por separado** frecuencia física `90.000 Hz`, FPS de animación CPU y estado UFS) | `DRM_PENGUIN: PASS` (`335` frames, FPS CPU medido por separado), `18/18` SHA-256 `MATCH`, `0` FIFO/UIC/SMMU. |
| **C7** | Regulación gradual de brillo con UFS operativo | `bl_set 32 → 64 → 127 → 192 → 255 → 127` + `ufs_ro_verify` + confirmación visual | Cambios visibles de brillo confirmados, `0` errores `DCS 0x51`/`S2DPS01A01`, `18/18` SHA-256 `MATCH`. |
| **C8** | Transiciones Runtime PM / Hibern8 sin errores ni resets | Espera de entrada a `runtime_status=suspended` (`auto_hibern8`) + ciclos `ufs_ro_verify` | `runtime_status=suspended` alcanzado, `hibern8` incrementando, `0` `pa_err`/`dl_err`, `0` `host_reset`, pantalla 90 Hz estable. |
| **C9** | Estabilidad conjunta `120 s` | Ciclos periódicos `ufs_ro_verify` + `thermal` + `dmesg` durante `120 s` con pantalla activa a 90 Hz | `100 %` SHA-256 `MATCH`, `0` errores UIC/DSI FIFO/SMMU/DMA/Oops/panic/watchdog, TSENS estable (`< 50 °C`). |
| **C10** | Extensión `600 s` (si C1–C9 = PASS) | Extensión continua hasta acumular `>= 14` ciclos (`>= 252` verificaciones SHA-256 `MATCH`) y `>= 720 s` totales | **`>= 252/252` SHA-256 `MATCH`**, `0` corrupción, `0` UIC/FIFO/SMMU/`host_reset`, separación estricta de métricas: frecuencia física (`Hz`), FPS animación (`fps`), `runtime_suspended_time` (`ms`) y TSENS (`°C`). |
| **C11** | Restauración Stock y comprobación de integridad | Flasheo Stock `BOOT` (`fdf58351...`) + `DTBO` (`9d490f7e...`), arranque `4.19.157-perf`, KernelSU `sha256sum` | `BOOT` y `DTBO` exactos bit-a-bit, **`6/6` regiones GPT `sda–sdf` idénticas bit-a-bit**, `pstore=0`. |

---

## Criterios de interrupción inmediata (ABORT)

Detener las pruebas adicionales y capturar logs completos ante cualquiera de los siguientes eventos:
1. Cualquier `MISMATCH` SHA-256 o indicio de escritura no autorizada (`ro != 1`).
2. Cualquier `Oops`, `panic`, `watchdog`, fallo SMMU (`Unhandled context fault`), error DMA o `host_reset` inesperado.
3. Errores sostenidos `DSI_ERR_STATE_FIFO` (`status=4`) o pérdida de enlace UIC (`pa_err`/`dl_err` > 0).
4. Anomalía térmica (TSENS `>= 55 °C` o derivada térmica descontrolada).
