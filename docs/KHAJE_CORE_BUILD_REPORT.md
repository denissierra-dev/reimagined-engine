# Informe de Compilación y Validación Offline — Khaje Core (Linux 6.6.163)

Fecha: 2026-12-04  
Árbol base: `/home/denissierra/linux-6.6`, rama `linux-6.6.y`, tag `v6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`).  
Rama aislada local: `khaje-core/sm6225-6.6` en worktree `/home/denissierra/KhajeCore-A23/worktrees/linux-6.6` (HEAD `f2b0b8d31`, 12 commits atómicos).  
Repositorio CI remoto: [`https://github.com/denissierra-dev/reimagined-engine`](https://github.com/denissierra-dev/reimagined-engine).

## 1. Resumen de comprobaciones (Local + GitHub Actions)

| Comprobación | Entorno | Resultado | Detalle verificable |
|---|---|---|---|
| `git diff --check` | Local + CI | **PASÓ** | 0 errores de espacios/formato en `linux-6.6.y..HEAD` (12 commits) |
| Kconfig (`merge_config.sh` + `olddefconfig`) | Local + CI | **PASÓ** | 24/24 símbolos Khaje Core resueltos (`SM_GCC_6225=y`, `SM_DISPCC_6225=m`, `SM_GPUCC_6225=m`, `QCOM_CLK_SMD_RPM=y`, `PINCTRL_SM6115=y`, `INTERCONNECT_QCOM_SM6115=y`, `QCOM_MPM=y`, `QCOM_RPM_MASTER_STATS=m`, `QCOM_WDT=y`, `QCOM_TSENS=y`, `QCOM_SCM=y`, `QCOM_SMEM=y`, `QCOM_SMP2P=y`, `QRTR=y`, `QRTR_SMD=y`, `QCOM_Q6V5_PAS=m`, `PHY_QCOM_QMP_UFS=y`, `PHY_QCOM_USB_SNPS_FEMTO_V2=y`, `SCSI_UFS_QCOM=y`, `SERIAL_QCOM_GENI=y`, `REGULATOR_QCOM_SMD_RPM=y`, `QCOM_RPMPD=y`, `ARM_QCOM_CPUFREQ_HW=y`, `QCOM_GPI_DMA=y`) |
| Controladores individuales (23 objetos `.o`) | Local (GCC 16.2.1 aarch64) | **PASÓ** | 0 errores y 0 warnings en `clk-alpha-pll.o`, `gcc-sm6225.o`, `dispcc-sm6225.o`, `gpucc-sm6225.o`, `clk-smd-rpm.o`, `icc-rpm.o`, `sm6115.o`, `phy-qcom-qmp-ufs.o`, `phy-qcom-snps-femto-v2.o`, `pinctrl-sm6115.o`, `irq-qcom-mpm.o`, `rpm_master_stats.o`, `qcom_scm.o`, `smem.o`, `smp2p.o`, `smd-rpm.o`, `rpmpd.o`, `qcom_smd-regulator.o`, `qcom_geni_serial.o`, `qcom-wdt.o`, `tsens.o`, `qcom_q6v5_pas.o`, `net/qrtr/ns.o` |
| Kernel completo `Image` + `modules` ARM64 | GitHub Actions Run [`47280286294`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47280286294) (`ubuntu-24.04`, 25m25s) | **PASÓ** | `Image` (41 MiB), todos los módulos `.ko` in-tree enlazados con `modpost` sin errores (`dispcc-sm6225.ko`, `gpucc-sm6225.ko`, `qcom_q6v5_pas.ko`, `rpm_master_stats.ko`) |
| DTB `qcom/sm6225-samsung-a235m.dtb` (`W=1`) | Local + CI | **PASÓ** | 0 errores y 0 warnings propios en `sm6225.dtsi` y `sm6225-samsung-a235m.dts` (únicos 2 avisos provienen de líneas preexistentes `sm6115.dtsi:1525,1567`) |
| Auditoría estructural de DTB | Local + CI | **PASÓ** | 25 regiones `reserved-memory` verificadas, **0 solapamientos**, `/pmu` ausente, `qcom,msm-id = <0x206 0x10000>`, `qcom,board-id = <0x10022 0x09>`, 13 reguladores PM6125, exclusividad QUPv3 SE (`uart4` único activo, `uart3`/`i2c3`/`spi3` deshabilitados), 150 phandles definidos, 17/17 compatibles clave presentes |
| Validación `dt-schema` (`CHECK_DTBS=y`) | GitHub Actions Run `47280286294` (`dtschema==2023.11`) | **EJECUTADO + BUG DETECTADO Y CORREGIDO** | Detectó que en Linux 6.6 `irq-qcom-mpm.c` exige `reg = <0x0 0x045f01b8 0x0 0x48>` (no `qcom,rpm-msg-ram`) y que `domain-idle-states` espera prefijo `domain-` (`domain-cci-pc`). Corregido en commit `f2b0b8d31` (parche `0012`). Resto de avisos de `dt-schema` son únicamente compatibles SM6225 nuevos aún sin YAML upstream (`samsung,a235m`, `qcom,rpmcc-sm6225`, `qcom,sm6225-ufshc`, `mdss` 4 relojes, etc.) |

## 2. Artefactos y checksums SHA256

### 2.1 Artefactos del build completo en GitHub Actions (Run `47280286294`, artefacto `khaje-core-sm6225-a235m-linux-6.6.163`)

| Artefacto | Tamaño | SHA256 |
|---|---|---|
| `Image` (ARM64 sin comprimir) | 41 MiB | `d82befb8d84a616f5d6087faafdb892097732ff0ad35fe429f8c007b9a9f9366` |
| `sm6225-samsung-a235m.dtb` (commit `f29341f1c`, bit-a-bit idéntico local/CI) | 53 KiB | `38e3078977ddd23ea869b93274fdd7970564dedc058bc97874c870cd660d1e9c` |
| `dispcc-sm6225.ko` | 48 KiB | `005ed6522c54d8bc93ac673bcc73809affece25890e1aaf4d58a2c643d008ca5` |
| `gpucc-sm6225.ko` | 49 KiB | `784541d2ba6b8fe77b80a3aec6cfb73b146afead968a70ebeba52140d4807f6a` |
| `qcom_q6v5_pas.ko` | 128 KiB | `209e116d3c1425fc69bcda8b37bc94103d600df5db9e0bfe3c742a8ba663dec7` |
| `rpm_master_stats.ko` | 38 KiB | `c70b0492e7223d25afaaca1467f891b9b30f10adde2d5d12ae5867bb041ceace` |

### 2.2 DTB actualizado tras corrección MPM Linux 6.6 (`f2b0b8d31`, parche `0012`)

| Artefacto | SHA256 |
|---|---|
| `sm6225-samsung-a235m.dtb` (post-fix `mpm@45f01b8` + `domain-cci-pc`, `W=1` limpio) | `449e4c258b6f3e08bbaccd2ec625bee4b7d3a18ff8d402df7f8b1e88f9046d1e` |

### 2.3 Objetos clave compilados localmente (GCC 16.2.1 aarch64)

- `gcc-sm6225.o`: `dd4852e90ff4203e5210fefa17291d9f9cda898c7a198dc060373e4415ec6e42`
- `dispcc-sm6225.o`: `fdb7fb0f3390c9738267997190c1f5a56ee3fe74b8c9ae0f9a64600ff392ae7b`
- `gpucc-sm6225.o`: `fbd6e62ce00c98e220dbeb4e3aca0f622f6ec2d44ed667f1bc787752fd6fc19d`
- `clk-alpha-pll.o`: `61a3f2b8bab772b034115644f6a76efa807716db310e93989474ff9ae07c4fa6`
- `clk-smd-rpm.o`: `10cc2d35cf247fc363203853f601fce3f6d642f05b14e8348ca7bfe65c1b62b0`
- `sm6115.o` (interconnect): `9f54fae90b28777d6dd1216568bc6f831f85435bbfa79f7693510db6865767c6`
- `phy-qcom-qmp-ufs.o`: `d03153b1fb85d8d7b620947f51920ee7ec695f30289a9a9757d8107416b9408e`
- `net/qrtr/ns.o`: `dfce504e05a1e61dd757322664298a648edbc7e53699a8410d833a7b6ee22938`

## 3. Advertencia de alcance
La compilación exitosa de `Image`, módulos y `sm6225-samsung-a235m.dtb` confirma corrección sintáctica, resolución de símbolos, coherencia de recursos y compatibilidad de APIs con Linux 6.6.163, **pero no equivale a funcionamiento físico en el Samsung Galaxy A23 4G SM-A235M**, que queda pendiente de pruebas autorizadas futuras.

## Compilación Integrada E8 — Misión 7.29 (Run `47694863284`, 2026-12-06)
- **Rama CI:** `ci/a235m-e8-mission-7.29` (`aa903cb`), **Release:** `6.6.163-00036-g6583ebc0fce8`, **Tree:** `1c2a8fcf39058c68fe6432825e68bf7f2a59b7f0`.
- **Resultado:** `build` PASS (`38m46s`, `W=1`, `1 141` `.ko` verificados, `19 398` símbolos en `Module.symvers`, `0` warnings/errores MODPOST propios, `5/5` DTBs), `dt_binding_check` `8/8` PASS (`0` diagnósticos), `dtbs_check` `28` diagnósticos `from schema` documentados.
- **Validación física `E8-BASE` (M7.30):** PASS (`c9308021...`, `120 s`, `0` regresiones vs `E7-TI`).

## Hallazgos físicos sobre artefacto `E8-U` — Misión 7.31 (2026-12-06)
- `boot-e8-u-linux-6.6.img` (`66981a0e...`) arrancó en `+8 s` y validó físicamente el probe de `4807000.phy` (`rc=0`), pero reveló 2 bugs de 1 línea que requieren reconstrucción de `E8-U2` (`sm6225.c:1487` `.name` y upstream `ufs-qcom.c:1069` NULL deref).


---

## Compilación Misión 7.31.1 — `E8-BASE2` / `E8-U2` (Run `47703172899`, 2026-12-06)

- **Workflow / Commit CI:** `ci/a235m-e8-mission-7.29` (`066787427106d8283ebfa44a5b6394a24a9fb4b8`)
- **Kernel release / árbol:** `6.6.163-00038-ga3d3f55a2373` (tree `cb7268c3b8621a18b1aabfc5754fb4c62b2a4b95`, `38` commits sobre `v6.6.163`)
- **Tiempos y `ccache`:** `build` **`6m28s`** (`ccache` `Hits: 7 814 / 8 968 = 87.13 %`, `0.9 / 4.0 GB`); `devicetree` **`3m34s`** (`8/8` `dt_binding_check` `rc=0`, `4/4` `dtbs_check` `rc=0`).
- **Artefactos SHA-256:**
  - `Image`: `0cc5a5bb86c11632d0c4379b5a9df8ad7d97c0888a3f60164f737bfcb8443ad2`
  - `Image.gz`: `fecc303556ff13fd2bf0a3575bb18686fa8d63c1bff3d43bf3d3096347357359`
  - `vmlinux`: `b070e3af164674b498f4dda647d30eca116f229164faa7a86ae1db9ec57db214`
  - `System.map`: `5fea0d5e611bf144b079b454a45f38920de103a43d0164b1900f262e88a15fba`
  - `.config`: `545e9c9d9a97c61f671f7af81cf42fe70c7bdd4311aaffa2f01f30fc884fc007` (idéntica a E8)
  - `Module.symvers`: `69a87c071ab5b5a61ba11399c9363d1671edc1276f5355d339e744dd5c410375` (`19 398` símbolos, idéntico a E8)
  - `boot-e8-base2-linux-6.6.img`: `8243ff9fe30bd0ab7a21dedffbe1787134c949682a3ba599fbc659babe034de5`
  - `boot-e8-u2-linux-6.6.img`: `f26a4684cdd3ec086086211d4dc532eaa030b3965aa4d29baedf7faece76c3d2`


---

## Validación física Misión 7.32 — Run `47703172899` (`E8-BASE2` / `E8-U2`, 2026-12-06)

- Sin recompilación; se validaron físicamente los binarios exactos del run `47703172899` (`6.6.163-00038-ga3d3f55a2373`):
  - `E8-BASE2` (`8243ff9f...`): **PASS** (`uptime 199.01 s`, `6/6` `qnoc-sm6225` `rc=0`, `deferred=0`, `0` regresiones).
  - `E8-U2` (`f26a4684...`): **U1 PASS**, **U2 PARCIAL** (`6/6` binding PASS; `-ENXIO` en `mas 167`/`slv 262` `ap-owned`), **U3 PARCIAL** (`4807000.phy` PASS + `0` Oops en `ufs_qcom_setup_clocks()`; `4804000.ufs` aborta por `-ENXIO`), **U4/U5 NOT VERIFIED**.


---

## Compilación Misión 7.32.1 — `E8-BASE3` / `E8-U3` (Run `47707565329`, 2026-12-06)

- **Commit CI:** `fccc4b48aa4eda3bc60cf52cf6109f869f52a13a` (`ci/a235m-e8-mission-7.29`)
- **Kernel release / árbol:** `6.6.163-00039-g64cc3374f0ba` (tree `038d44a490bc6530021364fe7c7599b1f82840fa`, `39` commits sobre `v6.6.163`)
- **Tiempos y `ccache`:** `build` `9m16s` (`ccache 7 815 / 8 968 = 87.14 %`), `devicetree` `3m32s` (`8/8` `dt_binding_check`, `4/4` `dtbs_check`).
- **SHA-256:** `Image` `f5aaef15...`, `Image.gz` `1527a193...`, `vmlinux` `7d2668cd...`, `System.map` `5e0dc447...`, `boot-e8-base3-linux-6.6.img` `036c759e...`, `boot-e8-u3-linux-6.6.img` `e406dfe2...`.


---

## Validación física Misión 7.33 — Run `47707565329` (`E8-BASE3` / `E8-U3`, 2026-12-06)

- Binarios del run `47707565329` (`6.6.163-00039-g64cc3374f0ba`) validados físicamente en `SM-A235M`:
  - `E8-BASE3` (`036c759e...`): **PASS** (`uptime 172.57 s`, `0` regresiones).
  - `E8-U3` (`e406dfe2...`): **U1 PASS**, **U2 PASS 100 %**, **U3 PARCIAL** (`scsi host0: ufshcd`, `probe=0`, enlace UniPro OK; `NOP OUT failed -11`), **U4/U5 NOT VERIFIED**.


---

## Compilación Misión 7.33.1 — `E8-BASE4` / `E8-U4` (Run `47711774512`, 2026-12-06)

- **Commit CI:** `e2068d1c4910637163344e2ef8ad0a161cf72da2` (`ci/a235m-e8-mission-7.29`)
- **Kernel release / árbol:** `6.6.163-00040-g63ab7e50eab6` (tree `14bbd9db423cfb2efa14213879308ab0c6e33e9b`, `40` commits sobre `v6.6.163`)
- **Tiempos y `ccache`:** `build` `6m35s` (`ccache 7 818 / 8 968 = 87.18 %`), `devicetree` `3m32s` (`8/8` `dt_binding_check`, `4/4` `dtbs_check`).
- **SHA-256:** `Image` `0831d6fb...`, `Image.gz` `1d20502b...`, `vmlinux` `ed1debe9...`, `boot-e8-base4-linux-6.6.img` `570298aa...`, `boot-e8-u4-linux-6.6.img` `c9a80288...`.


---

## Validación física Misión 7.34 — Run `47711774512` (`E8-BASE4` / `E8-U4`, 2026-12-06)

- Binarios del run `47711774512` (`6.6.163-00040-g63ab7e50eab6`) validados físicamente en `SM-A235M`:
  - `E8-BASE4` (`570298aa...`): **PASS** (`uptime 130.20 s`, `0` regresiones).
  - `E8-U4` (`c9a80288...`): **U1–U5 PASS COMPLETO** (`iommu group 1` SID `0x100`, `NOP IN` OK, `6/6` LUNs `KM5P9001DM-B424` exactos vs `4.19.157`, `78` particiones GPT en solo lectura).


---

## Empaquetado Misión 7.35 — `E8-U4-RO` (2026-12-06)

- Reutiliza **exactamente** el kernel `6.6.163-00040-g63ab7e50eab6` (`1d20502b...`), DTB `E8-U4` (`7e9f0e20...`) y DTBO `E3-G` (`2758b258...`) del run `47711774512`, cambiando únicamente el initramfs a `initramfs-e6-ufs-ro.cpio.gz` (`05b01782...`).
- `boot-e8-u4-ro-linux-6.6.img`: `67acb25fa613bc3fb2fab8b59974610d6265f2af831227debb7b4323fc311134` (`14 970 880 B`, `libufdt` PASS).


---

## Validación física Misión 7.35.1 — `E8-U4-RO` (`12 min`, 2026-12-06)

- Validado físicamente `boot-e8-u4-ro-linux-6.6.img` (`67acb25f...`) sobre kernel `6.6.163-00040-g63ab7e50eab6` (`47711774512`): **R1 PASS**, **R2 PASS (`216/216` SHA-256 `MATCH`)**, **R3 PARCIAL** (estabilidad `720.54 s` / `32.8–42.0 °C` PASS + hallazgo UIC `0x42` recurrente en salida de Hibern8), **R4 PASS** (`6/6` GPT post-restauración idénticos).


---

## Compilación y Empaquetado Misión 7.35.2 — `E8-U5-RO` (2026-12-06)

- **CI run `47720357934`** (`ci_commit=e5cfc7085198692e27290b4aaad6903e18d28d79`, `kernel_tree=335eb37c0a94c5db2d81e3d3b8c728da31d91273`, 41 parches sobre `v6.6.163`):
  - `kernel_release=6.6.163-00041-g660740a487d2`, `1 141` módulos, `19 398` símbolos exportados.
  - `Image` (`4c321804...`), `Image.gz` (`6db03809...`), `vmlinux` (`86e7767c...`), `System.map` (`d6dd8c0e...`), `Module.symvers` (`69a87c07...`), `.config` (`545e9c9d...`).
  - **5/5 DTBs idénticos byte a byte** a M7.33.1 (`E8-U4`), `8/8` `dt_binding_check` (`rc=0`), `4/4` `dtbs_check` (`rc=0`).
- **Empaquetado `E8-U5-RO`:** reutiliza exactamente `sm6225-samsung-a235m-e8-u4-symbols.dtb` (`7e9f0e20...`), `initramfs-e6-ufs-ro.cpio.gz` (`05b01782...`) y `dtbo-control-e3-g.img` (`2758b258...`).
  - `boot-e8-u5-ro-linux-6.6.img`: `28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a` (`unpack_bootimg` + `cmp` + `fdtoverlay` + `libufdt` A12/A15 `rc=0`).


---

## Validación Física Misión 7.35.3 — `E8-U5-RO` (`734.91 s`, `OPENUFS-STABLE-GO = GO`, 2026-12-06)

- Validado físicamente `boot-e8-u5-ro-linux-6.6.img` (`28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a`) + `dtbo-control-e3-g.img` (`2758b258...`) sobre kernel `6.6.163-00041-g660740a487d2` (run `47720357934`): **S1 PASS**, **S2 PASS**, **S3 PASS (`252/252` SHA-256 `MATCH`, `695.44 s` en `HIBERN8`, `0` UIC, `0` `host_reset`, `30.8–35.9 °C`)**, **S4 PASS (`6/6` GPT post-restauración idénticos)**. Congelado como primera referencia estable OpenUFS RO.


---

## Compilación y Empaquetado Misión 7.36 — `E8-D` y `E8-DU` (2026-12-06)

- **CI run `47727170811`** (`ci_commit=cc5dbfc1f8b5e1b002f265d2d9e3b8ca0da18263`, `kernel_tree=1fb96c29128703eced648c20d21ef4f60ed9cd28`, `45` parches sobre `v6.6.163`):
  - `kernel_release=6.6.163-00045-g4e1d0d8663f9`, `1 130` módulos, `19 398` símbolos exportados.
  - `Image` (`451cbe00...`), `Image.gz` (`6503f5fd...`), `vmlinux` (`e1dd270d...`), `System.map` (`5fd7c5bc...`), `Module.symvers` (`3b41e4b9...`), `.config` (`8791f207...`).
  - `8/8` `dt_binding_check` (`rc=0`), `6/6` `dtbs_check` (`rc=0`, `e8-d` y `e8-du` con `diag:2`, cero diagnósticos nuevos).
- **Candidatos offline (`unpack_bootimg` + `cmp` + `fdtoverlay` + `libufdt` A12/A15 = `rc=0`):**
  - `boot-e8-d-linux-6.6.img`: `6a4380321e7b8cf24698a1b23113b93a8255a09295c65284ab5fa262511c1cb5`
  - `boot-e8-du-ro-linux-6.6.img`: `0a6e74611b00df3241cec4b7a2bf7f187fadc0d70297a2cb7e306fa434d0b76f`


---

## Actualización Misión 7.37 — Compilación CI y Candidato Congelado `E8-D-DRM-DIAG7` (2026-12-06)

- **CI run `47743130230`** (`ci/a235m-e8-mission-7.29`, HEAD `d2fe976`, `50` parches sobre `6.6.163`): `build: success` (`6m35s`), `devicetree: success` (`3m9s`, `8/8` `dt_binding_check`, `6/6` `dtbs_check`, `0` warnings `W=1`).
- **Artefactos congelados de `E8-D-DRM-DIAG7` (`OPENDISPLAY-A23-FIRST-LIGHT-GO = GO`):**
  - `boot-e8-d-drm-diag7-linux-6.6.img`: `51c5f1e3e2ed247bea02179b76eb61f0b7bac4167a0628bcda0edf272967c1ef`
  - `Image.gz` (`6.6.163-00050-gaf82a779478f`): `23388d05541749a3c769b898a2fb379e2c0aaa536eb01e189e3ed872a015e354`
  - `sm6225-samsung-a235m-e8-d-drm-diag3-symbols.dtb`: `3fea0c11f3c36be6ec4fddf037683321e9c8e205242a82d7721334c5f04ee261`
  - `initramfs-e6-drm-diag3.cpio.gz`: `b0bb12f47dbc959abda755ef5c54db53cd95f496c281a2843fe08a8328f7be8b`
  - `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Candidatos previos preservados intactos:** `E8-U5-RO` (`28c450c2...`), `E8-D-DRM-DIAG1..DIAG6`.


---

## Actualización Misión 7.38 — Candidato Congelado `E8-DU-STABLE` (2026-12-06)

- **Artefactos congelados de `E8-DU-STABLE` (`OPENDISPLAY-OPENUFS-COEX-GO = GO`, `C1`–`C11` `PASS`):**
  - `boot-e8-du-stable-linux-6.6.img`: `d3f1e6a37dc10429b54c7e0b67417a73b2d16d5e02bec67cc8ed380c6b124829`
  - `Image.gz` (`6.6.163-00050-gaf82a779478f`): `23388d05541749a3c769b898a2fb379e2c0aaa536eb01e189e3ed872a015e354`
  - `sm6225-samsung-a235m-e8-du-stable-symbols.dtb`: `c4d4a651b51e482aa3cbcb787469e5eb524481bb7399ac2cd8cc56ee3c12f0c9` (`fdtoverlay` + `libufdt` A12/A15 `PASS`)
  - `initramfs-e6-drm-diag3.cpio.gz` (`6/6` cmds): `b0bb12f47dbc959abda755ef5c54db53cd95f496c281a2843fe08a8328f7be8b`
  - `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
- **Candidatos previos preservados intactos:** `E8-U5-RO` (`28c450c2...`), `E8-D-DRM-DIAG1..DIAG7` (`51c5f1e3...`).


---

## Actualización Misión 7.39 — Integración Offline OpenTouch-A23 y Candidato `E8-DUT-FT1` (2026-12-10)

- **CI run `48714636088`** (`ci/a235m-e8-mission-7.39`, HEAD `e6da926`, worktree kernel `khaje-core/sm6225-6.6-e8-touch` HEAD `ce4e22f82`, `55` parches `0001`–`0055` sobre `6.6.163`):
  - `build`: **`success`** (`53m20s`, `ccache` poblado `0.9 GB` / `8 958` llamadas), `kernel_release = 6.6.163-00055-g68b2673f4f0e`, `modules_count = 1130`, `exported_symbols = 19400`, `KCONFIG AUDIT PASSED (50 =y, 7 =m, 4 ICE unset)`, `NT36672C core tests: PASS`, **`0` warnings `W=1`** en OpenTouch/OpenDisplay, `7/7` símbolos OpenTouch/notificador presentes en `System.map`.
  - `devicetree`: **`success`** (`4m16s`), **`9/9` `dt_binding_check` `rc=0`** (`novatek,nt36672c-spi`), **`7/7` `dtbs_check` `rc=0`** (`0` diagnósticos en `spi0`/`touchscreen@0`).
- **Artefactos offline `E8-DUT-FT1` (sin firmware privado en Git/GitHub; `unpack_bootimg` 3/3 `MATCH`, `fdtoverlay` + `libufdt` A12/A15 + Samsung-legacy `repro_harness_dbg`/`ubsan_mem` `PASS`, `slack = +3 870 B`):**
  - `boot-e8-dut-ft1-nofw-linux-6.6.img`: `bf5c4fc115b5edc02c7af3681f74780776af3f687afae22c2fefd85acf42f34e` (`15 388 672 B`)
  - `Image.gz` (`6.6.163-00055-g68b2673f4f0e`): `355dc21c7a592f4eefbae8d44b7c6c7c59f93854f9154801eac624259d4c4918` (`15 268 115 B`)
  - `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb`: `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6` (`81 280 B`)
  - `initramfs-e6-drm-touch-diag4-nofw.cpio.gz` (`9/9` cmds, `62/62` tests host): `ebe9c70c9f9216029d165dff82406e4c455a5669a0665e929ccda30e54d9ed0d` (`32 130 B`)
  - `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` (`4 096 B`)
- **Staging privado local (pendiente de autorización expresa):** `stage_private_fw_initramfs.sh` validado en dry-run contra `/mnt/khaje-linux/home/kernel-4.19.157/firmware/tsp_novatek/nt36672_a23_csot.bin` (`139 264 B`, `3f5b36e3aeac67a0a3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`).
- **Referencias congeladas verificadas bit-a-bit (`6/6 EXACT MATCH`):** `E8-DU-STABLE` (`d3f1e6a3...`), `E8-D-DRM-DIAG7` (`51c5f1e3...`), `E8-U5-RO` (`28c450c2...`), Stock `boot.img` (`fdf58351...`), Stock `dtbo.img` (`9d490f7e...`), `dtbo-control-e3-g.img` (`2758b258...`).


---

## Actualización Misión 7.39.1 — Prueba Física Controlada `E8-DUT-FT1` (2026-12-11)

- **Candidato privado local probado (`1` único flasheo autorizado, nunca subido a Git/GitHub):**
  - `boot-e8-dut-ft1-private-linux-6.6.img` (`15 458 304 B`): `2404db61566fa7122682ac694168cd353a0bd9de48ae4d38298d2ea273bb6562`
  - `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`99 616 B`, `E6-DRM-TOUCH-DIAG4.1` con DRM master compartido y `panel_cycle`, `62/62` host tests `PASS`): `3f62727c8e1ef80f9b3a364da9f51ef28477f64a46b099ebbe94ee5db9928ad2`
  - Firmware local verificado: `/mnt/khaje-linux/home/kernel-4.19.157/firmware/tsp_novatek/nt36672_a23_csot.bin` (`139 264 B`, SHA-256 auténtico `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee`)
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - Validaciones preflight sobre el DTB desempaquetado: `unpack_bootimg` `3/3` `MATCH`, `fdtoverlay` + `libufdt` A12/A15 + Samsung-legacy `repro_harness_dbg`/`ubsan_mem` `PASS` (`slack = +3 870 B`), `28/28` SHA-256 verificados.
- **Resultado físico:** `FT1–FT5`, `FT7`, `panel_cycle 1`, coexistencia Display `89.958 Hz` + UFS RO `6/6` (`18/18` `MATCH`) y recuperación Stock `4.19.157-perf` (`BOOT`/`DTBO`/`6/6` GPT `MATCH`) = **`PASS`**; **`FT6` = `FAIL`** con causa raíz 100 % aislada en `novatek-nt36672c-spi.c:403` (`nvt_verify_hw_crc()` leyendo registros solo-bootloader `0x3F1xx` después de que `nvt_check_reset_state()` ya había arrancado el firmware en SRAM).


---

## Actualización Misión 7.39.2 — Parche `0056` y Candidato Offline Privado `E8-DUT-FT2` (2026-12-11)

- **CI run `48726546593`** (`ci/a235m-e8-mission-7.39`, HEAD `8c05d9f`, worktree kernel `khaje-core/sm6225-6.6-e8-touch` HEAD `d73a31cd4`, `56` parches `0001`–`0056` sobre `6.6.163`):
  - `build`: **`success`** (`7m16s` con `ccache` `87.25 %` direct hits `7 816 / 8 958`), `kernel_release = 6.6.163-00056-gbeac3603fd40`, `1156/1156` `SHA256SUMS` `OK`, `0` warnings `W=1`, `NT36672C core tests: PASS` (4 suites de regresión + ESD handshake + binario real), `7/7` símbolos parche `0056` en `System.map`.
  - `devicetree`: **`success`** (`4m47s`), `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`.
- **Candidato privado local `E8-DUT-FT2` (solo en host `/mnt/khaje-linux`, nunca en Git/GitHub, NO flasheado):**
  - `boot-e8-dut-ft2-private-linux-6.6.img` (`15 462 400 B`): `c074046118c5dd835f6d9452d7b81c53f57a0fdf6e94e17ca8a82543207ff48b`
  - `Image.gz` (`6.6.163-00056-gbeac3603fd40`, `15 272 346 B`): `adc87f668273bef020ad565b8fa14b2ec9f244a4c2f863867756a5b6f28bee74`
  - `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`99 616 B`, `nt36672_a23_csot.bin` `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` verificado): `3f62727c8e1ef80f9b3a364da9f51ef28477f64a46b099ebbe94ee5db9928ad2`
  - `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` (`81 280 B`): `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6`
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - Validaciones offline: `unpack_bootimg` `3/3` `MATCH`, `fdtoverlay` + `libufdt` A12 (`0.000723 s`) + A15 (`0.000862 s`) + Samsung-legacy `repro_harness_dbg`/`ubsan_mem` `PASS` (`slack = +3 870 B`), `20/20` SHA-256 verificados, `9/9` referencias congeladas `EXACT MATCH`.


---

## Actualización Misión 7.39.3 — Validación Física Controlada `E8-DUT-FT2` (2026-12-11)

- **Prueba física única ejecutada:** `boot-e8-dut-ft2-private-linux-6.6.img` (`c0740461...`) + `dtbo-control-e3-g.img` (`2758b258...`), `6.6.163-00056-gbeac3603fd40`, `uptime = 230.83 s`, brillo `76/255` (~30 %), `display-thermal = 35.1 °C`.
- **Resultado físico:** `FT1–FT5` + ejecución real en SRAM confirmada (`FWINFO` leído de `0x22D78`: **`ver=0xa0 ~ver=0x5f x=1080 y=2520`**, `100 %` idéntico a Stock `4.19.157` `reset_klog.log:14572`, `gated=1`), OpenDisplay `89.883 Hz` (`0` `DSI_ERR`), OpenUFS RO `6/6` (`18/18` `MATCH`), `0` SMMU, `0` deferred. `FT6` rechazó `FWINFO` solo por la comprobación añadida `0xa0 != 0x12` (que Samsung `nt36xxx.c:983` no realiza). Recuperación Stock `4.19.157-perf`: `100 % PASS` (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `pstore=0`, `15/15` SHA-256).


---

## Actualización Misión 7.39.4 — Parche `0057` y Candidato Offline Privado `E8-DUT-FT3` (2026-12-11)

- **CI run `48859499550`** (`ci/a235m-e8-mission-7.39`, HEAD `4d4189c`, worktree kernel `khaje-core/sm6225-6.6-e8-touch` HEAD `8a4c500ed`, `57` parches `0001`–`0057` sobre `6.6.163`):
  - `build`: **`success`** (**`4m11s`** con `ccache` `87.25 %`), `kernel_release = 6.6.163-00057-g57499b1ae3bf`, `1156/1156` `SHA256SUMS` `OK`, `0` warnings `W=1`, `NT36672C core tests: PASS` (incl. `0xA0/0x5F` + límites `Y=2408/2409/2520/2521` + multitáctil 10 dedos), `7/7` símbolos en `System.map`.
  - `devicetree`: **`success`** (`5m45s`), `9/9` `dt_binding_check`, `7/7` `dtbs_check`.
- **Candidato privado local `E8-DUT-FT3` (solo en host `/mnt/khaje-linux`, nunca en Git/GitHub, NO flasheado):**
  - `boot-e8-dut-ft3-private-linux-6.6.img` (`15 458 304 B`): `4aa932cd591b63cb6ac1c8a607d0e65430d288cbe66db1199e61924bfd7bea4b`
  - `Image.gz` (`15 269 024 B`): `9e15f019879fdce2034eacbdbecff6f8b3ad32e0d1cb53e439bd493941da0941`
  - `initramfs-e6-drm-touch-diag4-private.cpio.gz` (`99 616 B`): `3f62727c8e1ef80f9b3a364da9f51ef28477f64a46b099ebbe94ee5db9928ad2`
  - `sm6225-samsung-a235m-e8-dut-ft1-symbols.dtb` (`81 280 B`): `0edfe9ce8b4dcc836b3985837719bf879da864f26586f078eb7ac750e59664b6`
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - Validaciones offline: `unpack_bootimg` `3/3` `MATCH`, `4/4` motores overlay `PASS` (`slack = +3 870 B`), `19/19` SHA-256 `OK`, `10/10` referencias congeladas `MATCH`.
