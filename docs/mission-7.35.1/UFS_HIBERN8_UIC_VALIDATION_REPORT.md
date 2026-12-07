# Validación de Hibern8, Clock Gating y Eventos UIC (`E8-U4-RO`, `720 s`) — Misión 7.35.1

**Conclusión física:** **El evento UIC no fatal (`saved_err = 0x4`, `saved_uic_err = 0x42`) NO fue un incidente aislado de arranque — es recurrente en cada salida de `Hibern8`/`Clk gate` al iniciar una nueva ráfaga de E/S tras inactividad.**

---

## 1. Evidencia registrada durante los `720.54 s`

- **Timestamps iniciales observados:** `t = 3.803 s`, `11.302 s`, `14.368 s`, `92.174 s`, `94.912 s`, `117.335 s`, `120.127 s` ... continuando en cada despertar tras los intervalos de `60 s` de R3.
- **Comportamiento:** cada evento registra `saved_err = 0x4` (`UIC_ERROR`), `saved_uic_err = 0x42` (`PA_GENERIC_ERROR` + `DL_PA_INIT`), dispara `ufshcd_err_handler` con `host_reset` (`total cnt` incremental) y devuelve el controlador a `HBA state operational` en `~150–185 ms`.
- **Impacto medido:**
  - **Integridad:** **`0` errores de datos** (`216/216` lecturas SHA-256 `MATCH`).
  - **Latencia:** penalización de `~726 ms` en la primera lectura tras inactividad (`pass 1` de LUN 0), mientras las lecturas consecutivas con enlace activo tardan `166–281 µs`.
- **Hipótesis técnica para futura optimización (no aplicada en esta misión):**
  - El DTB `E8-U4` no incluye `limit-hs-gear = <3>;` (presente en `aupad-linux` SM6225 y alineado con `running.dts` `HS_RB_G3_L2`), o bien existe interacción de `UFSHCD_CAP_HIBERN8_WITH_CLK_GATING` con los timers/relojes QMP v4 en salida de Hibern8. Se recomienda auditar y validar este ajuste en una futura misión dedicada antes de pasar a carga pesada de E/S.
