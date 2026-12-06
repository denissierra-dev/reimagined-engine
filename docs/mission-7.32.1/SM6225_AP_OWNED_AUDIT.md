# Auditoría de Propiedad `qcom,ap-owned` en SM6225 — Misión 7.32.1

**Fecha:** 2026-12-06  
**Fuentes contrastadas:** [`running.dts`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts) (Samsung `4.19.157`), [`drivers/interconnect/qcom/icc-rpm.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/icc-rpm.c#L212-L244), [`drivers/interconnect/qcom/smd-rpm.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/smd-rpm.c#L26-L42), [`drivers/interconnect/qcom/sm6115.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6115.c#L591-L602), [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1206-L1225), y [`E8_U2_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32/E8_U2_KERNEL_BOOT.log).

---

## 1. Semántica exacta de `qcom,ap-owned` en Linux 6.6.163 (`icc-rpm.c`)

En Qualcomm RPM-SMD (`drivers/interconnect/qcom/icc-rpm.c:212-243`):
- Cada `struct qcom_icc_node` distingue **dos espacios de identificadores independientes**:
  1. **`.id` (ID interno de topología):** identifica el nodo en el grafo de Linux (`icc_node`) para calcular rutas, agregación de ancho de banda y saltos hacia otros fabrics (`xm_ufs_mem` → `slv_anoc_snoc` → `mas_snoc_bimc` → `ebi`, y `mas_snoc_cnoc` → `qhs_ufs_mem_cfg`).
  2. **`.mas_rpm_id` / `.slv_rpm_id` (ID de recurso del firmware RPM):** cuando es `!= -1` (y `!qn->qos.ap_owned`), `icc-rpm.c` invoca `qcom_icc_rpm_smd_send()` enviando `RPM_BUS_MASTER_REQ` o `RPM_BUS_SLAVE_REQ` sobre SMD al firmware RPM.
- En el DT downstream de Qualcomm/Samsung (`running.dts`), los nodos controlados por el AP llevan la propiedad **`qcom,ap-owned;`**. En upstream Linux `6.6.163` (`sm6115.c`, ej. `xm_usb3_0` y `qhs_usb3`), dichos nodos declaran **`.mas_rpm_id = -1` y `.slv_rpm_id = -1`** para no emitir votos RPM-SMD por recursos que el firmware RPM no expone (que devuelven `-ENXIO = -6`), manteniendo intactos el `.id` interno, `buswidth`, enlaces y el voting RPM-SMD en todos los saltos intermedios gestionados por RPM (`slv_anoc_snoc`, `mas_snoc_bimc`, `ebi`, `mas_snoc_cnoc`).

---

## 2. Resultado de la auditoría preventiva (93 nodos de `sm6225.c` vs 72 nodos `mas_*/slv_*` en `running.dts`)

Matriz completa en [`SM6225_RPM_RESOURCE_MATRIX.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/SM6225_RPM_RESOURCE_MATRIX.md):

1. **Discrepancias con fallo físico demostrado (`-ENXIO` en `E8-U2`) — CORREGIDAS EN M7.32.1:**
   - `xm_ufs_mem` (`SM6225_MASTER_UFS_MEM`): `qcom,ap-owned;` en `running.dts:7718`; `.mas_rpm_id: 167 -> -1`.
   - `qhs_ufs_mem_cfg` (`SM6225_SLAVE_UFS_MEM_CFG`): `qcom,ap-owned;` en `running.dts:8118`; `.slv_rpm_id: 262 -> -1`.
2. **Discrepancias adicionales heredadas de `sm6115.c` — DOCUMENTADAS, NO MODIFICADAS:**
   - `apps_proc` (`mas_rpm_id=0`), `crypto_c0` (`23`), `qhm_qup0` (`166`), `qxm_ipa` (`59`), `xm_sdc1` (`33`), `xm_sdc2` (`35`) aparecen con `qcom,ap-owned;` en `running.dts`, pero **ninguno provocó `-ENXIO`** en `E8-BASE2` ni `E8-U2` (el firmware RPM acepta los IDs legados de SM6115). Conforme a la regla de cambios estrictamente acotados, **no se modifican** sin evidencia física de fallo.
3. **`gpu_vert` (`mas_gpu_cdsp_bimc=165`, `slv_gpu_cdsp_bimc=266`):** NO tienen `qcom,ap-owned;` en `running.dts` (gestionados por RPM; sin discrepancia).
