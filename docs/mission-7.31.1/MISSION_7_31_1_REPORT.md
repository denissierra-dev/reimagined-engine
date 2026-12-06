# MISIÓN 7.31.1 — Corrección de Interconnect SM6225 y Host UFS (`E8-BASE2` / `E8-U2`) — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje)  
**Rama kernel:** `khaje-core/sm6225-6.6-e8` (`HEAD = be28eaf12`, árbol `cb7268c3b8621a18b1aabfc5754fb4c62b2a4b95`, `38` commits sobre `v6.6.163`)  
**Run GitHub Actions:** [`47703172899`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47703172899) (`ci/a235m-e8-mission-7.29`, commit `066787427106d8283ebfa44a5b6394a24a9fb4b8`, **`ccache` hit rate `87.13 %`** (`7 814 / 8 968`), `build` en **`6m28s`**, `devicetree` en **`3m34s`**)

---

## 1. Veredictos independientes

| Puerta | Veredicto | Fundamento técnico |
|---|---|---|
| **`BUILD-GO`** | **`GO`** | Compilación ARM64 in-tree completa en GitHub Actions (`47703172899`, `build 6m28s`, `devicetree 3m34s`, `ccache 7 814/8 968 = 87.13 %`): `Image`, `Image.gz`, `vmlinux`, `System.map`, `1 141` módulos AArch64 con `vermagic` exacto (`6.6.163-00038-ga3d3f55a2373`), `19 398` símbolos en `Module.symvers` (`0` regresiones), `5/5` DTBs idénticos byte-a-byte a E8, `qnoc-sm6115` y `qnoc-sm6225` verificados coexistiendo en `Image`, `8/8` `dt_binding_check` PASS (`rc=0`) y `4/4` `dtbs_check` PASS (`rc=0`, `0` diagnósticos nuevos). |
| **`PHYSICAL-TEST-GO`** | **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA)** | Ambos defectos físicos de Misión 7.31 corregidos en dos commits independientes (`990290ab0`, `be28eaf12`). `E8-BASE2` (`8243ff9f...`) y `E8-U2` (`f26a4684...`) empaquetados con initramfs E6 de solo lectura + DTBO `E3-G` y validados offline en `4/4` motores `libufdt` (`+3 870 B` slack, `0` diff DTS, `25` regiones `reserved-memory` sin solapamientos, ICE/MDSS/BT/MPSS deshabilitados). **No se flasheó ni reinició el dispositivo; espera autorización expresa para Misión 7.32.** |

---

## 2. Commits independientes aplicados

1. **`990290ab0`** — `interconnect: qcom: sm6225: use unique platform_driver name qnoc-sm6225` ([`SM6225_INTERCONNECT_FIX_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/SM6225_INTERCONNECT_FIX_REPORT.md))
2. **`be28eaf12`** — `scsi: ufs: qcom: check host before dereferencing generic_phy in ufs_qcom_setup_clocks` ([`UFS_NULL_POINTER_FIX_REPORT.md`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/UFS_NULL_POINTER_FIX_REPORT.md))

---

## 3. Candidatos preparados (sin alterar `E7-TI`, `E8-BASE` ni `E8-U`)

| Candidato | Archivo | SHA-256 | Validación `4/4` `libufdt` |
|---|---|---|---|
| **`E8-BASE2`** | [`boot-e8-base2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-base2-linux-6.6.img) | `8243ff9fe30bd0ab7a21dedffbe1787134c949682a3ba599fbc659babe034de5` | **PASS (`+3 870 B` slack, `0` diff)** |
| **`E8-U2`** | [`boot-e8-u2-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/boot-e8-u2-linux-6.6.img) | `f26a4684cdd3ec086086211d4dc532eaa030b3965aa4d29baedf7faece76c3d2` | **PASS (`+3 870 B` slack, `0` diff)** |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | Validado físicamente (M7.24–M7.31) |
