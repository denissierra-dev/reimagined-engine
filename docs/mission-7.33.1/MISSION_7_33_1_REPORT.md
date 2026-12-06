# MISIÓN 7.33.1 — Diagnóstico del primer UPIU UFS y preparación `E8-BASE4` / `E8-U4` — Informe Maestro

**Fecha:** 2026-12-06  
**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje)  
**Commit kernel independiente:** `b7b02c68a480a0208b16de3b5a5f978556a09d71` (`khaje-core/sm6225-6.6-e8`, árbol `14bbd9db423cfb2efa14213879308ab0c6e33e9b`, `40` parches sobre `v6.6.163`)  
**Run GitHub Actions:** [`47711774512`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47711774512) (`e2068d1c`, `build 6m35s`, `devicetree 3m32s`, `ccache 7 818 / 8 968 = 87.18 %`)

---

## 1. Veredictos independientes

| Puerta | Veredicto | Fundamento técnico |
|---|---|---|
| **`BUILD-GO`** | **`GO`** | Compilación ARM64 in-tree completa (`6.6.163-00040-g63ab7e50eab6`), `1 141` módulos, `19 398` símbolos (`0` cambios ABI), `.config` idéntica, `8/8` `dt_binding_check` (`rc=0`), `4/4` `dtbs_check` (`rc=0`, `0` diagnósticos nuevos), `iommus = <0x2e 0x100 0x00>` verificado en `sm6225-samsung-a235m-e8-u.dtb` y `sm6225-samsung-a235m-e8-u4-symbols.dtb`. |
| **`PHYSICAL-TEST-GO`** | **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA)** | Causa raíz demostrada (`CONFIG_ARM_SMMU_DISABLE_BYPASS_BY_DEFAULT=y` + `/delete-property/ iommus;`), hipótesis alternativas (reset, reguladores, `vddp-ref-clk`, IRQ, `dma-coherent`) descartadas con evidencia física y KernelSU. `E8-BASE4` (`570298aa...`) y `E8-U4` (`c9a80288...`) empaquetados con initramfs E6 + DTBO `E3-G` y validados offline con `fdtoverlay`. **Sin flasheo ni reinicio; espera autorización expresa para Misión 7.34.** |

---

## 2. Candidatos preparados (sin alterar `E8-BASE3`, `E8-U3` ni baselines anteriores)

| Candidato | Archivo | SHA-256 |
|---|---|---|
| **`E8-BASE4`** | [`boot-e8-base4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-base4-linux-6.6.img) | `570298aad7b36c8b7f5f3c265be6aa186f3340ae73bb3a721cd485ab93a82b6b` |
| **`E8-U4`** | [`boot-e8-u4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-u4-linux-6.6.img) | `c9a80288b4b904dca4e423862a03cc891e63c36b647385b282ab805daaef705a` |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` |
