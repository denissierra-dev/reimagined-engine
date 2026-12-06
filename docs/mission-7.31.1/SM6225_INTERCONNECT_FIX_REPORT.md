# Informe de Corrección — Interconnect SM6225 (`qnoc-sm6225`) — Misión 7.31.1

**Commit independiente:** `990290ab0` (`khaje-core/sm6225-6.6-e8`)  
**Archivo modificado:** [`drivers/interconnect/qcom/sm6225.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1483-L1491)

---

## 1. Diagnóstico confirmado por evidencia física (Misión 7.31)

- En `E8-U`, `System.map` confirmó ambos drivers enlazados en `vmlinux` con `core_initcall` (`__initcall__kmod_qnoc_sm6115__...` seguido de `__initcall__kmod_qnoc_sm6225__...`).
- Sin embargo, ningún nodo `qcom,sm6225-*` enlazó (`glink-rpm = 45` IRQs vs `215` en `E8-BASE`) y `4804000.ufs` permaneció diferido hasta expirar `deferred_probe_timeout` (`10.979 s`).
- **Causa raíz:** `drivers/interconnect/qcom/sm6225.c:1487` declaraba `.driver.name = "qnoc-sm6115"`, provocando que `platform_driver_register()` fallara con `-EEXIST` contra `sm6115.c` (según [`docs.kernel.org/6.6/driver-api/driver-model/platform.html`](https://docs.kernel.org/6.6/driver-api/driver-model/platform.html), cada `platform_driver` en el mismo bus debe tener un `driver.name` único).

---

## 2. Corrección y auditoría completa de colisiones

```diff
 static struct platform_driver qnoc_driver = {
 	.probe = qnoc_probe,
 	.remove = qnoc_remove,
 	.driver = {
-		.name = "qnoc-sm6115",
+		.name = "qnoc-sm6225",
 		.of_match_table = qnoc_of_match,
 		.sync_state = icc_sync_state,
 	},
 };
```

- **Auditoría de colisiones en `sm6225.c`:**
  - `grep -i sm6115 drivers/interconnect/qcom/sm6225.c`: `0` referencias restantes.
  - Símbolos globales: `0` (todos los arrays, nodos y funciones son `static`).
  - Tabla `of_device_id`: los 7 compatibles (`qcom,sm6225-{bimc,clk-virt,cnoc,mmrt-virt,mmnrt-virt,snoc,gpu-vert}`) son completamente disjuntos de `sm6115.c`.
  - Topología e IDs preservados intactos (`MASTER_UFS_MEM=167`, `SLAVE_UFS_MEM_CFG=262`, `slv_bimc_snoc bw=8`, `ap_owned=false`).
  - Verificación binaria en `Image` compilado (`47703172899`): `strings Image` confirma ambos drivers distintos (`qnoc-sm6115` y `qnoc-sm6225`) coexistiendo en `vmlinux`.
