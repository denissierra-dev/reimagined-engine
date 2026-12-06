# Auditoría del Reset UFS (`ufs_reset` vs `reset-gpios`) — Misión 7.33.1

**Conclusión:** **`reset-gpios = <&tlmm 113 GPIO_ACTIVE_LOW>` en `E8-U3` y `pinctrl` `ufs_dev_reset_assert/deassert` en Samsung `4.19.157` son eléctricamente equivalentes y operan sobre el mismo registro físico TLMM `0x578000`/`0x578004`. Descartado como causa de `NOP OUT -11`.**

---

## Evidencia contrastada

| Parámetro | Samsung `4.19.157` ([`running.dts:8764`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.16/running.dts#L8764-L8782)) | Linux `6.6.163` (`E8-U3`, [`pinctrl-sm6115.c:860`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8/drivers/pinctrl/qcom/pinctrl-sm6115.c#L860)) |
|---|---|---|
| **Pin físico** | `pins = "ufs_reset"` | `PINCTRL_PIN(113, "UFS_RESET")`, `[113] = UFS_RESET(ufs_reset, 0x78000)` |
| **Tile y dirección MMIO** | TLMM `0x400000+0xc00000` (`ufs_reset` en `0x578000`) | Tile `WEST` (`0x500000`) + `0x78000` = **`0x578000`** (`ctl`), **`0x578004`** (`io`, `out_bit=0`) |
| **Polaridad** | `assert`: `output-low` (`0`); `deassert`: `output-high` (`1`) | `GPIO_ACTIVE_LOW`: `asserted=true` → `0` (LOW); `asserted=false` → `1` (HIGH) |
| **Temporización** | Pulso reset → deassert antes de `DME_LINKSTARTUP` | `ufs_qcom_device_reset()`: assert `10–15 µs` → deassert `10–15 µs` |
| **Validación adicional** | Activo en Stock `4.19.157` | Confirmado funcional en `aupad-linux` (SM6225 mainline, `542 MB/s`) y confirmado por `DME_LINKSTARTUP` exitoso en `E8-U3` |
