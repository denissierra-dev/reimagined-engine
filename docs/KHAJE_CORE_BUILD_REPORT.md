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


---

## Actualización Misión 7.39.13 — Reconstrucción FT7-B (`0001`–`0060`) y OpenTouch Runtime Activation Audit (2026-12-12)

- **Worktree aislado reconstruido:** `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-ft7b` (rama `khaje-core/sm6225-6.6-e8-ft7b-ref`, parches `0001`–`0060` sobre Linux `6.6.163` `e2bb30811`). Árbol Git verificado bit-a-bit contra CI [`48944457260`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/48944457260): **`8c839a69d2c91e3481088082369a95ee6c1a605b` (`EXACT PASS`)**.
- **Sin compilación ni flasheo durante Misión `7.39.13`:** No se creó ni compiló el parche `0061`; se preservaron intactas todas las referencias congeladas (`E8-U5-RO`, `E8-D-DRM-DIAG7`, `E8-DU-STABLE`) y el candidato vigente privado `E8-DUT-FT7` (`e2476641...`).
- **Hash verificado del firmware privado local (`nt36672_a23_csot.bin`):** `3f5b36e3aeac67a0b3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` (`...67a0b3bc...`, nunca publicado en Git/CI).
- **Verificación criptográfica Stock `4.19.157-perf` completada (SELinux `Enforcing` intacto):** `BOOT` (`fdf58351...`), `DTBO` (`9d490f7e...`), `/proc/reset_reason = MPON` y `6/6` prefijos GPT `sda`–`sdf` = **`EXACT MATCH`**.


---

## Actualización Misión 7.39.14 — Parche `0061` y Candidato Offline Privado `E8-DUT-FT8-A` (2026-12-12)

- **CI run [`49053747803`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49053747803)** (`ci/a235m-e8-mission-7.39.14-ft8a`, HEAD `d14e16a7`, rama kernel `khaje-core/sm6225-6.6-e8-ft8a`, `61` parches `0001`–`0061` sobre `6.6.163`, tree `adbf9a83515dcb26afc6ee1004040b0125d89dd8`):
  - `build`: **`success`** (`45m22s`), `kernel_release = 6.6.163-00061-g54837e7ba0c8`, `1 130` módulos, `19 400` símbolos, `0` warnings `W=1` en OpenDisplay/OpenTouch, `8/8` símbolos verificados en `System.map`, `NT36672C core tests: PASS`.
  - `devicetree`: **`success`** (`4m44s`), `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`, DTB CI **`EXACT MATCH` bit-a-bit con FT7-B** (`667d4a3d...`).
- **Candidato privado local `E8-DUT-FT8-A` (estrictamente en host `/mnt/khaje-linux`, nunca en Git/GitHub, NO flasheado):**
  - `boot-e8-dut-ft8a-private-linux-6.6.img` (`15 466 496 B`): **`fab8766370c0f701dd9b17f002055391e456768ce598ada6d10cb62dbd5623b6`**
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - `Image.gz` (`15 275 788 B`): `cf143c2a96ea8376c4e218a6c05b0d75f919c11b81872e5c2ff01a5bf79c1d80`
  - Validaciones offline: `unpack_bootimg` `3/3` `MATCH`, `fdtoverlay` + `libufdt` A12/A15 + Samsung legacy `dbg`/`ubsan_mem` **`PASS` (`slack = +3 870 B`)**, `6/6` referencias congeladas y Stock intactas.


---

## Actualización Misión 7.39.15 — Validación Física `E8-DUT-FT8-A` y Recuperación Stock (2026-12-12)

- **Flasheo único controlado (`BOOT` `fab87663...` + `DTBO` `2758b258...`, sin `--repartition`):** `PASS` en primer intento; arrancó `Linux 6.6.163-00061-g54837e7ba0c8` en `8.5 s` con brillo ~30 % (`bl_set 76`).
- **Resultados físicos (`first-boot/mission-7.39.15/`):**
  - Cronología TDDI del Parche `0061` confirmada en hardware: `prepare` (`1.544045 s`) → `dpu_encoder_virt_atomic_enable()` → `enable` (`1.544172 s`, `+126 µs`) → descarga FW Novatek (`2.002..2.210 s`) → `fb0` (`2.342 s`).
  - OpenDisplay `90 Hz` (`drm_pattern` `180/180` vblanks `89.995 Hz`, `drm_penguin` `335` frames), OpenUFS RO (`6/6` LUNs `18/18` SHA-256 `MATCH`, `0` fallos SMMU), térmica `33.6–35.9 °C`, `pstore` vacío: **`PASS`**.
  - OpenTouch-A23 (`touch_test 60` + `gpio34_capture 2000 1000` bajo contacto físico confirmado): **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `0` transiciones TLMM, `RESET_STATE` fijo en `0xA0` de `2.2 s` a `224.2 s`).
- **Recuperación Stock `4.19.157-perf` verificada por KernelSU (SELinux `Enforcing` intacto):** `BOOT` (`fdf58351...`), `DTBO` (`9d490f7e...`), `/proc/reset_reason=MPON`, `pstore` vacío, **`6/6` prefijos GPT `sda`–`sdf` `EXACT MATCH`** y `NVT-ts` (`msmgpio 34`) activo con `11` IRQs.


---

## Actualización Misión 7.39.16 — Parche `0062` (`spi-geni-qcom.c`) y Candidato Privado `E8-DUT-FT9` (2026-12-12)

- **CI run [`49060768131`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49060768131)** (`ci/a235m-e8-mission-7.39.16-ft9`, HEAD `8be50482`, rama kernel `khaje-core/sm6225-6.6-e8-ft9`, parches `0001`–`0062`, tree `68c2b2431e597c6a6d6dc53655586f8c501e89b7`):
  - `build`: **`success`** (`33m0s`), `kernel_release = 6.6.163-00062-gbfc6257067d7`, `1 130` módulos, `19 400` símbolos, **`0` warnings `W=1`** en `spi-geni-qcom.c`/`gpi.c`/OpenDisplay/OpenTouch, `NT36672C core tests: PASS`.
  - `devicetree`: **`success`** (`3m57s`), `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`, DTB CI **`EXACT MATCH` bit-a-bit con FT7-B y FT8-A**.
- **Candidato privado local `E8-DUT-FT9` (estrictamente host privado, NO flasheado):**
  - `boot-e8-dut-ft9-private-linux-6.6.img` (`15 466 496 B`): **`e767f7c2b2a8c7aaf976f20c2a6f533dd9173c461a9d19ce7e400fcc358eefd3`**
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - `Image.gz` (`15 275 622 B`): `2e64c81087d15134ea0ba441af3986cdc1632629f3022b50ffb47c3acec708de`
  - Validaciones offline: `unpack_bootimg` `3/3` `EXACT MATCH`, `fdtoverlay` + `4/4` motores `libufdt` **`PASS` (`slack = +3 870 B`)**, `6/6` referencias congeladas y Stock intactas.


---

## Actualización Misión 7.39.17 — Validación Física `E8-DUT-FT9` y Recuperación Stock (2026-12-12)

- **Flasheo único controlado (`BOOT` `e767f7c2...` + `DTBO` `2758b258...`, sin `--repartition`):** `PASS` en primer intento; `Linux 6.6.163-00062-gbfc6257067d7`, brillo ~30 % (`bl_set 76`).
- **Resultados físicos (`first-boot/mission-7.39.17/`):**
  - **Parche `0062` (`spi-geni-qcom.c`):** `0` errores, `0` timeouts, `0` residuos DMA (`residue == 0` en `tx_desc` + `rx_desc` con `TRE_RX_LEN` poblado); sin embargo, `nvt_probe packet` (`108 B`, `5.95 ms`) reprodujo el patrón `6 × 18 B`, descartando `TRE_RX_LEN=0` / carrera TX-RX como causa de dicho patrón.
  - **OpenDisplay `90 Hz` (`90.059 Hz`, `drm_penguin` `335` frames), OpenUFS RO (`6/6` LUNs `MATCH`), térmica (`31.6–34.3 °C`), `pstore` vacío:** **`PASS`**.
  - **OpenTouch (`touch_test 60`, contacto confirmado):** **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `GPIO34` `input=1`, `RESET_STATE=0xA0` hasta `t=296.7 s`). **Escenario B con matiz E**; propuesta FT10 (`0063` post-primer `VBLANK`) redactada sin implementar.
- **Recuperación Stock `4.19.157-perf` verificada por KernelSU (`SELinux Enforcing`):** `BOOT` (`fdf58351...`), `DTBO` (`9d490f7e...`), `MPON`, `pstore` vacío, **`6/6` GPT `EXACT MATCH`** y `NVT-ts` activo (`889` IRQs).


---

## Actualización Misión 7.39.18 — Parche `0063` (Sincronización `VBLANK` Real) y Candidato Privado `E8-DUT-FT10` (2026-12-12)

- **CI run [`49065470703`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49065470703)** (`ci/a235m-e8-mission-7.39.18-ft10`, HEAD `b5dbd45a`, rama/etiqueta kernel `e8-dut-ft10`, parches `0001`–`0063`, tree `26623e6adfedc0fff343eba24f54396157f55c87`):
  - `build`: **`success`** (`32m40s`), `kernel_release = 6.6.163-00063-g3a3757117d6a`, `1 130` módulos, `19 402` símbolos, **`0` warnings `W=1`** en `0063`/`0062`/OpenDisplay/OpenTouch, `8/8` símbolos verificados, `NT36672C core tests: PASS`.
  - `devicetree`: **`success`** (`3m56s`), `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`, DTB CI **`EXACT MATCH` bit-a-bit con FT9**.
- **Candidato privado local `E8-DUT-FT10` (estrictamente host privado, NO flasheado):**
  - `boot-e8-dut-ft10-private-linux-6.6.img` (`15 466 496 B`): **`c09489e42b0976e074d786c74ebfea92773d240af32a0590494d5a8623c27c37`**
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - `Image.gz` (`15 276 318 B`): `62d34c4a42c617db650afc95973621b0c78567237fe2e8a9be8a6684432e62f1`
  - Validaciones offline: `unpack_bootimg` `3/3` `EXACT MATCH`, `fdtoverlay` + `4/4` `libufdt` **`PASS` (`slack = +3 870 B`)**, `6/6` referencias congeladas y Stock intactas.
- **Optimización CI/ramas adoptada:** etiquetas Git `e8-dut-ft7b`..`e8-dut-ft10` creadas sin borrar ramas históricas; reutilización de `ci/a235m-e8-mission-7.39.18-ft10` en FT11+ para aprovechar la caché `ccache` caliente en GitHub Actions.


---

## Actualización Misión 7.39.19 — Validación Física `E8-DUT-FT10` y Recuperación Stock (2026-12-12)

- **Flasheo único controlado (`BOOT` `c09489e4...` + `DTBO` `2758b258...`, sin `--repartition`):** `PASS`; `Linux 6.6.163-00063-g3a3757117d6a`, brillo ~30 % (`bl_set 76`).
- **Resultados físicos (`first-boot/mission-7.39.19/`):**
  - **Parche `0063` (`VBLANK` real):** cronología confirmada con `0` timeouts (`prepare` `1.5617 s` → `enable` `1.5618 s` → `enable_timing(1)` `1.5714 s` → `vblank_seq=2` `1.5717 s` → `fb0` `1.6845 s` → `SRAM download start` `2.0181 s` `+446 ms` después → `boot-ready` `3.0260 s` → `IRQ 89` `3.0261 s`).
  - **OpenDisplay `90 Hz` (`89.875 Hz`, `drm_penguin` `335` frames), OpenUFS RO (`6/6` `MATCH`), térmica (`31.2–33.2 °C`), `0` errores DMA/SMMU/DSI:** **`PASS`**.
  - **OpenTouch (`touch_test 60`, confirmación física en tiempo real):** **`FAIL_NO_CONTACTS`** (`0` eventos, `irq_delta=0`, `GPIO34 input=1`, `RESET_STATE=0xA0` hasta `193.08 s`, patrón `6 × 18 B` persistente). Sin Parche `0064`; diseñada investigación **`OpenTouch-SamsungREF`** (`OPENTOUCH_SAMSUNG_REF_PROPOSAL.md`).
- **Recuperación Stock `4.19.157-perf` verificada por KernelSU (`SELinux Enforcing`):** `BOOT` (`fdf58351...`), `DTBO` (`9d490f7e...`), `MPON`, `pstore` vacío y **`6/6` GPT `EXACT MATCH`**.


---

## Actualización Misión 7.39.20 — Diseño `OpenTouch-SamsungREF` (REF0/REF1/REF2, sin compilar ni flashear) (2026-12-12)

- **Auditoría REF0 (`nt36523_spi`, `10` archivos / `15 195` líneas):** dependencias clasificadas y documentadas en `first-boot/mission-7.39.20/SAMSUNGREF_DEPENDENCY_MATRIX.md`.
- **Instrumentación REF1 (`4.19.157`):** capacidades tracefs en vivo auditadas (`CONFIG_FTRACE=y`, `events/spi`/`irq`/`drm` disponibles, pero sin `KPROBES` ni payloads SPI); capturado en `dmesg` Stock vivo que `0xA0 → 0xA3` ocurre en `19 ms` (`2.941 s → 2.960 s`). Parche diagnóstico independiente `0001-samsungref-4.19-nt36523-bounded-ring-trace.patch` (`24be0a28...`) verificado con `patch --dry-run` sin modificar `/mnt/khaje-linux/home/kernel-4.19.157`.
- **Diseño REF2 (`6.6.163`) y herramienta diferencial:** diseñado `CONFIG_TOUCHSCREEN_NOVATEK_SAMSUNGREF_DIAG` (excluyente con OpenTouch-A23) y validada `tools/samsungref_diff.py` (`self-test: PASS`). Sin compilación ni flasheo.


---

## Actualización Misión 7.39.21 — Candidato Diagnóstico `E8-DUT-SamsungREF66` sobre Linux `6.6.163` (2026-12-12)

- **CI run [`49070899122`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49070899122)** (rama caliente reutilizada `ci/a235m-e8-mission-7.39.18-ft10`, HEAD `cc409c76`, etiqueta `e8-dut-samsungref66`, serie diagnóstica `9001`, tree `30c49439623f0b7bfde98bdb7fcb7276501686a1`):
  - `build`: **`success`** (`32m44s`, `ccache` `121/8961` = `1.35 %` por regeneración de `autoconf.h` al cambiar Kconfig; caché caliente `1.2 GB` lista para builds siguientes sin cambio de `.config`), `kernel_release = 6.6.163-00064-g8b20d582e622`, `1 130` módulos, `19 402` símbolos, exclusión mutua probada en `System.map`, `NT36672C core tests: PASS`.
  - `devicetree`: **`success`** (`4m26s`), `9/9` `dt_binding_check` `rc=0`, `7/7` `dtbs_check` `rc=0`, DTB CI **`EXACT MATCH` bit-a-bit con FT10**.
- **Candidato privado local `E8-DUT-SamsungREF66` (estrictamente host privado, NO flasheado):**
  - `boot-e8-dut-samsungref66-private-linux-6.6.img` (`15 466 496 B`): **`36e6c070b7a420ec8adf805e24286d328ac20825e2ec4d0b79d1fbedf55fe14c`**
  - `dtbo-control-e3-g.img` (`4 096 B`): `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - `Image.gz` (`15 277 017 B`): `77d2f8ca897b88af8c9ff7db0dac6c3e7c09de92dc94d564d09c47e25632f4c3`
  - Validaciones offline: `unpack_bootimg` `3/3` `EXACT MATCH`, `fdtoverlay` + `4/4` `libufdt` **`PASS` (`slack = +3 870 B`)**, `6/6` referencias congeladas y Stock intactas.

## Misión 7.39.22 — Validación física `E8-DUT-SamsungREF66` (2026-12-13)
- Flasheado `E8-DUT-SamsungREF66` (`BOOT 36e6c070...`, `DTBO E3-G 2758b258...`). Arranque Dual-ACM `PASS`, exclusión mutua `NVT-ts-samsungref` `PASS`, VBLANK `0063` `PASS`, Trim ID `0c0000726603` `PASS`, OpenDisplay `90.000 Hz` `PASS`, OpenUFS RO `6/6 MATCH`, `34.7–36.3 °C`.
- **Veredicto:** `INCONCLUSIVE_PORT_BLOCKER` por bug de port en `nvt_parse_bin_header()` (`-22` al leer `fwdata[0x76]`) y denegación de `/sys/kernel/debug/nvt_ref_trace/events` en allowlist E6. Sin cambios de código en esta misión.
- Stock `4.19.157-perf` restaurado y verificado por KernelSU (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, SELinux `Enforcing`, `pstore` vacío, `reset_reason=MPON`).

## Misión 7.39.23 — `E8-DUT-SamsungREF66-v2` (Parche `9002`, 2026-12-13)
- CI Run `49075496185` (`ci/a235m-e8-mission-7.39.18-ft10`, `57a308e`, `tree 237953d4...`, `6.6.163-00065-g4ecc303d76ac`): `build` **`8m11s`** (`ccache` **`87.22 %` hits** `7 816 / 8 961`), `devicetree` `5m56s`, `DTB_CI == FT10`, `unpack_bootimg` `3/3`, `fdtoverlay` + 4 motores `libufdt` `PASS`.
- Hashes privados offline: `BOOT = 00a9ce2637da6c048c48e5073d2bb20a200ad8cfe399dfce3fd7f8d81d01f3c5`, `DTBO E3-G = 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`. `OFFLINE-GO = GO` (sin flashear).

## Misión 7.39.24 — Validación física `E8-DUT-SamsungREF66-v2` (2026-12-13)
- Flasheado candidato único autorizado `E8-DUT-SamsungREF66-v2` (`BOOT 00a9ce26...`, `DTBO E3-G 2758b258...`, `6.6.163-00065-g4ecc303d76ac`, `DTB_CI == FT10`, `bl=77`).
- **Veredicto:** **`PASS_FIRST_TOUCH_ON_LINUX_6_6`** (`NVT-ts-samsungref`): `18` particiones SRAM (`102,445 B`, `188 ms`), `RESET_STATE 0xA0 → 0xA3` (`+28.5 ms`), `6,541` IRQs `GPIO34`, `6,540/6,541` tramas válidas (`99.985 %`), `706,597 B` SPI GPI DMA (`0` errores), `max_simultaneous=7`, `0` fantasmas (`60 s`), OpenDisplay `90.002 Hz`, OpenUFS RO `6/6 MATCH`, TSENS `31.2–34.7 °C`, `uptime = 982.65 s`. Exportados `SAMSUNGREF_66_V2_BOOT_TRACE.jsonl` (`108` eventos, `dropped=0`) y `SAMSUNGREF_66_V2_TOUCH_TRACE.jsonl` (`4,096` eventos).
- Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`BOOT`/`DTBO`/`6/6` GPT `EXACT MATCH`, `SELinux Enforcing`, `MPON`, `pstore` vacío). `36/36` SHA-256 en `first-boot/mission-7.39.24/MISSION_7_39_24_SHA256SUMS.txt`.

## Misión 7.39.25 — `E8-DUT-FT11` (`OpenTouch-A23` Nativo, Parche `0064`, 2026-12-13)
- CI Run `49137515060` (`ci/a235m-e8-mission-7.39.18-ft10`, `a537d8f`, `kernel_tree 1453c4a9ba1df6d0ad0fea5e436e2ee632b5f9f1`, `6.6.163-00064-g1c631fedb689`, etiqueta `e8-dut-ft11`): `build` **`9m22s`** (`ccache` **`87.25 %` hits** `7,816/8,958`, `W=1` `0` warnings en Novatek, `NT36672C core tests: PASS`), `devicetree` **`4m36s`** (`9/9` bindings `rc=0`, `7/7` dtbs `rc=0`, `DTB_CI == FT10`), exclusión mutua probada (`NT36672C_SPI=y`, `0` símbolos `samsungref`).
- Empaquetado privado local (`OFFLINE-GO = GO`, NO flasheado): `BOOT = 3fe1267b8d753bda8de0861c371aeb4c15ea05dd0840fface373c811b0726625`, `DTBO E3-G = 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`, `Image.gz = 9dee5c34974cb3faf87401c46ab14b9d1ccd215bf822ddd30addb24f7fe138c1`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS` (`slack=+3870 B`), `65/65` SHA-256 en `first-boot/mission-7.39.25/MISSION_7_39_25_SHA256SUMS.txt`.

## Cierre Físico `E8-DUT-FT11` y Build `E8-DUT-SamsungREF66-v3` (Parche `9003`, 2026-12-13)
- `E8-DUT-FT11` flasheado bajo autorización única: `FAIL_NO_CONTACTS` (`irq=0`, `828 ms` SRAM download, `0xA0`, `ufs_ro_verify 6/6 MATCH`, TSENS `32.4–34.7 °C`); Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`84/84` SHA-256 en `mission-7.39.25`).
- CI Run `49140946782` (`ci/a235m-e8-mission-7.39.18-ft10`, `84b36eb`, `kernel_tree e000839b1a58d293387c6361a2adae0836191d2e`, `6.6.163-00067-g027c16d2ba72`, etiqueta `e8-dut-samsungref66-v3`, `0051–0064` + `9001–9003`): `build` **`7m08s`** (`ccache` **`87.23 %` hits** `7,817/8,961`), `devicetree` **`4m54s`** (`9/9` bindings `rc=0`, `7/7` dtbs `rc=0`, `DTB_CI == FT10`).
- Empaquetado privado local (`OFFLINE-GO = GO`, NO flasheado): `BOOT = ea57fd583c3d653e14c2c8137709eec19c07600c5069e6c2122297c0dbd0b8e4`, `DTBO E3-G = 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`, `Image.gz = c17a4c70ab4889a14111166b9c19488fa7a0236e58bea8e086b1e15b54d87af6`, initramfs `diag5+panel_cycle = fe8514856d7b676bee2e4b0efd316a852e8ca5dbd8c45d93b64b2fd18287b802`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS` (`slack=+3870 B`).


## Cierre Físico y Congelación Provisional `E8-DUT-SamsungREF66-v3` (Misión 7.39.26, 2026-12-13)
- Flasheo físico único bajo autorización (`BOOT ea57fd583c3d653e14c2c8137709eec19c07600c5069e6c2122297c0dbd0b8e4`, `DTBO E3-G 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`): **PASS** (`uptime 627.82 s`, `10` dedos `slots_mask=0x3ff`, `0` fantasmas `60 s`, `3/3` ciclos `OFF→ON` `0xA3` con `resume_failures=0`, liberación de slots `active=0 btn=0` verificada en `evdev`, `8,520` IRQs, `0` errores SPI/SMMU, OpenDisplay `89.882 Hz`, OpenUFS RO `6/6 MATCH`, TSENS `32.0–33.6 °C`).
- Congelación Git (sin ramas ni worktrees nuevos): etiqueta anotada `e8-dut-samsungref66-v3-provisional-freeze` en kernel (`9ba5c9a9d`, `khaje-core/sm6225-6.6-e8-ft10`) y CI (`84b36eb`, `ci/a235m-e8-mission-7.39.18-ft10`).
- Restauración Stock `4.19.157-perf` verificada vía KernelSU (`BOOT`, `DTBO`, `6/6` GPT, `SELinux Enforcing`, `MPON`, `pstore` vacío) y auditoría OpenGPU-A23 preparada (`CONFIG_SM_GPUCC_6225=m` identificado como pendiente para fase G5; `5/5` hashes de firmware Adreno 610 verificados en solo lectura en Stock). Manifiesto final actualizado en `first-boot/mission-7.39.26/MISSION_7_39_26_SHA256SUMS.txt`.


## Misión 7.40 — Build `E8-DUT-GPU-CTRL` (OpenGPU G4 Reconciliado, Parches `9101–9107`, 2026-12-13)
- CI Run `49154689708` (`ci/a235m-e8-mission-7.39.18-ft10`, `f7c5ffe`, `kernel_tree e66f0bad06284e5d80d2ad83bf334f87136e589f`, `6.6.163-00074-gffc067a89b6a`, etiqueta `e8-dut-gpu-ctrl-v2`, `0001–0064` + `9001–9003` + `9101–9107`): `build` `39m35s` (`ccache` frío tras `CONFIG_DYNAMIC_DEBUG=y`, `1.5 GiB` almacenados para futuras compilaciones OpenGPU, `0` warnings `W=1` OpenGPU, `NT36672C core tests: PASS`), `devicetree` `5m18s` (`10/10` bindings `rc=0` incl. `binding_gpu=0`, `8/8` DTBs `rc=0` incl. `e8-dut-gpu-ctrl`).
- Empaquetado privado local (`OFFLINE-GO = GO`, NO flasheado, sin firmware GPU): `BOOT = 56cd16546b2a4c96313dbc2568dd684446a1d29c316ac870e28b03c46f9f1f1d`, `DTBO E3-G = 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`, `Image.gz = a408e69fec5067d8350a1f50be340c68028156149a4954891d0e74d28ff53d5b`, `DTB symbols = c034a1a03d89b7e169cedc8bb00d36f91dccbfdcbb83769c9f12956ad5ae0867`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS` (`slack=+3870 B`), manifiesto en `first-boot/mission-7.40/MISSION_7_40_SHA256SUMS.txt`.
- **Cierre físico `E8-DUT-GPU-CTRL-v2` (2026-12-13):** **PASS** (`uptime 154.11 s`, `90.126 Hz`, OpenUFS RO `6/6`, `SamsungREF66-v3` `811` IRQs / `0` errores SPI, los 4 nodos GPU `disabled`, TSENS `30.5–32.0 °C`), Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`BOOT`/`DTBO`/`6/6` GPT `MATCH`). Congelado en etiqueta **`e8-dut-gpu-ctrl-v2-stable`** en kernel (`51cd41ae3`) y CI (`f7c5ffe`, publicada en `origin`).


## Misión 7.40.1 — `Patch 9108` + `Patch 9109` y Dos Candidatos Escalonados Offline (`E8-DUT-GPU-SMMU-PROBE` y `E8-DUT-GPU-PROBE-320MHZ`, 2026-12-13)
- **CI Run [`49206145000`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49206145000)** (`ci/a235m-e8-mission-7.39.18-ft10`, `38d227c`, kernel `8fcd722ac`, `kernel_tree 52e2c510c7f41327fbf4d4c124ba39a4856c0803`, `6.6.163-00076-ge053c9c76ffb`, etiquetas `e8-dut-gpu-smmu-probe` y `e8-dut-gpu-probe-320mhz`, sin ramas ni worktrees nuevos): `build` **`7m01s`** (`ccache` caliente **`87.22 %`**, `7,816/8,961` direct hits, `1.5 GiB` reutilizados, **`0` warnings `W=1`** en `arm-smmu`/OpenGPU, `9/9` símbolos `System.map` OK, `NT36672C core tests: PASS`), `devicetree` **`6m24s`** (`10/10` bindings `rc=0`, `10/10` DTBs `rc=0` incl. `e8-dut-gpu-smmu-probe=rc:0,diag:2` y `e8-dut-gpu-probe-320mhz=rc:0,diag:2`).
- **Escalón 1 — `E8-DUT-GPU-SMMU-PROBE` (`OFFLINE-GO = GO`, NO flasheado, sin FW GPU):** `BOOT = 0c94b1217bac23ac94331455a91fd70410d12c24877cdbde8efb14548255b94c` (`16,076,800 B`), `DTBO E3-G = 2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`, `Image.gz = 2394ca52bab40bde6174e31994e1c4014f9cd4b85c4f4fb76d08a193192ea7a4`, `DTB symbols = fe4c1368e5490c02832a73ba8f4b94f0e3e862fc3e2e3e24e9abeafcab402e7d`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS` (`slack=3870`).
- **Escalón 2 (GATED) — `E8-DUT-GPU-PROBE-320MHZ` (`OFFLINE-GO = GO`, prohibido flashear antes de PASS + auditoría de Escalón 1):** `BOOT = 8f16f94d618fd1e68824b96bc042bea7578a07e30e70ea4c35d53b40831d47cf` (`16,097,280 B`), initramfs privado GPU-FW (`5/5` blobs Adreno 610 + Touch FW, `122,628 B`, `350d975cbb092f4992989463bdfc9aedf22c32f85d25aa0e0f1a5c31a9e7a977`), `DTB symbols = aedeeb3849ac69c2b2d21749b862fd94d160f1f2852ab9e63e73fa4a402534c9`, `unpack_bootimg 3/3`, `fdtoverlay` + `4/4` `libufdt` `PASS` (`slack=3870`). Manifiesto en `first-boot/mission-7.40.1/MISSION_7_40_1_SHA256SUMS.txt`.
- **Cierre físico Escalón 1 — `E8-DUT-GPU-SMMU-PROBE` (`2026-12-13`):** **PASS TOTAL** (`uptime 126.02 s`, `5990000.clock-controller -> sm6225-gpucc` `probe=0` en `5.49 ms`, `gpu_cc_pll0=640 MHz`, `gpu_cc_pll0_out_main=320 MHz`, `gpu_cc_pll1=690 MHz`; `59a0000.iommu -> arm-smmu` `probe=0` en `4.44 ms`, `num_smrg=4`, `num_cb=5 (s2=0)`, `handoff_smrs=0`, `reserved_cbs=0`, `cb0_free=1`, `id7=0x24` MMU-500 r2p4, `scr0=0x00200406` `USFCFG=1`, `sacr=0x1c` `CACHE_LOCK=0`, `sgfsr=0`, `Stage-1 48-bit VA -> 36-bit IPA`, `runtime_status=suspended`, `IRQ 91` global fault = `0`; `&gpu`/`&gmu_wrapper` `disabled`; `0` regresiones en OpenDisplay `89.955 Hz` brillo `30 %`, OpenUFS RO `6/6 MATCH`, `SamsungREF66-v3` `0xA3`/`0` errores SPI, TSENS `30.1–31.6 °C`). Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `Enforcing`, `MPON`, `pstore` vacío). Informe: `first-boot/mission-7.40.1/E8_DUT_GPU_SMMU_PROBE_PHYSICAL_TEST_REPORT.md`.
- **Cierre físico Escalón 2 — `E8-DUT-GPU-PROBE-320MHZ` (`2026-12-13`):** **`GPU-PROBE-PASS`** (`FIRST-RENDER-PASS`: pendiente por falta de cliente `DRM_IOCTL_MSM_SUBMIT` en el initramfs E6). `uptime 147.93 s`, `5900000.gpu -> adreno` enlazado a `drm/msm` (`bound 5900000.gpu (ops a3xx_ops)`), `adreno_smmu` inicializó Stage-1 exclusivo en **`CB0` (`IRQ 92 / hwirq 199 = 0` fallos; `CB1..CB4` intocados)**, `qcom/a630_sqe.fw` cargado, ruta diferida `adreno_load_gpu -> a6xx_pm_resume -> msm_gpu_hw_init` (ZAP PAS 13 + SQE + ringbuffers) finalizó con `ret=0` (`5900000.gpu` activo `87 ms`, `596a000.gmu` activo `82 ms`, `59a0000.iommu` activo `140 ms`, transición limpia a `suspended`), `IRQ 107` (`GICv3 209`, `gpu-irq`) registrada, **`renderD128` expuesto**, OPP único `320 MHz` (`available_frequencies=320000000`, `cur_freq=320000097`), `0` errores SMMU/NOC/XPU/TZ/GPU hang, `0` regresiones en OpenDisplay `89.835 Hz` (`30 %`), OpenUFS RO `6/6 MATCH`, `SamsungREF66-v3` (`67` IRQs, `0` errores SPI) y TSENS `32.0–33.2 °C`. Hallazgo puntual sin parchear: `WARNING: gpu_cc_pll0 failed to enable!` en `clk_zonda_pll_set_rate()` llamado por `a6xx_pm_resume` antes de `clk_bulk_prepare_enable()`. Stock `4.19.157-perf` restaurado y verificado vía KernelSU (`BOOT`/`DTBO`/`6/6` GPT `MATCH`, `Enforcing`, `MPON`, `pstore` vacío). Informe: `first-boot/mission-7.40.1/E8_DUT_GPU_PROBE_320MHZ_PHYSICAL_TEST_REPORT.md`.


## Misión 7.40.2 — Empaquetado Offline `E8-DUT-GPU-FIRST-RENDER-320MHZ` (Solo Initramfs, Cero Rebuild Kernel, `2026-12-13`)
- **Kernel reutilizado sin cambios:** `6.6.163-00076-ge053c9c76ffb` (CI `49206145000`, etiqueta `e8-dut-gpu-probe-320mhz-pass`, `Image.gz` `2394ca52bab40bde6174e31994e1c4014f9cd4b85c4f4fb76d08a193192ea7a4`, DTB `sm6225-samsung-a235m-e8-dut-gpu-probe-320mhz-symbols.dtb` `aedeeb3849ac69c2b2d21749b862fd94d160f1f2852ab9e63e73fa4a402534c9`).
- **Compilación local freestanding initramfs (`mission-7.40.2/initramfs-src/`):**
  - Host unit/security suite (`test_host`, `gcc -O2 -Wall -Wextra -Werror`): **`96 PASS / 0 FAIL`**, incluyendo `13/13` `_Static_assert` ABI UAPI 6.6.163, PM4 Type-7 parity/headers, stream 49 dwords, generador visual `1080×2408` (`pitch=4352`, SHA-256 `f183cedb...`) y política Fase E.
  - AArch64 freestanding (`aarch64-linux-gnu-gcc -Os -Wall -Wextra -Werror -ffreestanding -nostdlib -static`): `0` warnings, `/init` stripped `131 760 B` (`a5e80070...`, `GNU_STACK RW`, `0755`).
- **Candidato privado local (`NO FLASHEADO`, nunca en GitHub):**
  - `initramfs-e6-drm-touch-opengpu-first-render-private.cpio.gz`: `132 366 B` (`cf90ac03088ec7079becaf033df7f8878220d2b3ef26b6638b7ff78dbc027e59`, `6/6` FWs + `/init` re-verificados).
  - `boot-e8-dut-gpu-first-render-320mhz-private-linux-6.6.img`: `16 109 568 B` (`f1b83dcadb8b57d900cc2f83ee36454b302661c4e1fb73f0df867b743151b66c`), `unpack_bootimg 3/3`, mapa sin solapes, `fdtoverlay` + `4/4 libufdt` PASS (`used=81168 slack=3870`).
  - `dtbo-control-e3-g.img`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`.
- **Resultado físico (`2026-12-13`):** **`FIRST-RENDER-PASS`** en `E8-DUT-GPU-FIRST-RENDER-320MHZ` (`gpu_probe_submit` `3/3 PASS`, `gpu_render_visual` `mismatches=0/2600640` SHA-256 `f183cedb...` MATCH + confirmación visual humana a `89.919 Hz`, `gpu-irq=11`, `0` fallos SMMU, TSENS `30.8–32.8 °C`, `OpenUFS RO 6/6 MATCH`, Stock `4.19.157-perf` restaurado `8/8 MATCH`).


## Misión 7.40.3 — Build Userspace ARM64 `Mesa 24.3.4` + `FFmpeg 6.1.2` + `E8-DUT-GPU-FIRST-3D-320MHZ` (`2026-12-14`)
- **Kernel reutilizado sin cambios:** `6.6.163-00076-ge053c9c76ffb` (`Image.gz` `2394ca52...`, DTB `aedeeb38...`, `CONFIG_RD_XZ=y`).
- **Userspace ARM64 compilado sin LLVM:** `libdrm 2.4.123` (`freedreno-kgsl=false`) + `Mesa 24.3.4` (`freedreno` + `turnip`, `llvm=disabled`, `glvnd=false`) + `FFmpeg 6.1.2` (solo `mov`/`h264`) + `khaje_gl3d_diag` + `khaje_gl_video_diag` + `khaje_vk_diag` (`12/12` `DT_NEEDED`, `0` faltantes, `0` `/bin/sh`, `101/101` host tests `/init`).
- **Candidato privado congelado (`FIRST-3D-PASS`):** `initramfs` `cpio.xz` CRC32 `7.44 MiB` (`ec419fe1...`, `7.56 MiB` margen libre), `BOOT` `22.68 MiB` (`3b57c835a99b5b5d2e12d2a05dbe0ace87efc331d5738c9ba703ea0ba97e843f`), `unpack_bootimg 3/3`, `4/4 libufdt PASS`. Validado físicamente (`OpenGL ES 3.2 44.45 FPS`, video H.264 `30.00 FPS`, Vulkan Turnip `1024/1024`, `1 600` `gpu-irq`, `0` SMMU faults, Stock `8/8 MATCH`).


---

## Misiones 7.40.4 + 7.40.5 — Compilación CI y Congelación `E8-DUT-GPU-DVFS` (2026-12-14)

- **CI Run:** [`49346139988`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49346139988) (`ci/a235m-e8-mission-7.39.18-ft10` @ `eb22491`, etiqueta `e8-dut-gpu-dvfs-stable`)
- **Kernel:** `khaje-core/sm6225-6.6-e8-ft10` @ `ebeff0f91` (`kernel_tree=84bc11c46936ad693da4b14a5d2a403fc8be8ed0`, `6.6.163-00078-g49c896ddda90`, Parches `9110` + `9111`)
- **Métricas CI:** `build 7m09s` (`ccache 87.27 %`, `0` advertencias `W=1`), `devicetree 7m21s` (`10/10` bindings + `11/11` DTBs `rc=0`), host tests `/init` `105 PASS / 0 FAIL`, `unpack_bootimg 3/3`, `4/4` motores `libufdt PASS`.
- **Artefactos privados congelados (`chmod 0444`, solo host local):**
  - `BOOT` (`E8-DUT-GPU-DVFS`): `7544f48ae6631696eeb9dcf80fce8b2a862036a636c29f8a2e9aef3c1c84b339`
  - `DTBO`: `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`
  - Congelados previos verificados intactos: `FIRST-RENDER-PASS` (`f1b83dca...`) y `FIRST-3D-PASS` (`3b57c835...`).


---

## Fase A17-1 — Compilación Offline Kernel Android 16/17 (`khaje-core-a17.config`, Parche `9201`, 2026-12-14)

- **CI Run:** [`49357078116`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49357078116) (`ci/a235m-e8-mission-7.39.18-ft10` @ `887b7e0147ebde9b274c9c4c7415802a1197d480`)
- **Kernel:** `khaje-core/sm6225-6.6-e8-ft10` @ `b8f6137e0` (`kernel_tree=87ae106690063f72d16158ce73d878404938d3fc`, `6.6.163-00079-g7d59bda3b275`, Parche `9201` sobre base congelada `e8-dut-gpu-dvfs-stable`)
- **Validación local previa (ARM64 GCC):** `merge_config.sh` + `olddefconfig` (`283/283` símbolos A17-1 `0` discrepancias, `69/69` símbolos E8 `0` regresiones) + compilación limpia de `security/selinux/`, `fs/f2fs/`, `fs/erofs/`, `fs/crypto/`, `fs/verity/`, `drivers/md/`, `drivers/dma-buf/heaps/`, `drivers/android/`, `kernel/sched/build_utility.o` (PSI), `kernel/power/wakelock.o`, `kernel/cgroup/`, `drivers/block/zram/`, `drivers/gpu/drm/vgem/`.
- **Métricas CI (`49357078116`):** `build` **`PASS (41m43s)`** (`KCONFIG AUDIT PASSED: 95 =y, 6 =m, 5 disabled`, `1 235` módulos `.ko`, `19 392` símbolos exportados, `ccache 2.0/4.0 GB` regenerado y almacenado tras cambio de `.config`, `NT36672C core tests: PASS`, `7/7` símbolos A17-1 confirmados en `vmlinux`), `devicetree` **`PASS (6m9s)`** (`10/10` bindings `rc=0`, `11/11` DTBs `rc=0`).
- **Artefactos verificados en `first-boot/mission-a17-1/ci-artifacts/` (`SHA256SUMS` 100 % OK):**
  - `Image`: `d261b7d5ea33059666c86552097219c4def23d18aaa17d88cddf630789d54ed5`
  - `Image.gz`: `9307bd9de0f75e3b5f72b52e1a9f689df03b5debde39682118963bf888a5157d`
  - `vmlinux`: `0d4526f195ddc1618ef9dddfd3e4c2c0264d2efb228095bc15fee166dbfd9492`
  - `.config`: `0458837de64ebad51404fc8300fb53fd805f5e1188d13323559530face03ac2d`
  - `sm6225-samsung-a235m-e8-dut-gpu-dvfs.dtb`: `ef083c7853f735be75d3c8349bc07ef6412a89b1c349e6f199a796b656b99805`
- **Referencias congeladas preservadas (`6/6` `EXACT MATCH` + etiqueta `e8-dut-gpu-dvfs-stable` intacta):** sin flasheo físico ni modificación de `userdata`.
- **Validación física DUT Regression (`A17-1`, `BOOT 81d2fae7b62485e253e2e161ebd583c5815365158d43c3ada7433aabbeb88459`, `25 010 176 B`, offsets Stock `ramdisk=0x02000000`, 2026-12-14):** **`DUT-NO-GO`** por regresión aislada `CONFIG_DRM_VGEM=y` (`vgem` tomó `minor 0`, desplazando `drm/msm` a `minor 1`). Resto de subsistemas verificados sin regresiones (`8/8` CPUs, `deferred=0`, `OpenUFS RO 6/6 MATCH`, `0` SMMU, `0` warnings `zonda`/`pll0`, `16/16` TSENS `34.3–35.9 °C`, `system_heap_create`/`cma_heap`/`device-mapper`/`zram0`/`binder_init` OK). Stock `4.19.157-perf` restaurado y verificado **`8/8 EXACT MATCH`** vía KernelSU (`Enforcing`, `pstore=0`).
- **Misión `A17-1-FIX1-NOVGEM` (`CI Run 49373837449`, commit CI `8c6b9e4`, kernel `cd91b553a` / `6.6.163-00080-g13037a7b9914`, Parche `9202`, 2026-12-14):** `build` **`20m8s`** (`ccache 86.64 %`, `8 101/9 350`, `KCONFIG AUDIT PASSED: 95 =y, 6 =m, 6 disabled`, `0` `vgem_init`), `devicetree` **`6m29s`** (`10/10` bindings, `11/11` DTBs `rc=0`, `DTB EXACT_BIT_FOR_BIT`), `Image.gz = 16a623e1...`, `.config = 80f4ec75...`, `BOOT = 2f0059cd...`. Validación física **`DUT-GO`** (`8/8` subsistemas `PASS`, `drm/msm` en `minor 0`, `10` dedos táctil, `6/6` OPPs DVFS + `112` transiciones, `0` fallos SMMU, `OpenUFS RO 6/6 MATCH`, Stock `8/8 EXACT MATCH`).
- **Misión `A17-2` (`CI Run 49386472931`, commit CI `635083f3`, kernel `c4e5bbdc8` / `6.6.163-00085-gb4005532f5a0`, Parches `9203–9207`, 2026-12-14):** `build` **`39m23s`** (`KCONFIG AUDIT PASSED: 99 =y, 6 =m, 6 disabled`, `1 236` módulos, `19 392` símbolos, `ccache 2.3/4.0 GB`, `default_key_ctr`/`cpufreq_times_create_policy`/`proc_uid_sys_stats_init`/`TRACE_GPU_MEM` verificados en `vmlinux`, `0` `vgem_init`), `devicetree` **`6m36s`** (`10/10` bindings, `11/11` DTBs `rc=0`, `DTB EXACT_BIT_FOR_BIT`). Artefactos en `first-boot/mission-a17-2/ci-artifacts/`: `Image.gz = 01316fff...` (`17 116 796 B`), `.config = f9e3e54f...`, `vmlinux = b44eb366...` (`1 266/1 266` `SHA256SUMS OK`). Workflow variante independiente Clang/LLVM añadido en `.github/workflows/a235m-a17-clang-llvm.yml` (pendiente de ejecución `workflow_dispatch` tras registro en `main`). Veredicto: **`OFFLINE-GO`** (no flasheado).


---

## Validación Física A17-2 GCC y Ejecución Paralela Clang/LLVM (2026-12-14)

- **Candidato físico A17-2 GCC:** `boot-a17-2-dut-validation-private-linux-6.6.img` (`80c7ef323f34d0e548eee1a4b4ca06ec391b992ea9a10ae048eaa00c5d10b042`), construido sobre `Image.gz` de CI Run [`49386472931`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49386472931) (`01316fff...`) + `initramfs-a17-2-dut-validation-private.cpio.xz` (`4096455e...`, `105/105` tests host PASS, `a17_2_test` ARM64 freestanding) + DTB congelado `1e6fc2c4...` + offsets Stock (`kernel=0x8000`, `tags=0x01e00000`, `dtb=0x01f00000`, `ramdisk=0x02000000`), verificado `3/3 cmp` con `unpack_bootimg`.
- **Resultado físico en SM-A235M:** `8/8` subsistemas de hardware **PASS (0 regresiones)**; `DM_DEFAULT_KEY` + `blk-crypto-fallback` (RAM-only) **PASS**; `UID_SYS_STATS` **PASS**; `CPU_FREQ_TIMES` **INCOMPLETE** (sin `cpufreq` activo en `cpu0..7`); `TRACE_GPU_MEM` **INCOMPLETE** (`CONFIG_FTRACE` deshabilitado y `0` productores en `drm/msm`). Stock `4.19.157-perf` restaurado con **8/8 EXACT MATCH**. Veredicto: **`DUT-INCOMPLETE`**.
- **Variante independiente Clang/LLVM (histórico):** Workflow `.github/workflows/a235m-a17-clang-llvm.yml` registrado en `main` (`93fca5c`); CI Run [`49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716) terminó en fallo de validación exit 74 por `llvm-nm | grep -q` con `pipefail`, después de compilar. La salida a archivo corrigió el problema y fue comprobada en el run final Clang A17-3 `49467385056`.


## A17-3 offline — cambios y estado de verificación (2026-12-15)

- Kernel HEAD `2cf39cf8c`, patch series `9201–9213`; reconstrucción exacta `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`. GCC local compiló `msm_gem.o`/`msm_drv.o`; el `.config` heredado no incluía FTRACE/TRACING, así que la validación de configuración real corresponde a CI. DTB CPUFreq experimental compilado antes de patches 9212–9213, SHA-256 `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e` (estos no cambian DTS).
- GCC `49467366397`, Clang `49467385056` y GCC `devicetree` terminaron PASS. Ambos artifacts reconstruyen el tree esperado, tienen `CONFIG_FTRACE/TRACING/TRACE_GPU_MEM/CPU_FREQ_TIMES/ARM_QCOM_CPUFREQ_HW`, símbolos A17, `1,236` módulos y DTB experimental separado con SHA `8479877a…`. Verificación local: `1,268/1,268` SHA GCC y `1,254/1,254` SHA Clang. El histórico `49420831716` falló exit 74 por `llvm-nm | grep -q`/pipefail; los workflows actuales guardan `vmlinux.nm` y consultan el archivo.
- El artifact Clang `49460721237` omitió `.config` pese a que el SHA manifest lo enumeraba. Se cambió el uploader con `include-hidden-files: true` + `if-no-files-found: error` en commit CI independiente `04fd343`; run `49467385056` confirma `.config` dentro del artifact y SHA completo. Los reportes conservan explícita esa incidencia histórica.
- CPUFreq: candidato DTS separado sin OPPs/tensiones inventadas. Las filas LUT reales no están en DT ni en la captura Stock almacenada; comparación Stock sysfs requiere conexión DUT.
- GPU: `9212` deduplica mismo DMA-BUF aunque llegue por wrappers DRM distintos; `9213` impide decrementos tras close no emparejado. Mutex ordena snapshots, PID refs evitan confundir reutilización, DMA-BUF ref explícita evita identidad colgante. Runtime aún pendiente. `pid=0` global es size virtual por identidad, no páginas residentes.
- No se generó candidato BOOT ni se flasheó/reinició el teléfono. `userdata`, SUPER y freezes intactos; OpenAndroid-A23 sin cambios. Espacio libre al retener artifacts GCC/Clang: 9 GiB/74 GiB.


---

## Cierre A17-3 / A17-3-FIX1 y Congelación `a17-3-backports-dut-go` (2026-12-15)

- **Candidato congelado (`a17-3-backports-dut-go`):** `first-boot/mission-a17-3-backports-dut-go/boot-a17-3-backports-dut-go.img` (`42802314e2e24e3a771664997f8e8ea49ed11d2ada52f8d860a8f0715105bd69`, `chmod 0444`), compuesto por:
  - `Image.gz` (`ecdb577fd1d17d20863fd5c916228cf0d16b662b192501f2d5eb72c2637d5ef6`, CI GCC [`49467366397`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467366397), `CONFIG_ARM_QCOM_CPUFREQ_HW=y`).
  - `sm6225-samsung-a235m-a17-cpufreq-symbols.dtb` (`628d395e2734d59be1355541e363b908a0e002643aa5b67691ade528fd59ee9b`, `81 506 B`, `276` símbolos `/__symbols__`, recompilado exclusivamente con `DTC_FLAGS="-@"` y validado `PASS` con `libufdt 780c3b0f` + `E3-G`, `slack=+3 870 B`).
  - `initramfs-a17-3-backports-dut-go.cpio.xz` (`35df92880df434593219f9becd254fc5225c0388aa2657f5cd8ff49b683911e8`, `107/107` host tests PASS, `G_MSM_BO_WC` en `cmd_gpu_mem_account_probe`).
  - `dtbo-control-e3-g.img` (`2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`).
- **Corrección CI para evitar regresión de símbolos DTB:** `e9b352f` en `ci/a17-3-cpufreq-module-diagnostic` (`DTC_FLAGS="-@"` + `fdtget -l ... / | grep -qx '__symbols__'`).
- **Variante modular (`49605216098`, `CONFIG_ARM_QCOM_CPUFREQ_HW=m`):** compiló y validó `SHA256SUMS` (`1258/1258 OK`), pero se descarta tras fallar el arranque físico en `1c16145d...` y Candidato A `d67dc4b0...`.
