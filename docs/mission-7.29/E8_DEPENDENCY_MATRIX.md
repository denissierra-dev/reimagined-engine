# Matriz de Dependencias y Estado en 5 Niveles — Khaje Core A23 E8

Leyenda estricta (Sección 5): **1. Integrado** (código/DTS presente) ≠ **2. Compilado** (CI `47694863284` PASS) ≠ **3. Habilitado** (DT `status="okay"` en candidato) ≠ **4. Inicializado** (probe físico) ≠ **5. Validado** (funcionalidad demostrada).

| Subsistema / Bloque | 1. Integrado | 2. Compilado (`47694863284`) | 3. Habilitado | 4. Inicializado físicamente | 5. Validado | Procedencia / Nivel de evidencia |
|---|---|---|---|---|---|---|
| **Khaje Core Base (CPU/GCC/RPM/PM6125/TLMM `<14 4>`/SMMU/pstore)** | SÍ | SÍ (`=y`) | `E8-BASE`, `E8-U` | SÍ (`E7-TI`) | SÍ (`60 min` M7.28) | **DEMOSTRADO** (FDT stock + pruebas físicas E5–E7-TI) |
| **Thermal TSENS v2 (`tsens0@4411000`, 16 sensores, GIC SPI 275/190)** | SÍ | SÍ (`=y`) | `E8-BASE`, `E8-U` | SÍ (`E7-TI`) | SÍ (`16/16` zonas, 60 min) | **DEMOSTRADO** (`running.dts:5337` + M7.28) |
| **Interconnect Stage I1 (`qnoc-sm6115`, `ap_owned=false`)** | SÍ | SÍ (`=y`) | `E8-BASE` | SÍ (`E7-TI`) | Parcial (reposo 60 min) | **DEMOSTRADO** en reposo (M7.28) |
| **Interconnect Stage I2 (`qnoc-sm6225`: UFS 167/262, GPU_VERT 165/266, `slv_bimc_snoc bw=8`)** | SÍ (`02bdec4a7`) | SÍ (`=y`) | `E8-U` | NO | NO | **DEMOSTRADO en DT stock** (`running.dts:7244-8325`); ejecución 6.6 pendiente |
| **OpenUSB Dual-ACM + FunctionFS (`dwc3` `4e00000`, HS PHY `1613000`, wake IRQs 302/422/184/188)** | SÍ | SÍ (`=y`) | `E8-BASE`, `E8-U` | SÍ (Dual-ACM en `E7-TI`) | Dual-ACM SÍ; ADB/USB-C NO | Dual-ACM **DEMOSTRADO** (60 min); ADB FunctionFS y attach USB-C (`S2MU106`) pendientes |
| **OpenUFS U0–U4 (`ufs@4804000`, `phy@4807000`, QMP v4 PCS order, XO `qref`, sin `iommus`, ICE off)** | SÍ | SÍ (`=y`) | `E8-U` (y `openufs-a23-experimental`) | NO | NO | **DEMOSTRADO en 4.19** (`KM5P9001DM-B424`, L24A/L11A/L4A/L18A, GPIO 113); DMA/SMMU 6.6 pendiente de observación en vivo |
| **OpenDisplay (`dispcc-sm6225`, `dpu_6_10_sm6225.h`, `nt36672c-pm6585jb3` 90 Hz + 396 registros, `s2dps01a01`)** | SÍ (`0e08dbc9e`, `8de0bead6`) | SÍ (`=m` + core `=y`) | **NO (`disabled`)** | NO | NO | Panel/tabla CSO **DEMOSTRADO** en DT 4.19; máscaras DPU/power-domain/I²C 35 **INFERIDOS/BLOQUEADOS** |
| **OpenPower PM6125 dual-USID (`qcom-spmi-pmic.c`)** | SÍ (`765f4d61a`) | SÍ (`=y`) | `spmi_bus` `disabled` en E8-BASE/E8-U | NO | NO | **DEMOSTRADO** SID0/SID1 en 4.19; Stage T2 pendiente |
| **OpenPower Samsung Boundaries (`s2mu106`, `s2mu106-power`, `hl7132`, `openpower-a23-aux`)** | SÍ (`765f4d61a`) | SÍ (`=m`) | **NO** | NO | NO | Solo capas de identidad/boundary (no funcionales; cero escrituras HW) |
| **OpenModem (QRTR/SMEM/SMP2P/GLINK/RMNET/PAS/IPA)** | SÍ | SÍ (`QRTR`/`RMNET` `=y`; `PAS`/`IPA` `=m`) | **NO (`mpss` `disabled`, sin nodo IPA)** | NO | NO | `ipa_data` SM6225 (IPA v4.2) y validación PAS SM6225 pendientes |
| **OpenBluetooth (`uart3@4a8c000`, `hci_qca`, `btqca`, L9A/L16A/L17A/L23A)** | SÍ | SÍ (`=y`) | **NO (`disabled`)** | NO | NO | ID ROM físico, firmware/NVM y GPIO87 SW_CTRL pendientes |

---

## Contraste con fuentes técnicas primarias (Linux 6.6.163)

- **DRM/KMS & MIPI DSI (`docs.kernel.org/6.6/gpu/`):** Verificado en `drivers/gpu/drm/drm_mipi_dsi.c` que `mipi_dsi_device_transfer()` no es símbolo exportado en 6.6; corregido mediante `dsi->host->ops->transfer()`.
- **Interconnect (`docs.kernel.org/6.6/driver-api/interconnect.html`):** Verificado en `drivers/interconnect/qcom/icc-rpm.c` que `.links` es `const u16 *` y que `ap_owned = false` evita cualquier escritura MMIO de QoS durante `qnoc_probe()`.
- **Device Tree bindings (`Documentation/devicetree/bindings/`):** Verificados `8/8` schemas modificados/nuevos con `dtschema==2023.11` sobre el mismo checkout `v6.6.163`.
- **AOSP `libufdt`:** Verificada compatibilidad binaria exacta de `E8-BASE` y `E8-U` contra DTBO `E3-G` en los 4 motores (`780c3b0f`, Android 12, Android 15, `fdtoverlay`).
