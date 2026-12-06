# Informe de Preparación de Arranque E8 — ABL Samsung, `libufdt` y DTBO `E3-G`

**Estado:** `E8-BASE` y `E8-U` validados offline (`4/4` motores `libufdt` PASS). `E8-D` y `E8-DU` **no generados** (`DISPLAY-ENABLE-GO: NO-GO`). **No se flasheó ni reinició el dispositivo.**

---

## 1. Geometría ABL Samsung v2 y artefactos empaquetados

Ambos candidatos reutilizan exactamente los parámetros ABL v2 validados físicamente durante 60 minutos en `E7-TI` (M7.28), combinando el nuevo `Image.gz` E8 (`6.6.163-00036-g6583ebc0fce8`), el initramfs interactivo de solo lectura E6 (`14 597 B`, Dual-ACM, cero escrituras/montajes/discard) y el DTBO `E3-G` (`2758b258...`):

- `header_version = 2`, `pagesize = 4096`, `board = SRPUL29A015`, `os_version = 11.0.0`, `os_patch_level = 2026-02`
- `base = 0x00000000`, `kernel_offset = 0x00008000`, `ramdisk_offset = 0x02000000`, `tags_offset = 0x01e00000`, `dtb_offset = 0x01f00000`
- `cmdline`: `console=ttyMSM0,115200n8 initcall_debug clk_ignore_unused pd_ignore_unused printk.devkmsg=on ignore_loglevel androidboot.hardware=qcom androidboot.usbcontroller=4e00000.dwc3 swiotlb=2048`
- **DTBs con símbolos (`dtc -@`):** obligatorios para `ufdt_apply_overlay()` de Samsung ABL.

| Candidato | Archivo BOOT | Tamaño | SHA-256 BOOT | DTB `-symbols` | FDT fusionado (`+E3-G`) | Slack FDT | `4/4` motores `libufdt` |
|---|---|---:|---|---:|---:|---:|---|
| **`E8-BASE`** | [`boot-e8-base-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-base-linux-6.6.img) | `14 966 784 B` (`14.27 MiB` / `96 MiB`) | `c93080212e03dfed962ad017600fb26863dbfafc6b9d1c71b5335b6425f9add3` | `79 673 B` | `83 569 B` (`used=79 699 B`) | **`+3 870 B`** | **PASS (`0` diff DTS)** |
| **`E8-U`** | [`boot-e8-u-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-u-linux-6.6.img) | `14 966 784 B` (`14.27 MiB` / `96 MiB`) | `66981a0ed9534fec98b002dc59cf5ec98d81d3dc52390c079cf27eda4ce3c824` | `79 752 B` | `83 648 B` (`used=79 778 B`) | **`+3 870 B`** | **PASS (`0` diff DTS)** |
| **DTBO `E3-G`** | [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/dtbo-control-e3-g.img) | `4 096 B` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | — | — | — | Validado físicamente (M7.24–M7.28) |
| **`E8-D` / `E8-DU`** | *No generados* | — | — | — | — | — | Bloqueados (`DISPLAY-ENABLE-GO: NO-GO`) |

---

## 2. Auditoría estructural y de seguridad sobre los DTBs fusionados

Verificados automáticamente sobre `offline-sim/{e8-base,e8-u}/merged-780c3b0f-mem.dtb`:
- **Regiones `reserved-memory`:** `25/25` presentes, **`0` solapamientos**.
- **Seguridad SM6225/TrustZone:** `/pmu` eliminado, `tlmm` conserva `gpio-reserved-ranges = <0x0e 0x04>` (GPIOs 14–17 reservados para huella TZ), `cryptobam`/`crypto`/`rng` deshabilitados.
- **Aislamiento de subsistemas no validados:** `display-subsystem@5e00000` (MDSS/DPU/DSI/panel), `serial@4a8c000` (Bluetooth UART3) y `remoteproc@6080000` (MPSS) confirmados `status = "disabled"` en ambos candidatos.
- **Diferencia exacta `E8-BASE` vs `E8-U`:**
  - `E8-BASE`: `ufs@4804000` y `phy@4807000` en `disabled`; Interconnect en `qcom,sm6115-*` (perfil funcional equivalente a `E7-TI`).
  - `E8-U`: `ufs@4804000` y `phy@4807000` en `okay`, `clock-names = "ref", "ref_aux", "qref"`, sin propiedad `iommus` no verificada, `interconnect-names = "ufs-ddr", "cpu-ufs"` sobre `qcom,sm6225-{snoc,cnoc,bimc}` Stage I2 (`ap_owned=false`), e ICE/crypto deshabilitados en Kconfig.
- **Protección contra escritura UFS:** El initramfs E6 no contiene herramientas de formateo, montaje r/w ni `blkdiscard`; toda inspección futura en `E8-U` será estrictamente de solo lectura (`dmesg`, `/sys/bus/platform/drivers/ufshcd-qcom`, `/sys/class/scsi_disk`, `/proc/partitions`).

---

## 3. Plan de recuperación preservado

- **Respaldo Stock `4.19.157-perf` intacto:** `BOOT` `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` + `DTBO` `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b`.
- **Referencia Linux `6.6.163` `E7-TI` intacta:** [`boot-e7ti-integrated-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.28/candidates/boot-e7ti-integrated-linux-6.6.img) (`60ebdb89...`) + `dtbo-control-e3-g.img` (`2758b258...`).
- **Orden recomendado en una futura misión física autorizada:** 1) validar `E8-BASE` (confirmar cero regresiones respecto a `E7-TI` con el nuevo `Image.gz` E8) → 2) validar `E8-U` en modo estrictamente solo lectura.
