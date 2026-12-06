# Análisis del Evento UIC No Fatal (`t = 3.80 s`, `E8-U4`) — Misión 7.35

**Veredicto técnico:** **Evento transitorio recuperable en capa PA/DL durante la primera transición de `Clk gate` / `Hibern8` post-escaneo; recuperado automáticamente por `ufshcd_err_handler` en `184 ms` sin pérdida de estado ni recurrencia en los `140 s` posteriores. No justifica modificar clocks, voltajes ni timings sin evidencia en prueba prolongada (R3).**

---

## 1. Decodificación exacta contra [`include/ufs/ufshci.h`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/include/ufs/ufshci.h#L175-L250)

| Campo registrado en [`E8_U4_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.34/E8_U4_KERNEL_BOOT.log) | Valor | Decodificación exacta Linux `6.6.163` |
|---|---|---|
| `saved_err` | `0x4` | `UIC_ERROR` (`REG_INTERRUPT_STATUS` bit 2) |
| `saved_uic_err` | `0x42` | `UFSHCD_UIC_DL_PA_INIT_ERROR \| UFSHCD_UIC_PA_GENERIC_ERROR` (no fatal) |
| `pa_err[0..1]` (`3.801 s`, `3.806 s`) | `0x80000010` | `UIC_PHY_ADAPTER_LAYER_ERROR \| UIC_PHY_ADAPTER_LAYER_GENERIC_ERROR` |
| `dl_err[0]` (`3.736 s`) | `0x80008008` | `UIC_DATA_LINK_LAYER_ERROR \| UIC_DATA_LINK_LAYER_ERROR_FCX_PRO_TIMER_EXP (0x8) \| 0x8000` |
| `dl_err[1]` (`3.808 s`) | `0x80000001` | `UIC_DATA_LINK_LAYER_ERROR \| UIC_DATA_LINK_LAYER_ERROR_NAC_RECEIVED (0x1)` |
| `fatal_err` / `host_reset` / `task_abort` | `0` / `0` / `0` | Ningún error fatal, ningún reset de host, ningún aborto de comando |
| `Clk gate` / `hibern8_exit_cnt` | `1` / `1` | Ocurrió exactamente tras el primer ciclo de clock-gating/Hibern8 (`~2.5 s` después del fin del escaneo a `1.24 s`) |
| **Recuperación** | `[3.985069]` | `ufshcd_err_handler finished; HBA state operational` (`184 ms`), `0` errores en los `140 s` siguientes |

## 2. Evaluación

- **Evidencia física:** 0 comandos fallidos (`0 outstanding reqs`), 0 errores posteriores en `140 s`, `HBA state operational`.
- **Hipótesis para observar en R3 (10 min):** si vuelve a aparecer bajo lecturas periódicas o transiciones Hibern8, evaluar en una misión separada `limit-hs-gear = <3>;` (alineado con `running.dts` `HS_RB_G3_L2`) o comportamiento de `UFSHCD_CAP_HIBERN8_WITH_CLK_GATING`. No se altera el kernel ni el DTB en Misión 7.35.
