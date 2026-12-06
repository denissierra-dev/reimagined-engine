# Auditoría Interconnect SM6225 (Khaje) vs SM6115 y Diseño Incremental `E7-I` (Fase D)

**Misión:** 7.28 — E6 Stability & SM6225 Core Hardware  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, Qualcomm SM6225 / Khaje, `rev09`)  
**Referencias verificadas:** [`Documentation/driver-api/interconnect.rst`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/Documentation/driver-api/interconnect.rst) (`docs.kernel.org/6.6/driver-api/interconnect.html`), [`drivers/interconnect/qcom/sm6115.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/sm6115.c), [`icc-rpm.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/icc-rpm.c), Stock [`running.dts:7244-8325`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.16/running.dts#L7244-L8325) (`interconnect-exact-matrix.txt`).

---

## 1. Comparación estructural: 7 fabrics SM6225 (`running.dts`) vs 6 fabrics SM6115 (`sm6115.c`)

La auditoría completa de las `1 082` líneas del bloque `qcom,msm-bus-device` de Stock SM6225 frente a los `89` nodos `qcom_icc_node` de [`drivers/interconnect/qcom/sm6115.c`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e5/drivers/interconnect/qcom/sm6115.c) demuestra que **los IDs coincidentes NO garantizan equivalencia completa de topología**:

| Fabric Stock SM6225 (`running.dts`) | `cell-id` | Clocks RPM en Stock | Equivalente Linux 6.6 `sm6115.c` | Estado |
|---|---:|---|---|---|
| `fab-bimc` | `0x00` | `bus_clk`, `bus_a_clk` | `sm6115_bimc` (`bimc_clk`, `keep_alive=true`, `ab_coeff=153`) | **Parcial** (`slv_bimc_snoc` bw difiere; falta puente `165` de `gpu_vert`) |
| `fab-config_noc` | `0x1400` | `bus_clk`, `bus_a_clk` | `sm6115_config_noc` (`bus_1_clk`, `cnoc_intf_clocks`) | **Parcial** (**falta `SLAVE_QHS_UFS_MEM_CFG = 262`**) |
| `fab-sys_noc` | `0x400` | `bus_clk`, `bus_a_clk` | `sm6115_sys_noc` (`bus_2_clk`, `snoc_intf_clocks`) | **Parcial** (**falta `MASTER_UFS_MEM = 167`**) |
| `fab-qup_virt` | `0x180e` | `bus_clk`, `bus_a_clk` | `sm6115_clk_virt` (`qup_clk`) | **Coincide** |
| `fab-mmnrt_virt` | `0x1810` | `bus_clk`, `bus_a_clk` | `sm6115_mmnrt_virt` (`mmaxi_0_clk`, `ab_coeff=142`) | **Coincide** |
| `fab-mmrt_virt` | `0x1811` | `bus_clk`, `bus_a_clk` | `sm6115_mmrt_virt` (`mmaxi_1_clk`, `ab_coeff=139`) | **Coincide** |
| **`fab-gpu_vert`** | **`0x180f`** | *(sin bus_clk propio)* | **AUSENTE en `sm6115.c`** | **FALTA EN 6.6** (`mas_qnm_gpu` → `slv_gpu_cdsp_bimc(266)` → `mas_gpu_cdsp_bimc(165)` en `bimc`) |

---

## 2. Recursos específicos SM6225 verificados en Stock `running.dts` ([`interconnect-exact-matrix.txt`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/audit/interconnect-exact-matrix.txt))

1. **`MASTER_UFS_MEM` (`mas_xm_ufs_mem`, L7715):**
   - `cell-id = <0x7b>` (`123`), **`qcom,mas-rpm-id = <0xa7>` (`167`)**, `buswidth = 8`, fabric `fab_sys_noc`, conectado a `slv_anoc_snoc` (y desde allí hacia `bimc` / `slv_ebi`).
   - En `running.dts:3980-3983`, `ufshc_mem` vota `22` casos de ancho de banda usando la ruta `<0x7b 0x200>` (`MASTER_UFS_MEM → SLAVE_EBI`) y `<0x01 0x2f5>` (`MASTER_APPSS_PROC → SLAVE_QHS_UFS_MEM_CFG`).
   - **Estado en `sm6115.c`:** **Ausente.**
2. **`SLAVE_QHS_UFS_MEM_CFG` (`slv_qhs_ufs_mem_cfg`, L8114):**
   - `cell-id = <0x2f5>` (`757`), **`qcom,slv-rpm-id = <0x106>` (`262`)**, `buswidth = 4`, fabric `fab_config_noc` (alcanzado desde `mas_snoc_cnoc`).
   - **Estado en `sm6115.c`:** **Ausente.**
3. **`fab_gpu_vert` (`165` / `266`):**
   - `mas_qnm_gpu` (L7761, `cell=0x1a`, `mas-rpm-id=6`, `bw=32`, en `fab_gpu_vert`) → **`slv_gpu_cdsp_bimc`** (L8315, `cell=0x343`, **`slv-rpm-id=0x10a` = `266`**, `bw=32`) → **`mas_gpu_cdsp_bimc`** (L7396, `cell=0xb4`, **`mas-rpm-id=0xa5` = `165`**, `bw=32`, en `fab_bimc`) → `slv_ebi` / `slv_bimc_snoc`.
   - En `sm6115.c:214-227`, `qnm_gpu` se conecta directamente en `bimc` sin el salto `fab_gpu_vert` (`266`→`165`).
4. **Discrepancias de `buswidth` en nodos compartidos:**
   - `SLV_RPM=0` (`ebi`): Stock `bw=8`; `sm6115.c` declara `channels=2, buswidth=4` (`2 × 4 = 8` B agregados — equivalente).
   - `SLV_RPM=2` (`slv_bimc_snoc`): Stock `bw=8` frente a `sm6115.c` `bw=16` (**discrepancia real `2×` que afectaría cálculos de frecuencia BIMC→SNOC bajo carga**).
5. **Nodos con `RPM_ID = -1` en `sm6115.c` (incluyendo USB `xm_usb3_0` / `qhs_usb3`):**
   - En upstream `icc-rpm.c`, los nodos no-QoS delegan la votación al `bus_clk_desc` del fabric (`bimc_clk`, `bus_1_clk`, `bus_2_clk`, `qup_clk`, `mmaxi_0_clk`, `mmaxi_1_clk`), y todos los nodos de `sm6115.c` tienen `ap_owned = false`, por lo que **`qnoc_probe()` no ejecuta ninguna escritura MMIO de QoS** (`icc-rpm.c:550`).

---

## 3. Decisión arquitectónica: ¿ampliar `sm6115.c` o implementar soporte específico SM6225?

**Decisión fundamentada:**
1. **Para Stage I1 (candidato `E7-I` preparado hoy, solo DTB, sin recompilar kernel):** Reutilizar `qnoc-sm6115` ya built-in (`CONFIG_INTERCONNECT_QCOM_SM6115=y`) habilitando exclusivamente `&bimc`, `&config_noc` y `&system_noc` sobre la base E6. Esto permite:
   - Comprobar físicamente que el proveedor RPM Interconnect (`icc_smd_rpm` + `qnoc-sm6115` + `icc_sync_state`) arranca limpiamente en SM-A235M sin disparar `NOC_ERROR` ni `XPU_VIOLATION` (aislando formalmente H2 de M7.25/M7.26).
   - Mantener intacto el `Image.gz` E5/E6 y el initramfs interactivo E6.
2. **Para Stage I2 (requisito obligatorio ANTES de habilitar UFS o GPU en misiones futuras):** Implementar un **driver específico `drivers/interconnect/qcom/sm6225.c` + `include/dt-bindings/interconnect/qcom,sm6225.h`** (siguiendo la convención upstream Qualcomm que separa `sm6115.c`, `qcm2290.c` y `sm6350.c`), incorporando:
   - `SM6225_MASTER_UFS_MEM` (`mas_rpm_id = 167`, `bw = 8` en `sys_noc` → `slv_anoc_snoc`),
   - `SM6225_SLAVE_UFS_MEM_CFG` (`slv_rpm_id = 262`, `bw = 4` en `config_noc`),
   - Fabric `gpu_vert` con `SM6225_SLAVE_GPU_CDSP_BIMC` (`slv_rpm_id = 266`, `bw = 32`) y `SM6225_MASTER_GPU_CDSP_BIMC` (`mas_rpm_id = 165`, `bw = 32`),
   - Corrección de `slv_bimc_snoc.buswidth = 8`.

---

## 4. Candidato preparado `E7-I` (Stage I1)

- DTS: [`sm6225-samsung-a235m-e7i-interconnect.dts`](file:///home/denissierra/KhajeCore-A23/worktrees/linux-6.6-e7/arch/arm64/boot/dts/qcom/sm6225-samsung-a235m-e7i-interconnect.dts) (independiente de `E7-T`; solo habilita `&bimc`, `&config_noc`, `&system_noc`).
- Imagen empaquetada: [`boot-e7i-interconnect-linux-6.6.img`](file:///home/denissierra/KhajeCore-A23/first-boot/mission-7.28/candidates/boot-e7i-interconnect-linux-6.6.img) (`14 725 120 B`, SHA256 `e794a8e6dfc42cfd70f44f1b5386ba90e4be5e84ce7583934286ca5795a4cd49`), validada en los 4 motores ABL/`libufdt` (`+3 870 B` slack, `0` líneas diff DTS).
- *Nota de observabilidad en E6:* Con el initramfs inmutable E6 v1.0 se inspeccionarán en vivo `platform devices`, `dmesg`, `deferred` y `clks` (confirmando el enlace de `1880000.interconnect`, `1900000.interconnect`, `4480000.interconnect` y los 3 subnodos virtuales sin errores). La lectura directa de `/sys/kernel/debug/interconnect/interconnect_summary` puede añadirse en una futura revisión del initramfs sin alterar E6 de referencia.
