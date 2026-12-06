# Informe de Compilación General E8 — GitHub Actions (Linux 6.6.163 ARM64)

**Workflow CI:** [`.github/workflows/a235m-e8-mission-7-29.yml`](file:///mnt/khaje-linux/home/KhajeCore-A23/worktrees/ci-repo-e8/.github/workflows/a235m-e8-mission-7-29.yml)  
**Rama CI:** `ci/a235m-e8-mission-7.29` (commit `aa903cbaf598ff8025f39f33dfd31adfe52468cc`)  
**Run GitHub Actions:** [`47694863284`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47694863284)  
**Referencia histórica comparada:** Run [`47400816731`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47400816731) y `E7-TI` (`a7cf92be5`)

---

## 1. Resumen de ejecución CI (`47694863284`)

| Job | ID | Duración | Estado | Observaciones |
|---|---|---|---|---|
| **`build`** | `146225449250` | `38m46s` | **`PASS`** | Compilación ARM64 in-tree completa (`W=1`, GCC `13.3.0`, Binutils `2.42`, DTC `1.7.0`, `ccache` habilitado; `95/8968` hits en primer build con DRM/UFS/Power nuevos, cache poblado `0.9 GB / 4.0 GB` para builds incrementales). |
| **`devicetree`** | `146238314985` | `3m55s` | **`PASS` (`dt_binding_check` 8/8 limpio) / `dtbs_check` con 28 diagnósticos abiertos** | `8/8` `dt_binding_check` = `rc 0` y `0` diagnósticos. `4/4` `dtbs_check` = `rc 0` pero emiten `28` mensajes `from schema` (no ocultados; ver Sección 4). |

---

## 2. Resolución de Kconfig y auditoría de símbolos

Orden exacto de mezcla (`merge_config.sh -m` + `olddefconfig`):
1. `arch/arm64/configs/defconfig`
2. `arch/arm64/configs/khaje-core-a235m.config`
3. `arch/arm64/configs/openmodem-a235m.config`
4. `arch/arm64/configs/openbluetooth-a235m.config`
5. `arch/arm64/configs/openusb-a235m.config`
6. `arch/arm64/configs/openpower-a235m.config`
7. `arch/arm64/configs/openufs-a23-experimental.config`
8. `arch/arm64/configs/a235m-first-boot-diag.config`
9. `arch/arm64/configs/a235m-integration.config`

Resultado de auditoría automática ([`config-check.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/ci-artifacts/logs/config-check.log)):
- **`39/39` símbolos críticos built-in (`=y`):** `SM_GCC_6225`, `QCOM_CLK_SMD_RPM`, `PINCTRL_SM6115`, `INTERCONNECT_QCOM_SM6115`, `INTERCONNECT_QCOM_SM6225`, `QCOM_TSENS`, `PSTORE`, `PSTORE_RAM`, `PSTORE_CONSOLE`, `PSTORE_PMSG`, `USB_GADGET`, `USB_DWC3`, `USB_DWC3_GADGET`, `USB_DWC3_QCOM`, `PHY_QCOM_USB_SNPS_FEMTO_V2`, `CONFIGFS_FS`, `USB_CONFIGFS`, `USB_CONFIGFS_F_FS`, `USB_F_FS`, `USB_CONFIGFS_ACM`, `USB_F_ACM`, `SCSI`, `BLK_DEV_SD`, `SCSI_UFSHCD`, `SCSI_UFSHCD_PLATFORM`, `SCSI_UFS_QCOM`, `PHY_QCOM_QMP_UFS`, `DRM`, `DRM_MIPI_DSI`, `DRM_MSM_DPU`, `DRM_MSM_DSI`, `DRM_MSM_DSI_7NM_PHY`, `BACKLIGHT_CLASS_DEVICE`, `QRTR`, `QRTR_SMD`, `RMNET`, `BT_HCIUART_QCA`, `MFD_SPMI_PMIC`, `REGULATOR_QCOM_SMD_RPM`.
- **`11/11` módulos staging (`=m`):** `SM_DISPCC_6225`, `SM_GPUCC_6225`, `DRM_MSM`, `DRM_PANEL_NOVATEK_NT36672C_PM6585JB3`, `BACKLIGHT_S2DPS01A01`, `MFD_S2MU106`, `S2MU106_POWER`, `CHARGER_HL7132`, `MFD_OPENPOWER_A23_AUX`, `QCOM_IPA`, `QCOM_Q6V5_PAS`.
- **`2/2` criptografía UFS/ICE deshabilitados (`n`):** `CONFIG_SCSI_UFS_CRYPTO` y `CONFIG_BLK_INLINE_ENCRYPTION` confirmados ausentes.

---

## 3. Artefactos compilados, MODPOST y auditoría de módulos

- **Kernel release:** `6.6.163-00036-g6583ebc0fce8`
- **Tree SHA verificado:** `1c2a8fcf39058c68fe6432825e68bf7f2a59b7f0`
- **Total de módulos `.ko`:** `1 141` (todos verificados ELF AArch64 + `vermagic` exacto)
- **Símbolos exportados (`Module.symvers`):** `19 398`
- **MODPOST:** `0` errores, `0` símbolos sin resolver, `0` warnings en drivers propios de A23/Khaje (solo warnings `missing MODULE_DESCRIPTION()` preexistentes en módulos genéricos upstream de `defconfig`).

### Módulos propios y de subsistemas A23 verificados (`logs/modules.log`)

| Módulo `.ko` | `vermagic` | Dependencias (`modinfo -F depends`) |
|---|---|---|
| `dispcc-sm6225.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `gpucc-sm6225.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `msm.ko` (incl. `dpu_6_10_sm6225.h`) | `6.6.163-00036-g6583ebc0fce8` | `drm_display_helper,gpu-sched,ocmem,llcc-qcom,drm_dp_aux_bus,mdt_loader` |
| `panel-novatek-nt36672c-pm6585jb3.ko` | `6.6.163-00036-g6583ebc0fce8` | `drm_display_helper` |
| `s2dps01a01.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `s2mu106.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `s2mu106-power.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `hl7132.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `openpower-a23-aux.ko` | `6.6.163-00036-g6583ebc0fce8` | *(ninguna)* |
| `ipa.ko` | `6.6.163-00036-g6583ebc0fce8` | `qmi_helpers,qcom_common,mdt_loader` |
| `qcom_q6v5_pas.ko` | `6.6.163-00036-g6583ebc0fce8` | `qcom_common,qcom_q6v5,mdt_loader,qcom_pil_info,qcom_sysmon` |

### Hashes SHA-256 principales (`ci-artifacts/SHA256SUMS`)

- `Image`: `f4f1a85f9cf353e0d162323c1552017e4d42d5d6a56e0aab1a11345ac0cef6c4`
- `Image.gz`: `7460f1b82a77d44362e5468cb8f812892b52489f89aae3c887003ed50b1dc504`
- `vmlinux`: `d11df9dc32179569a452e3c5936f3d61f6f12298889ddb3a5172268c5cc73224`
- `System.map`: `ac7f6500b7aa28985bbfc413680e2ed69f3d816b3d84fa5387ada085438ad31b`
- `Module.symvers`: `69a87c071ab5b5a61ba11399c9363d1671edc1276f5355d339e744dd5c410375`
- `modules.order`: `a322e78455a6e888ee12abe9cd8447f0dbc00eac21531c13767897dd01db1dd1`
- `modules.builtin`: `be4f6952c3ee32a8c74333684129892294052c34ba4297c2bd3dd01cf9dc6e7d`
- `.config`: `545e9c9d9a97c61f671f7af81cf42fe70c7bdd4311aaffa2f01f30fc884fc007`
- `dtbs/sm6225-samsung-a235m.dtb`: `858d3d834ec3290204898f6ddcbf11823e4c1803009ec7eaca56bf9a1dad3179`
- `dtbs/sm6225-samsung-a235m-e7ti-integrated.dtb`: `c2084ec896485dbfc7563791bf4fa26b76d40fa14ffea8f8e4e2020f4a80e518`
- `dtbs/sm6225-samsung-a235m-e8-base.dtb`: `7f7ee046bdab066920ceb70d7ebe7c9f42c5790280df0129224aea019272f89c`
- `dtbs/sm6225-samsung-a235m-e8-u.dtb`: `c74ec99da21a552d258707ca55709d72e0a1b95d5c997ec880ccd2f215c7909a`
- `dtbs/openufs-a23-experimental.dtb`: `f4c0566c15ebb17773692e90c832851f060ba380f83fc80f17f44ae2b7cb964e`

---

## 4. Validación Device Tree (`dt_binding_check` y `dtbs_check`) y comparación con `47400816731`

### `dt_binding_check` (8/8 PASS, `0` diagnósticos)
- `qcom,dwc3.yaml`, `qcom,usb-snps-femto-v2.yaml`, `qcom,sc8280xp-qmp-ufs-phy.yaml`, `qcom,ufs.yaml`, `samsung,s2mu106.yaml`, `samsung,s2dps01a01.yaml`, `halo,hl7132.yaml`, `samsung,s2mpb03.yaml`: todos `rc=0`, `0` líneas de diagnóstico.

### `dtbs_check` (transparente — `28` diagnósticos `from schema` por DTB vs `27` en `47400816731`)
Aunque `make CHECK_DTBS=y` finaliza con `rc=0`, `dt-validate` reporta `28` diagnósticos `from schema` en los 4 DTBs validados (`a235m`, `e8-base`, `e8-u`, `openufs-a23-experimental`), clasificados honestamente como **diagnósticos de schema pendientes**:
- **Preexistentes de Khaje/SM6115 (heredados de `47400816731`):** `root-node`, `qcom,rpm-proc`/`qcom,glink-rpm-edge`/`qcom,smd-rpm`/`qcom,rpmcc` (`qcom,rpmcc-sm6225` aún no añadido al schema upstream 6.6), `qcom,sc8280xp-qmp-usb3-uni-phy` (`phy@1615000: 'qcom,tcsr-reg'`), `gpu`, `apcs-kpss-global`, `arm,arch_timer_mmio`.
- **Nuevos o modificados por E5–E8:** `qcom,usb-snps-femto-v2` (clock opcional `cfg_ahb` de E5 `03e47f31b`), `qcom,sc8280xp-qmp-ufs-phy` (`qref` de OpenUFS), y `qcom,sm6115-mdss`/`qcom,sm6115-dpu` (compatible `qcom,sm6225-*` y eliminación de `power-domains` sin GDSC en DISPCC).
- Ningún diagnóstico nuevo oculta un fallo de compilación ni altera la estructura válida del FDT; requieren actualización de schemas YAML upstream en una iteración posterior si se persigue `0` diagnósticos `dtbs_check`.
