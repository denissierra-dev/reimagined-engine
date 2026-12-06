# Informe de Preparación de Arranque `E8-U4-RO` — Misión 7.35

**Veredicto:** **`GO` (CONDICIONADO A AUTORIZACIÓN EXPRESA)** — **No flasheado.**

---

## 1. Artefactos de `E8-U4-RO` y diferencias frente a `E8-U4`

| Componente | Archivo | SHA-256 | Diferencia vs `E8-U4` |
|---|---|---|---|
| **BOOT `E8-U4-RO`** | [`boot-e8-u4-ro-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/boot-e8-u4-ro-linux-6.6.img) (`14 970 880 B`) | `67acb25fa613bc3fb2fab8b59974610d6265f2af831227debb7b4323fc311134` | Únicamente `ramdisk` (`+3 072 B` por `E6-UFS-RO`) |
| **Kernel** | `unpacked-e8-u4-ro/kernel` (`6.6.163-00040-g63ab7e50eab6`) | `1d20502b3a370f33962b3c0cad117567050c090af3d55577e66fec428e9a47cf` | **Idéntico byte-a-byte (`cmp` OK)** |
| **DTB `-symbols`** | [`sm6225-samsung-a235m-e8-u4-symbols.dtb`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/sm6225-samsung-a235m-e8-u4-symbols.dtb) | `7e9f0e20faabeda4121fa14194364dd6da9f84c0a0273261f69c644394fa5ad2` | **Idéntico byte-a-byte (`cmp` OK)** |
| **Initramfs** | [`initramfs-e6-ufs-ro.cpio.gz`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/initramfs-e6-ufs-ro.cpio.gz) (`18 444 B`) | `05b01782a0b14eb93a3a8af9d0c130d042fbc583887a939f53c8870af140310e` | Variante `E6-UFS-RO` (E6 original intacto) |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.35/candidates/dtbo-control-e3-g.img) | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | **Idéntico byte-a-byte** |

- **Validación `libufdt` (`+E3-G`):** `fdtoverlay` PASS, `ufdt_overlay_test_app` (A12) PASS (`0.70 ms`), `ufdt_overlay_test_app_15` (A15) PASS (`0.96 ms`).
- **Baselines previos preservados intactos:** `E8-BASE4`, `E8-U4`, `E6` original y respaldos Stock `4.19.157`.
