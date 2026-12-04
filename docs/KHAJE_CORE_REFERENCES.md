# Referencias Primarias Fijadas — Khaje Core (SM6225 / Linux 6.6)

Todas las fuentes citadas fueron verificadas directamente (localmente o mediante consulta de commit/archivo exacto):

## 1. Árboles locales del workspace
1. **Kernel de referencia (solo lectura)**: `/home/denissierra/kernel-4.19.157`
   - Versión: Linux `4.19.157` (Samsung Galaxy A23 4G SM-A235M, sin repositorio Git).
   - Archivos clave consultados: `drivers/clk/qcom/{gcc,dispcc,gpucc}-khaje.c`, `drivers/clk/qcom/clk-alpha-pll.c`, `drivers/pinctrl/qcom/pinctrl-{khaje,bengal}.c`, `drivers/irqchip/qcom-mpm-khaje.c`, `drivers/phy/qualcomm/phy-qcom-ufs-qmp-v4.h`, `arch/arm64/boot/dts/samsung/a23/*`.
2. **Kernel experimental de destino**: `/home/denissierra/linux-6.6`
   - Versión: Linux `6.6.163` (`linux-6.6.y`, tag `v6.6.163`, commit `e2bb30811e063ce0db964484357973b855b06572`).
   - Worktree aislado de Khaje Core: `/home/denissierra/KhajeCore-A23/worktrees/linux-6.6`, rama `khaje-core/sm6225-6.6`.
3. **Evidencia efectiva del SM-A235M (solo lectura, extraída por OpenBluetooth)**:
   - `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dtb` (SHA256 `8b4b36638def280f7ce684f4c6e3229ba6c5e04477b5f7f64f81827a496a8491`)
   - `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dts`
   - `/home/denissierra/OpenBluetooth-A23/BLUETOOTH_6_6_HARDWARE_MAP.md`
   - `/home/denissierra/OpenBluetooth-A23/OPENBLUETOOTH_6_6_EXPERIMENTAL.md`
   - `/home/denissierra/OpenBluetooth-A23/patches/0001-linux-6.6-a23-openbluetooth.patch`

## 2. Repositorios abiertos externos fijados por commit
4. **Proyecto abierto SM6225 (`sleeply4cat/aupad-linux`)**:
   - URL: `https://github.com/sleeply4cat/aupad-linux`
   - Documentación: `docs/PORT.md`, `README.md`
   - Commit fijado: `13a818781fc1c86c54b13c3502e8ef47d96dcda2` (clon local de referencia en `/home/denissierra/KhajeCore-A23/references/aupad-linux`).
   - Licencia de parches de kernel: `GPL-2.0`.
   - Commits internos de parches auditados y adaptados a 6.6:
     - `42e83532372fdd1c9b3bcee46ce530860ee84417` (`0001`: Zonda negative alpha)
     - `dc25e57fdd87400581ebe4bde23eb8adf611e269` (`0002`: SM6225 clock dt-binding IDs)
     - `eb372c255e42d0a925bdf2f271d6b2a015099086` (`0003`: SM6225 GCC/DISPCC/GPUCC)
     - `3ce0c4f30eb4aa393a6891f256f84618ba7bf466` (`0004`: SM6225 QMP v4 UFS PHY)
     - `17f5cd2170b58d5b803f92396c6cc369c2f6dcd5` (`0009`: `sm6225.dtsi` base)
     - `97191b0f15791037273384ffec6b8b9ec1528898` (`0010`: QRTR `announce_servers` retry)
     - `671f290f89eea7ecf3480e30c6f3f7bd02c26fb8` (`0017`: Khaje cluster/CCI idle states)
     - `f1c8f5af9b4e9c35adf8b88672a3036ea77dda1d` (`0019`: Trion/Lucid `SUPPORTS_FSM_LEGACY_MODE`)
     - `8bd8a8a2d4f0c3d938505863b2303666f3453810` (`0034`: SCM TCSR download-mode)
     - `bba06ad79a0e44b548079bc60b52d20c1fbaad26` (`0041`: RPM master stats)
     - `7b7e67f1e71b4e5fcc5c07e9b03f8b2732f272c1` (`0042`: MPM wakeup)
     - `1afad790b9122b0a78b9cec6321fb65a56983e01` (`0045`: SMD-RPM `skip_clks_handoff`)
5. **Linux Upstream (`torvalds/linux`)**:
   - Referencia v6.6: `https://github.com/torvalds/linux/tree/v6.6` (`sm6115.dtsi`, `pm6125.dtsi`, `Documentation/devicetree/bindings`).
   - Interconnect SM6115/SM6225 backporteado: `drivers/interconnect/qcom/sm6115.c` e `include/dt-bindings/interconnect/qcom,sm6115.h` de commit `2adc731188b6123fc44ac01480ac381b41f8d6c6` (`interconnect: qcom: sm6115: Unspaghettify SNoC QoS port numbering`, `GPL-2.0-only`, introducido originalmente en `2eab57b131bd9ef22377e09de43beb45a650a752`).
6. **Documentación oficial del kernel Linux 6.6**:
   - Device Tree Usage Model: `https://docs.kernel.org/devicetree/usage-model.html`
   - Device Tree Kernel API 6.6: `https://docs.kernel.org/6.6/devicetree/kernel-api.html`
   - SoC Maintainer Guide 6.6: `https://docs.kernel.org/6.6/process/maintainer-soc.html`
