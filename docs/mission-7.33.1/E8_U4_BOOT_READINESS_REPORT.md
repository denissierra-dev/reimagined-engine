# Informe de Preparación de Arranque `E8-BASE4` y `E8-U4` — Misión 7.33.1

**Run GitHub Actions:** [`47711774512`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47711774512) (`e2068d1c`, `build 6m35s`, `devicetree 3m32s`, `ccache 7 818 / 8 968 = 87.18 %`)  
**Kernel release:** `6.6.163-00040-g63ab7e50eab6` (árbol `14bbd9db423cfb2efa14213879308ab0c6e33e9b`, `40` parches sobre `v6.6.163`)  
**Estado:** **`PASS OFFLINE` — No flasheados; esperando autorización expresa.**

---

## 1. Candidatos preparados

| Candidato | Archivo BOOT (`14 966 784 B`) | SHA-256 BOOT | DTB `-symbols` | FDT fusionado (`+E3-G`) |
|---|---|---|---|---:|
| **`E8-BASE4`** | [`boot-e8-base4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-base4-linux-6.6.img) | `570298aad7b36c8b7f5f3c265be6aa186f3340ae73bb3a721cd485ab93a82b6b` | `79 673 B` (`c9a94f3a...`) | **PASS (`79 673 B`)** |
| **`E8-U4`** | [`boot-e8-u4-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/boot-e8-u4-linux-6.6.img) | `c9a80288b4b904dca4e423862a03cc891e63c36b647385b282ab805daaef705a` | `79 776 B` (`7e9f0e20...`, incluye `iommus = <&apps_smmu 0x100 0>`) | **PASS (`79 776 B`)** |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.33.1/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | — | Validado físicamente (M7.24–M7.33) |

- **Artefactos CI verificados:** `Image` (`0831d6fb...`), `Image.gz` (`1d20502b...`), `vmlinux` (`ed1debe9...`), `System.map` (`5fea0d5e...`), `Module.symvers` (`69a87c07...`, `19 398` símbolos, `0` cambios ABI), `.config` (`545e9c9d...`, idéntica), `1 141` módulos, `8/8` `dt_binding_check` (`rc=0`), `4/4` `dtbs_check` (`rc=0`).
- **Aislamiento preservado:** initramfs E6 (`00c207b9...`, `SECURITY=READ_ONLY_ALLOWLIST`), cero escrituras a UFS, SMMU estrictamente activo, ICE/MDSS/Bluetooth/MPSS deshabilitados, `E8-BASE3` y `E8-U3` intactos.
