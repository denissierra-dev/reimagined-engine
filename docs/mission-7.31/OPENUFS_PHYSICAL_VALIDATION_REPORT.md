# Informe de Validación Física de OpenUFS — Misión 7.31 (Etapas U3 y U4)

**Veredicto etapa U3 (PHY + Host UFS):** **PHY `4807000.phy` = `PASS` físico | Host `4804000.ufs` = `FAIL` (bug upstream Linux `6.6.163`)**  
**Veredicto etapa U4 (DMA y SCSI):** **`NOT VERIFIED`** (host abortó antes de inicializar HCI/link startup/SCSI)

---

## 1. Hito positivo verificado físicamente — PHY QMP v4 UFS (`4807000.phy`)

En [`E8_U_KERNEL_BOOT.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31/E8_U_KERNEL_BOOT.log) (línea 1733):
```text
<7>[    0.747206] probe of 4807000.phy returned 0 after 2552 usecs
```
- El PHY QMP v4 2-lane SM6225 (`qcom,sm6225-qmp-ufs-phy`, con la secuencia PCS A235M, reloj `qref` XO + `ref`/`ref_aux`, power-domain `GCC_UFS_PHY_GDSC` y reguladores `L4A`/`L18A`) **completó `probe()` con `rc=0`** en hardware real sin errores de clocks, resets ni reguladores (`l4 open=2`, `l18 open=1`).

---

## 2. Causa raíz exacta del fallo en Host UFS (`4804000.ufs`) — Bug upstream Linux `6.6.163`

A los `10.979537 s`, al reintentar el probe de `4804000.ufs`:
```text
<6>[   10.979537] ufshcd-qcom 4804000.ufs: ufshcd_populate_vreg: Unable to find vdd-hba-supply regulator, assuming enabled
<6>[   10.979564] ufshcd-qcom 4804000.ufs: ufshcd_populate_vreg: Unable to find vccq-supply regulator, assuming enabled
<1>[   10.979645] Unable to handle kernel NULL pointer dereference at virtual address 0000000000000008
<4>[   10.979772] pc : ufs_qcom_setup_clocks+0x20/0x124
<4>[   10.979782] lr : ufshcd_setup_clocks+0x5c/0x28c
<4>[   10.979939]  ufshcd_init+0x1f0/0xe08
<4>[   10.979950]  ufshcd_pltfrm_init+0x360/0x484
<4>[   10.979958]  ufs_qcom_probe+0x20/0x58
```

Contraste directo con [`drivers/ufs/host/ufs-qcom.c:1065-1079`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/ufs/host/ufs-qcom.c#L1065-L1079) de Linux `6.6.163`:
```c
static int ufs_qcom_setup_clocks(struct ufs_hba *hba, bool on,
				 enum ufs_notify_change_status status)
{
	struct ufs_qcom_host *host = ufshcd_get_variant(hba);
	struct phy *phy = host->generic_phy;   /* <-- BUG: offset 0x8 con host == NULL */
	int err;

	if (!host)
		return 0;
```
`ufshcd_init()` invoca `ufshcd_setup_clocks()` **antes** de `ufs_qcom_init()` (cuando `hba->priv == NULL`, `x21 = 0x0`), por lo que la instrucción `ldr x22, [x21, #8]` (`f94006b6`) dispara el Oops antes de llegar al `if (!host) return 0;` de la línea `1077`.

---

## 3. Handoff y corrección exacta para OpenUFS (1 línea)

Mover `if (!host) return 0;` **antes** de `phy = host->generic_phy;` en `drivers/ufs/host/ufs-qcom.c:1068-1078`. Junto con la corrección `.name = "qnoc-sm6225"` en `sm6225.c:1487`, desbloquea el probe completo de `4804000.ufs`, link startup UIC/DME y enumeración SCSI de los 6 LUNs (`sda..sdf`) en la futura Misión 7.32 (`E8-U2`).
