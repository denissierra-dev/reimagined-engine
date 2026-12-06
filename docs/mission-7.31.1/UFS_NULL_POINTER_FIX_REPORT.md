# Informe de Corrección — NULL Pointer Dereference en `ufs_qcom_setup_clocks()` — Misión 7.31.1

**Commit independiente:** `be28eaf12` (`khaje-core/sm6225-6.6-e8`)  
**Archivo modificado:** [`drivers/ufs/host/ufs-qcom.c`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/host/ufs-qcom.c#L1065-L1085)

---

## 1. Confirmación en Linux `v6.6.163` upstream original y evidencia física

- En Misión 7.31 (`E8_U_KERNEL_BOOT.log`, `10.979645 s`), `4804000.ufs` produjo:
  `Unable to handle kernel NULL pointer dereference at virtual address 0000000000000008` en `pc: ufs_qcom_setup_clocks+0x20/0x124`, `lr: ufshcd_setup_clocks+0x5c/0x28c`, instrucción `ldr x22, [x21, #8]` (`f94006b6`, con `x21 = 0x0`).
- **Verificación en código original upstream `v6.6.163`** (`git show e2bb30811:drivers/ufs/host/ufs-qcom.c`, líneas `1065–1079`):
  - Confirmado presente **sin modificación local previa** en Linux `6.6.163`: `struct phy *phy = host->generic_phy;` se ejecutaba en la línea `1069` **antes** de `if (!host) return 0;` en la línea `1077`.
  - El comentario upstream original (líneas `1072–1076`) ya documentaba que `ufs_qcom_setup_clocks()` puede ser invocada por `ufshcd_init()` antes de que `ufs_qcom_init()` asigne `hba->priv`, y la corrección upstream equivalente mueve la lectura `phy = host->generic_phy;` después de `if (!host) return 0;`.

---

## 2. Corrección y auditoría de rutas `EPROBE_DEFER`

```diff
 static int ufs_qcom_setup_clocks(struct ufs_hba *hba, bool on,
 				 enum ufs_notify_change_status status)
 {
 	struct ufs_qcom_host *host = ufshcd_get_variant(hba);
-	struct phy *phy = host->generic_phy;
+	struct phy *phy;
 	int err;
 
 	/*
 	 * In case ufs_qcom_init() is not yet done, simply ignore.
 	 * This ufs_qcom_setup_clocks() shall be called from
 	 * ufs_qcom_init() after init is done.
 	 */
 	if (!host)
 		return 0;
 
+	phy = host->generic_phy;
+
 	switch (status) {
```

- **Auditoría de `ufs_qcom_init()` (`1187–1250`):** ante cualquier `-EPROBE_DEFER` (reset, PHY `ufsphy`, o `ufs_qcom_icc_init()`), salta a `out_variant_clear`, limpia `ufshcd_set_variant(hba, NULL)` y libera recursos `devm_*` sin fugas ni retornos artificiales.
