# OpenDisplay Boot Readiness Report (`E8-D` y `E8-DU`) — Misión 7.36

> **ESTADO:** Validado offline únicamente. **NO SE HA FLASHEADO NI REINICIADO EL TELÉFONO.**

---

## 1. Candidatos empaquetados y validados offline

Directorio: `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.36/candidates/`

| Candidato | Alcance | Archivo | SHA-256 | `unpack` + `cmp` | `fdtoverlay` + `libufdt` A12/A15 |
|---|---|---|---|---|---|
| **`E8-D`** | OpenDisplay aislado (`DISPCC`, `I2C2`, `S2DPS01A01`, `MDSS/DPU 6.10`, `DSI0`, `PHY 7nm v4.1`, `NT36672C 90Hz`); UFS/GPU/BT/MPSS deshabilitados | `boot-e8-d-linux-6.6.img` | `6a4380321e7b8cf24698a1b23113b93a8255a09295c65284ab5fa262511c1cb5` | **PASS** | **PASS (`rc=0`)** |
| **`E8-DU`** | Combinado: OpenDisplay 90 Hz + OpenUFS estable RO (`E8-U5-RO`); GPU/BT/MPSS/ICE deshabilitados | `boot-e8-du-ro-linux-6.6.img` | `0a6e74611b00df3241cec4b7a2bf7f187fadc0d70297a2cb7e306fa434d0b76f` | **PASS** | **PASS (`rc=0`)** |
| **DTB `E8-D`** | Con `__symbols__` (`dtc -@`) | `sm6225-samsung-a235m-e8-d-symbols.dtb` | `83398508a82d0e66375b836efde0d019339aef30a7ba826e0ed72994390bf1eb` | **PASS** | **PASS** |
| **DTB `E8-DU`** | Con `__symbols__` (`dtc -@`) | `sm6225-samsung-a235m-e8-du-symbols.dtb` | `c752a49e9cfbb2375369e25a8eca80d1449a39fd3525f84e978862333dd6d044` | **PASS** | **PASS** |
| **DTBO `E3-G`** | Preservado idéntico | `dtbo-control-e3-g.img` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | — | **PASS** |
| **Initramfs** | `E6-UFS-RO` preservado idéntico | `initramfs-e6-ufs-ro.cpio.gz` | `05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e` | — | — |

---

## 2. Secuencia recomendada para futura validación física (requiere autorización expresa)

1. **Fase 1 (`E8-D` aislado, 120 s Dual-ACM + monitoreo TSENS):**
   - Validar `dispcc-sm6225` + `mdss_gdsc` (`0x1004`), `i2c2` + `s2dps01a01 0x66`, `arm-smmu` `420`/`421`, `msm_drm`, `dpu_kms`, `dsi0` + `phy 7nm v4.1`, `nt36672c_prepare()` (sin `-EINVAL`, sin timeout DSI), creación de `/dev/dri/card0` y modo `1080x2408@90Hz`, y ausencia de Oops/panic/fallos SMMU.
   - Restaurar Stock `4.19.157` y verificar `BOOT`/`DTBO`/GPT vía KernelSU.
2. **Fase 2 (`E8-DU` combinado, solo si `E8-D` pasa, autorización independiente):**
   - Verificar que OpenDisplay + OpenUFS RO conviven en `vreg_l4a` y `vreg_l18a` sin regresiones de Hibern8 (`0` UIC, `0` `host_reset`, `100 %` SHA-256 `MATCH`) y TSENS nominal.
