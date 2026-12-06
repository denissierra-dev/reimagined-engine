# Auditoría de Alimentación y Reloj de Referencia UFS — Misión 7.33.1

**Conclusión:** **Todos los rieles físicos y relojes de UFS en `E8-U3` coinciden con Samsung `4.19.157` en vivo (`stock_419_regulators.txt`). `qcom,vddp-ref-clk-supply` es el mismo regulador físico (`pm6125_l18`, `1.232 V`) ya habilitado como `vdda-pll-supply` en `phy@4807000`. Descartado como causa de `NOP OUT -11`.**

---

## Matriz de reguladores (Stock `4.19.157` vía KernelSU vs `E8-U3`)

| Rol UFS | `running.dts` (`4.19.157`) | Estado en vivo `4.19.157` (KernelSU) | `E8-U3` DTB (`6.6.163`) | Correspondencia |
|---|---|---|---|---|
| **`vcc-supply`** | `pm6125_l24` (`0x252`, `2.70–3.544 V`) | `enabled`, **`2 950 000 µV`**, `users=1` | `vreg_l24a` (`2.70–3.544 V`, `800 mA`) | **Exacta** |
| **`vccq2-supply`** | `pm6125_l11` (`0x24b`, `1.70–1.95 V`) | `enabled`, **`1 800 000 µV`**, `users=1` | `vreg_l11a` (`1.70–1.95 V`, `800 mA`) | **Exacta** |
| **`vdda-phy-supply`** | `pm6125_l4` (`0xeb`, `0.72–1.05 V`) | `enabled`, **`880 000 µV`**, `users=3` | `vreg_l4a` (`0.88–1.05 V`) | **Exacta** |
| **`vdda-pll-supply`** | `pm6125_l18` (`0xee`, `1.10–1.30 V`) | `enabled`, **`1 232 000 µV`**, `users=3` | `vreg_l18a` (`1.10–1.30 V`) | **Exacta** |
| **`qcom,vddp-ref-clk-supply`** | `pm6125_l18` (`0xee`, `1.232 V`, `100 µA`) | Mismo regulador `pm6125_l18` (`1.232 V`) | Ya habilitado vía `vdda-pll-supply = <&vreg_l18a>` | **Cubierto sin añadir propiedades downstream** |
| **`vdd-hba-supply` / GDSC** | `gcc_ufs_phy_gdsc` (`0x27a`, `0x1445004`) | `enabled`, `users=1` | `power-domains = <&gcc GCC_UFS_PHY_GDSC>` | **Exacta** |

- **Clocks y `freq-table-hz`:** los 9 relojes de `ufs@4804000` (`core_clk`, `bus_aggr_clk`, `iface_clk`, `core_clk_unipro`, `ref_clk`, `tx_lane0_sync_clk`, `rx_lane0_sync_clk`, `rx_lane1_sync_clk`, `ice_core_clk`) y los 3 relojes de `phy@4807000` (`ref`, `ref_aux`, `qref`) coinciden con `running.dts` y con `aupad-linux`.
