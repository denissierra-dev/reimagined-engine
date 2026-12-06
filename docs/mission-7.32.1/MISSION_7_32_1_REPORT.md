# MISIÓN 7.32.1 — Corrección AP/RPM del Interconnect UFS (`E8-BASE3` / `E8-U3`) — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje)  
**Commit kernel independiente:** `1203d7cf697bb5bd0e9e13d88be0c51fd6e96c8e` (`khaje-core/sm6225-6.6-e8`, árbol `038d44a490bc6530021364fe7c7599b1f82840fa`, `39` parches sobre `v6.6.163`)  
**Run GitHub Actions:** [`47707565329`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47707565329) (`ci/a235m-e8-mission-7.29`, commit `fccc4b48`, `build 9m16s`, `devicetree 3m32s`, `ccache 7 815/8 968 = 87.14 %`)

---

## 1. Veredictos independientes

| Puerta | Veredicto | Fundamento técnico |
|---|---|---|
| **`BUILD-GO`** | **`GO`** | Compilación ARM64 in-tree completa (`6.6.163-00039-g64cc3374f0ba`), `1 141` módulos, `19 398` símbolos (`0` cambios ABI), `5/5` DTBs idénticos byte-a-byte, `8/8` `dt_binding_check` PASS (`rc=0`), `4/4` `dtbs_check` PASS (`rc=0`). Verificación binaria directa en `vmlinux`: `xm_ufs_mem` y `qhs_ufs_mem_cfg` con `mas_rpm_id = -1`, `slv_rpm_id = -1` (`ffffffff ffffffff`), manteniendo `qnoc-sm6115`+`qnoc-sm6225` y el fix de `ufs_qcom_setup_clocks()`. |
| **`PHYSICAL-TEST-GO`** | **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA)** | `E8-BASE3` (`036c759e...`) y `E8-U3` (`e406dfe2...`) empaquetados con initramfs E6 de solo lectura + DTBO `E3-G`, validados offline (`fdtoverlay` + DTBs `-symbols` idénticos a la validación `4/4` `libufdt` de M7.31.1). **No se realizó ningún flasheo ni reinicio; espera autorización expresa para Misión 7.33.** |

---

## 2. Candidatos preparados (sin alterar `E7-TI`, `E8-BASE`, `E8-U`, `E8-BASE2` ni `E8-U2`)

| Candidato | Archivo | SHA-256 |
|---|---|---|
| **`E8-BASE3`** | [`boot-e8-base3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-base3-linux-6.6.img) | `036c759e3a12d00d9b1d9bccdc5a02987af7fb7aeffcc48f39dee940e6586055` |
| **`E8-U3`** | [`boot-e8-u3-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/boot-e8-u3-linux-6.6.img) | `e406dfe2a217b47d9a75617f6bd414aa07c7259291e503cdd73ae6d7e37e1b7a` |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.32.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |
