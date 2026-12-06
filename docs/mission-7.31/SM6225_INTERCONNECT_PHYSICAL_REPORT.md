# Informe Físico de Interconnect SM6225 Stage I2 — Misión 7.31 (Etapa U2)

**Veredicto etapa U2:** **`FAIL`** (causa raíz de 1 línea demostrada con evidencia física y código fuente)

---

## 1. Evidencia física observada (`E8_U_KERNEL_BOOT.log` y `snap-t000`)

1. En `E8-U`, los 6 nodos Interconnect del DTB (`interconnect@1880000`, `interconnect@1900000`, `interconnect@4480000` y los 3 subnodos virtuales) se configuraron con los compatibles nativos **`qcom,sm6225-*`**.
2. `System.map` confirma que ambos drivers built-in están enlazados en `vmlinux` con `core_initcall`:
   - `__initcall__kmod_qnoc_sm6115__405_1417_qnoc_driver_init1`
   - `__initcall__kmod_qnoc_sm6225__405_1497_qnoc_driver_init1`
3. Durante el arranque físico de `E8-U`:
   - `probe of icc_smd_rpm returned 0 after 108 usecs` (transporte RPM-SMD sano).
   - **Ninguno** de los 6 nodos `1880000.interconnect`, `1900000.interconnect`, `4480000.interconnect` ni sus subnodos virtuales enlazó.
   - `glink-rpm` registró únicamente **`45` IRQs** (idéntico a E6 sin Interconnect, frente a **`215` IRQs** en `E7-TI` y `E8-BASE` con los 6 proveedores activos).
   - Como consecuencia directa, `4804000.ufs` recibió `-EPROBE_DEFER (-517)` en `0.519 s`, `0.793 s`, `0.801 s` y `0.865 s` esperando sus rutas `interconnects` (`ufs-ddr`, `cpu-ufs`) hasta que expiró `deferred_probe_timeout` a los `10.979 s`.

---

## 2. Causa raíz exacta verificada en código fuente

En [`drivers/interconnect/qcom/sm6225.c:1487`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1487):
```c
static struct platform_driver qnoc_driver = {
	.probe = qnoc_probe,
	.remove = qnoc_remove,
	.driver = {
		.name = "qnoc-sm6115",  /* <-- COLISIÓN CON sm6115.c */
		.of_match_table = qnoc_of_match,
		.sync_state = icc_sync_state,
	},
};
```
Al ejecutarse `sm6115.c` inmediatamente antes en `core_initcall` con el mismo `.name = "qnoc-sm6115"`, `platform_driver_register()` rechazó el registro de `sm6225.c` con `-EEXIST` (`-17`).

---

## 3. Corrección exacta requerida (1 línea)

Cambiar `.name = "qnoc-sm6115"` a **`.name = "qnoc-sm6225"`** en [`drivers/interconnect/qcom/sm6225.c:1487`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/interconnect/qcom/sm6225.c#L1487). No requiere cambios de DT ni de topología (`MASTER_UFS_MEM=167`, `SLAVE_UFS_MEM_CFG=262`, `slv_bimc_snoc bw=8`, `ap_owned=false`).
