# OpenUFS Stabilization Report (`E8-U5-RO`) — Misión 7.35.2

- **Kernel compilado:** `6.6.163-00041-g660740a487d2` (41 parches sobre `v6.6.163` `e2bb30811e063ce0db964484357973b855b06572`)
- **Parche introducido:** `0041-scsi-ufs-qcom-do-not-power-off-QMP-PHY-while-link-is.patch`
  - Commit kernel (`khaje-core/sm6225-6.6-e8`): `42ea7f40dd097ca142382246f13650626c2c9464`
  - Tree SHA verificado: `335eb37c0a94c5db2d81e3d3b8c728da31d91273`
  - Commit CI (`ci/a235m-e8-mission-7.29`): `e5cfc7085198692e27290b4aaad6903e18d28d79`
  - Run GitHub Actions: `47720357934` (`build`: `success`, `devicetree`: `success`)

---

## 1. Principio de mínima intervención (una sola variable)

La única modificación entre `E8-U4-RO` (M7.35.1) y `E8-U5-RO` (M7.35.2) es el parche `0041` en `drivers/ufs/host/ufs-qcom.c` (`+36 / -22` líneas):

1. **`ufs_qcom_setup_clocks()`:**
   - Restringe `phy_power_off(phy)` a `if (ufs_qcom_is_link_off(hba) && phy && phy->power_count)` — nunca apaga el QMP PHY mientras el enlace está en `UIC_LINK_HIBERN8_STATE`.
   - Restringe `phy_power_on(phy)` a `if (phy && !phy->power_count && !ufs_qcom_is_link_hibern8(hba))` — evita re-inicializar el PHY ni afirmar `qmp->ufs_reset` al despertar de Hibern8.
2. **`ufs_qcom_suspend()`:**
   - Cuando `ufs_qcom_is_link_off(hba)` es verdadero, garantiza `if (host->generic_phy && host->generic_phy->power_count) phy_power_off(host->generic_phy)` para mantener balanceado `phy->power_count` en suspensión profunda (`LINK_OFF`).

### Componentes preservados byte a byte respecto a `E8-U4-RO`
- `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- `initramfs-e6-ufs-ro.cpio.gz`: `05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e`
- `sm6225-samsung-a235m-e8-u4-symbols.dtb`: `7e9f0e20faabeda4121fa14194364dd6da9f84c0a0273261f69c644394fa5ad2`
- **5/5 DTBs de CI idénticos** a Misión 7.33.1 (`E8-U4`):
  - `sm6225-samsung-a235m-e8-u.dtb` (`297bcd2a...`)
  - `sm6225-samsung-a235m-e8-base.dtb` (`7f7ee046...`)
  - `sm6225-samsung-a235m.dtb` (`858d3d83...`)
  - `sm6225-samsung-a235m-e7ti-integrated.dtb` (`c2084ec8...`)
  - `openufs-a23-experimental.dtb` (`f4c0566c...`)

---

## 2. Verificación de compilación, esquemas y empaquetado

| Validación | Resultado | Evidencia |
|---|---|---|
| CI `build` (`47720357934`) | **PASS** | `Image` (`4c321804...`), `Image.gz` (`6db03809...`), `vmlinux` (`86e7767c...`), `System.map` (`d6dd8c0e...`), `Module.symvers` (`69a87c07...`), `.config` (`545e9c9d...`), `1 141` módulos, `19 398` símbolos exportados |
| CI `devicetree` (`47720357934`) | **PASS** | `8/8` `dt_binding_check` (`rc=0`), `4/4` `dtbs_check` (`rc=0`) |
| Desensamblado `vmlinux` | **PASS** | `ufs_qcom_setup_clocks` (`ffff800080e1c0e8`) y `ufs_qcom_suspend` (`ffff800080e1cf2c`) contienen el nuevo control de `phy_power_off` / `phy_power_on` |
| Empaquetado `boot-e8-u5-ro-linux-6.6.img` | **PASS** | SHA-256 `28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a`; `unpack_bootimg` + `cmp` 100 % idéntico en `kernel`, `ramdisk`, `dtb` |
| `fdtoverlay` + `libufdt` A12 + A15 | **PASS** | `fdtoverlay rc=0`, `ufdt_overlay_test_app (A12) rc=0`, `ufdt_overlay_test_app_15 (A15) rc=0` contra `dtbo-control-e3-g.img` |

---

## 3. Alcance físico

- **Ningún flasheo ni reinicio fue ejecutado en Misión 7.35.2.**
- El dispositivo `SM-A235M` (`R58T43LK9LJ`) permanece en Stock Android `4.19.157-perf`.
- `OPENUFS-STABLE-GO` permanece explícitamente en **`NOT VERIFIED`** hasta ejecutar la validación física autorizada de `E8-U5-RO`.
