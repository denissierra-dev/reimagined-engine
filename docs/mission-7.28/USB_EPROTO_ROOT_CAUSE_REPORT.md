# Auditoría Técnica del Error USB `EPROTO (-71)` — Linux 6.6 vs Samsung 4.19.157 (Fase B)

**Misión:** 7.28 — E6 Stability & SM6225 Core Hardware  
**Incidente bajo investigación:** Pérdida USB registrada en E5 entre `+19m 26s` y `+21m 21s` (`04:58:12Z`–`05:00:09Z`), sin manipulación física del cable y con pantalla aún encendida: 4 desconexiones con re-enumeración `<1 s` (`dev 75→80(FS)→81→82→83→84`) seguidas de `device descriptor read/64, error -71` y `Device not responding to setup address, error -71` (`unable to enumerate USB device`).  
**Decisión sobre `E7-U`:** **NO SE GENERA PARCHE `E7-U` SIN EVIDENCIA FÍSICA DE REPRODUCCIÓN EN E6 (FASE A DE 60 MIN).**

---

## 1. Contraste con documentación oficial Linux 6.6 (referencias primarias)

1. **[`Documentation/driver-api/usb/error-codes.rst:109-112`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/driver-api/usb/error-codes.rst#L109-L112)** (`docs.kernel.org/6.6/driver-api/usb/error-codes.html`):
   - `-EPROTO` (`-71`): *(a) bitstuff error, (b) no response packet received within the prescribed bus turn-around time, (c) unknown USB error.*
   - En la fase de enumeración (`GET_DESCRIPTOR` / `SET_ADDRESS`), el host detectó pull-up en D+ (`new full-speed USB device`) pero **no recibió respuesta válida de EP0** dentro del tiempo de turnaround o sufrió error eléctrico/de protocolo en D+/D-.
2. **[`Documentation/power/runtime_pm.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/power/runtime_pm.rst)** (`docs.kernel.org/6.6/driver-api/pm/runtime_pm.html`):
   - Un dispositivo con `pm_runtime_forbid(dev)` incrementa el contador de uso de runtime PM y **permanece activo** salvo intervención explícita de userspace en `power/control`.

---

## 2. Comparativa subsistema por subsistema: Stock 4.19.157 vs E6 Linux 6.6

Evidencia fuente: [`usb-audit-raw.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/audit/usb-audit-raw.txt), Stock [`running.dts:7060-7152`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7060-L7152), capturas vivas E6 ([`18-clk-summary.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/18-clk-summary.txt), [`19-regulator-summary.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/19-regulator-summary.txt), [`11-interrupts.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/11-interrupts.txt), [`20-udc.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/e6-linux-6.6-test-2026-12-06/live-captures/20-udc.txt)).

| Subsistema | Samsung Stock `4.19.157` (`running.dts`) | Linux `6.6.163` (E5 / E6 verificado en vivo) | Evaluación |
|---|---|---|---|
| **Runtime PM (`dwc3-qcom`)** | Gestionado por `dwc3-msm` + extcon/charger | [`dwc3-qcom.c:945`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/usb/dwc3/dwc3-qcom.c#L945) invoca **`pm_runtime_forbid(dev)`**; `is_suspended = false` | **SIN autosuspend en E5/E6** (descartado como causa automática en el dispositivo). |
| **Clocks USB** | `core_clk` (`66.67 MHz` HS), `iface`, `bus_aggr`, `xo`, `sleep`, `utmi`; PHY `ref_clk_src` + `cfg_ahb_clk` | Verificados activos en vivo en E6: `gcc_usb30_prim_master_clk` (`66.67 MHz`, `en=1`), `cfg_noc_usb3_axi` (`66.67 MHz`, `en=1`), `sys_noc_usb3_axi` (`66.67 MHz`, `en=1`), `mock_utmi` (`19.2 MHz`, `en=1`), `sleep` (`en=1`), `bi_tcxo` (`19.2 MHz`, `en=3`) | **COINCIDENCIA TOTAL** en frecuencias y activación. |
| **Reguladores USB PHY (`PM6125`)** | `vdd (l4)=880 mV`, `vdda18 (l12)=1704 mV`, `vdda33 (l15)=3050 mV` | Verificados en vivo en E6: **`l4=880 mV`**, **`l12=1704 mV`**, **`l15=3056 mV`**, todos `use=1` asignados a `1613000.phy` | **COINCIDENCIA TOTAL** con Stock (en arranque inicial). |
| **USB HS PHY Eye-Diagram Overrides (`0x6c/0x70/0x74`)** | `running.dts:7149`: **`qcom,param-override-seq = <0xe7 0x6c 0xcb 0x70 0x16 0x74>`** (ajusta amplitud HS, pre-énfasis, disconnect threshold y squelch en `OVERRIDE_X0/X1/X2`) | `usb_hsphy` usa `compatible = "qcom,usb-snps-hs-5nm-phy"`, cuya entrada en [`phy-qcom-snps-femto-v2.c:350`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/phy/qualcomm/phy-qcom-snps-femto-v2.c#L350) tiene **`.data = NULL`** y **no aplica ningún override** de placa | **DIFERENCIA REAL #1 (sospechoso prioritario si EPROTO se reproduce con deriva térmica).** |
| **Quirks DWC3 / Clock Gating / LPM** | `running.dts:7098-7102`: **`snps,disable-clk-gating`**, `snps,has-lpm-erratum`, `snps,hird-threshold = [10]`, **`snps,usb3-u1u2-disable`**, `snps,usb3_lpm_capable`, `tx-fifo-resize`, `maximum-speed = "high-speed"` | E6 incluye `snps,dis_u2_susphy_quirk`, `snps,dis_enblslpm_quirk`, `snps,has-lpm-erratum`, `snps,hird-threshold = [10]`, `snps,usb3_lpm_capable`, `maximum-speed = "high-speed"`; **omite `snps,disable-clk-gating` y `snps,usb3-u1u2-disable`** | **DIFERENCIA REAL #2 (investigar si hay reset/hang de `dwc3` tras ~20 min).** |
| **Interconnect / Voto de ancho de banda** | `running.dts:7087`: vota 3 rutas `msm-bus` (`USB3→EBI`, `USB3→IPA`, `APSS→USB3`) | Deshabilitado en E5/E6 (`bimc`/`cnoc`/`snoc` en `disabled`); depende de relojes heredados mantenidos por `clk_ignore_unused` | **DIFERENCIA REAL #3 (a contrastar con `E7-I`).** |
| **EP0 / SMMU / Interrupciones** | `apps_smmu` Stream ID `0x120`, IRQ `dwc3` SPI 255 (`0xff`) | E6 vivo: `dwc3` = `1 334` IRQs sin errores, `arm-smmu global/context fault = 0+0`, `udc state=configured, high-speed` | **LIMPIO en minutos 0–9 de E6.** |
| **Gestión energética y térmica** | Cargador `s2mu106` + thermal engine + cpufreq activos | Sin cargador ni control térmico/cpufreq en E5/E6; pantalla retroiluminada encendida permanentemente en logo ABL | **FACTOR DE ENTORNO REAL:** aumento gradual de temperatura del SoC/PMIC o caída gradual de voltaje de batería tras ~20 min. |

---

## 3. Conclusión y criterio para decidir `E7-U`

- **Lo que sabemos hoy:** Runtime PM (`pm_runtime_forbid`), clocks USB, reguladores iniciales `L4/L12/L15` y SMMU están verificados sanos en los primeros 9 minutos de E6. Sin embargo, existen **3 diferencias reales verificadas en código** frente a Stock 4.19 (ausencia de calibración analógica `0x6c/0x70/0x74` en `phy-qcom-snps-femto-v2`, ausencia de `snps,disable-clk-gating`, y ausencia de voto de Interconnect/gestión térmica).
- **Por qué NO se aplica `E7-U` todavía:** Respetando la regla de Fase B y Fase E (*"No aplicar parches sin evidencia"* / *"E7-U únicamente si se identifica un defecto"*), se ejecutó primero la corrida física de 60 minutos sobre `E7-TI`.

---

## 4. Resultado de la corrida física de 60 minutos en `E7-TI` (`2026-12-06`)

- **No se reprodujo el error `EPROTO (-71)` ni ninguna desconexión USB:** Durante **`61 min 50 s`** de uptime real (`UPTIME_LIVE = 3 710.09 s`), `Bus 003 Device 015` permaneció ininterrumpidamente en High Speed (`480 Mbps`), con **`0` desconexiones**, **`0` re-enumeraciones**, **`35 997` IRQs `dwc3`**, **`701` tramas ACM dinámicas** y **`0` líneas nuevas en `dmesg`** (`min 0` vs `min 60`).
- **Hallazgo colateral en el host Fedora:** Durante la prueba de 60 min el puerto vecino `usb 3-4` del propio host volvió a registrar re-enumeraciones espontáneas (`dev 16..35` en `10:06` y `10:16–10:17`, al igual que en la sesión de E5 a las `22:52`), sin afectar al teléfono en `usb 3-3`.
- **Decisión técnica final sobre `E7-U`:** **NO se crea ni aplica `E7-U` en esta misión** al no reproducirse el fallo en 60 minutos continuos. Sin atribuir causalidad individual a por qué E5 falló a `+21m 21s` y `E7-TI` superó los `60 min` (diferían batería inicial, temperatura ambiente, initramfs Dual-ACM e Interconnect habilitado), quedan documentadas las 3 diferencias reales frente a Stock (`qcom,param-override-seq` `0x6c/0x70/0x74`, `snps,disable-clk-gating`, voto bus USB) como referencia técnica si `EPROTO` reapareciera bajo carga de transferencia en futuras misiones.
