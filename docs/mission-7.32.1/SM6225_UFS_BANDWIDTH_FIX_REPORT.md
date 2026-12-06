# Informe de Corrección de Ancho de Banda UFS (`-ENXIO`) — Misión 7.32.1

**Commit independiente:** `1203d7cf697bb5bd0e9e13d88be0c51fd6e96c8e` (`khaje-core/sm6225-6.6-e8`, árbol `038d44a490bc6530021364fe7c7599b1f82840fa`)  
**Archivo modificado:** [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1206-L1225) (`+2/-2` líneas)

---

## 1. Cambio exacto aplicado

```diff
 static struct qcom_icc_node xm_ufs_mem = {
 	.name = "xm_ufs_mem",
 	.id = SM6225_MASTER_UFS_MEM,
 	.channels = 1,
 	.buswidth = 8,
-	.mas_rpm_id = 167,
+	.mas_rpm_id = -1,
 	.slv_rpm_id = -1,
 	.num_links = ARRAY_SIZE(xm_ufs_mem_links),
 	.links = xm_ufs_mem_links,
 };
 
 static struct qcom_icc_node qhs_ufs_mem_cfg = {
 	.name = "qhs_ufs_mem_cfg",
 	.id = SM6225_SLAVE_UFS_MEM_CFG,
 	.channels = 1,
 	.buswidth = 4,
 	.mas_rpm_id = -1,
-	.slv_rpm_id = 262,
+	.slv_rpm_id = -1,
 	.num_links = 0,
 };
```

## 2. Propiedades preservadas

- **IDs internos intactos:** `SM6225_MASTER_UFS_MEM`, `SM6225_SLAVE_UFS_MEM_CFG`.
- **Topología y rutas preservadas:** `xm_ufs_mem` → `slv_anoc_snoc` → `mas_snoc_bimc` → `ebi` (`buswidth=8`) y `mas_snoc_cnoc` → `qhs_ufs_mem_cfg` (`buswidth=4`).
- **Voting RPM-SMD activo:** las solicitudes de ancho de banda de `ufshcd-qcom` (`4804000.ufs`) **no se eliminan ni se silencian**; siguen agregándose y votándose sobre RPM-SMD en los saltos gestionados por RPM (`slv_anoc_snoc`, `mas_snoc_bimc`, `ebi`, `mas_snoc_cnoc`) y sus relojes `snoc`/`bimc`/`cnoc`.
- **Correcciones previas intactas:** `990290ab0` (`qnoc-sm6225`) y `be28eaf12` (`ufs_qcom_setup_clocks()`).
