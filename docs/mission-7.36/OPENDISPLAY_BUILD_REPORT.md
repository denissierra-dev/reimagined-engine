# OpenDisplay Build & Schema Validation Report — Misión 7.36

- **GitHub Actions Run:** `47727170811` (`build`: `success` en `19m31s`, `devicetree`: `success` en `4m33s`)
- **Commit CI (`ci/a235m-e8-mission-7.29`):** `cc5dbfc1f8b5e1b002f265d2d9e3b8ca0da18263` (`45` parches sobre `v6.6.163`)
- **Kernel release:** `6.6.163-00045-g4e1d0d8663f9`
- **Tree SHA verificado:** `1fb96c29128703eced648c20d21ef4f60ed9cd28`

---

## 1. Commits independientes añadidos sobre `E8-U5-RO` (41 → 45 parches)

| Parche | Commit (`khaje-core/sm6225-6.6-e8`) | Descripción |
|---|---|---|
| `0042` | `53f60e7dd` | `clk: qcom: dispcc-sm6225: add hardware-verified MDSS_GDSC at 0x1004` |
| `0043` | `71249f8b2` | `drm/msm/dpu: sm6225: set qseed_type to DPU_SSPP_SCALER_QSEED3LITE` |
| `0044` | `b51e7d249` | `drm/panel: nt36672c-pm6585jb3: fix regulator names and trim leading spaces before W 0x11` |
| `0045` | `8af4bedec` (enmendado con `QCOM_OCMEM=y`/`QCOM_LLCC=y`) | `arm64: dts/configs: sm6225: wire OpenDisplay power rails, built-in DRM/KMS, and E8-D/E8-DU candidates` |

---

## 2. Productos de compilación, ABI, módulos y símbolos

| Producto | SHA-256 | Verificación |
|---|---|---|
| `Image` | `451cbe0038bf19d44c8fcae7b2937a230ff8f0248c1328f4557ff7671cf5898f` | PASS |
| `Image.gz` | `6503f5fd79ab8f4bfa516264ff9f31db9d5ea35c66a97779eb1e84d6b21677d2` | PASS |
| `vmlinux` | `e1dd270d6f30c4d5a29000cd81938514e1b63c6f47a6de337644ba90dad942c2` | PASS |
| `System.map` | `5fd7c5bc0ba20cd69ab631ea0b3360b2c3f7efe6717d9dbd67cb45dff89558fd` | PASS |
| `Module.symvers` | `3b41e4b9ec63c0c5f34c3b1da6b559c5dac48fb44192eee265a12f2acddc4623` | `19 398` símbolos exportados (ABI intacta) |
| `.config` | `8791f2070d2b01184259c6f84644798a891fabc3511353347799cb07dddecc6b` | `DRM_MSM=y`, `SM_DISPCC_6225=y`, `NT36672C=y`, `S2DPS01A01=y`, `SIMPLEDRM=n`, `FB_SIMPLE=n`, `UFS_CRYPTO=n` |
| Módulos `.ko` | `1 130` módulos AArch64 (`vermagic` 100 % consistente) | `-11` respecto a `1 141` por promoción a built-in (`=y`) de OpenDisplay + deps |

### Símbolos built-in verificados en `vmlinux`
- `disp_cc_sm6225_probe` (`ffff800080757614`)
- `dpu_sm6225_cfg` (`ffff8000816c6ae8`)
- `nt36672c_probe` (`ffff8000809a9ffc`)
- `s2dps01a01_configure` (`ffff80008068c688`) y `s2dps01a01_probe` (`ffff80008068c77c`)
- `ufs_qcom_setup_clocks` (`ffff800080ea8ac8`) y `ufs_qcom_suspend` (`ffff800080ea990c`) — parche `0041` intacto.

---

## 3. Validación DT Schema (`dt_binding_check` + `dtbs_check`)

- **`dt_binding_check`:** **`8/8` `rc=0`** (`dwc3`, `usb-snps-femto-v2`, `qmp-ufs-phy`, `qcom,ufs`, `s2mu106`, `s2dps01a01`, `hl7132`, `s2mpb03`).
- **`dtbs_check`:** **`6/6` `rc=0`**, **cero diagnósticos nuevos** respecto al baseline `E8-U5-RO`:
  - `sm6225-samsung-a235m`: `rc:0, diag:3` (sin cambios)
  - `sm6225-samsung-a235m-e8-base`: `rc:0, diag:2` (sin cambios)
  - `sm6225-samsung-a235m-e8-u`: `rc:0, diag:2` (sin cambios)
  - **`sm6225-samsung-a235m-e8-d`: `rc:0, diag:2`**
  - **`sm6225-samsung-a235m-e8-du`: `rc:0, diag:2`**
  - `openufs-a23-experimental`: `rc:0, diag:2` (sin cambios)
