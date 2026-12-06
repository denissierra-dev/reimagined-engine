# Informe de Prueba Física `E8-BASE` — Misión 7.30 (120 Segundos)

**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, serial `R58T43LK9LJ`)  
**Preflight vivo:** Stock `4.19.157-perf`, `sys.boot_completed=1`, batería `86 %` (`4.217 V`, `32.7 °C`), KernelSU `uid=0`, respaldos `BOOT`/`DTBO` verificados byte-a-byte contra `/dev/block/by-name/{boot,dtbo}`.

---

## 1. Cronología exacta (UTC)

| Evento | Timestamp UTC | Delta / Detalle |
|---|---|---|
| Inicio captura USB continua (`journalctl -k`) | `20:52:46Z` | [`E8_BASE_USB_EVENTS.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.30/E8_BASE_USB_EVENTS.log) |
| `adb reboot download` | `20:52:56Z` | Desconexión `dev 69` (`20:52:58Z`) |
| Detección Download Mode (`04e8:685d`) | `20:53:08Z` | `+11 s`, `Bus 003 Device 070`, `heimdall detect` = `Device detected` |
| Flasheo único `BOOT` + `DTBO` (`E8-BASE` + `E3-G`) | `20:53:37Z` → `20:53:42Z` | `5 s`, `rc=0`, `BOOT` + `DTBO` 100 % |
| Enumeración Dual-ACM Linux `6.6.163` (`1d6b:0104`) | `20:54:04Z` | **`+22 s`**, `Bus 003 Device 071`, `480 Mbps`, `/dev/ttyACM0` + `/dev/ttyACM1` |
| Snapshot `t=0 s` (captura completa + `dmesg`) | `20:55:26Z` | `UPTIME_LIVE = 73.44 s`, `acm0 = 6 965 B`, `disconnects = 0` |
| Snapshot `t=30 s` | `20:55:54Z` | `acm0 = 10 435 B`, `disconnects = 0` |
| Snapshot `t=60 s` | `20:56:24Z` | `acm0 = 15 097 B`, `disconnects = 0` |
| Snapshot `t=90 s` | `20:56:54Z` | `acm0 = 17 997 B`, `disconnects = 0` |
| Snapshot `t=120 s` (captura completa + `dmesg`) | `20:57:26Z` | `UPTIME_LIVE = 194.67 s`, `acm0 = 23 242 B`, `disconnects = 0` |
| Restauración Stock `4.19.157` (`BOOT` + `DTBO`) | `21:00:03Z` → `21:00:12Z` | `9 s`, `rc=0` |
| Retorno Android `4.19.157-perf` (`sys.boot_completed=1`) | `21:00:53Z` | `+41 s`, hashes `BOOT`/`DTBO` 100 % restaurados |

---

## 2. Evidencia directa del kernel y subsistemas (`E8-BASE`)

- **Identidad kernel:** `Linux 6.6.163-00036-g6583ebc0fce8 #1 SMP PREEMPT Sun Dec 6 20:36:03 UTC 2026 aarch64`
- **Initramfs / PID 1:** `KHAJE_CORE_E6_BOOT=OK`, `ENV_VERSION=khaje-diag-e6-v1.0 (read-only)`, `BOOT_UPTIME_INITIAL=1.07 7.53`, `ELF_RW_CHECK: data=1 bss_zero=1`, `SECURITY=READ_ONLY_ALLOWLIST`.
- **Memoria y CPUs:** `CPU_ONLINE=0-7 (count=8)`, `MemTotal = 3 536 160 kB`, `MemFree = 3 504 872 kB`, `MemAvailable = 3 435 632 → 3 435 640 kB`.
- **Interrupciones (`t=120 s`):** `arch_timer` activo en los 8 CPUs (`374/96/38/42/875/859/956/708`), `glink-rpm = 215`, `dwc3 = 8 099`, `arm-smmu global fault = 0`, `arm-smmu-context-fault = 0`, `qcom_dwc3 DP_HS/DM_HS/SS = 0`.
- **Térmica TSENS (`16/16` zonas en `t=120 s`):** `33.6 °C` (`modem1-thermal`) a `35.1 °C` (`display-thermal`); CPUs `33.9–34.7 °C`.
- **Reguladores PM6125 (`t=120 s`):** `l4 = 880 mV`, `l12 = 1704 mV`, `l15 = 3056 mV` (`use=1`).
- **Dispositivos diferidos:** `0` (`PLATFORM_STATE=devices:39 drivers:976 deferred:0 pstore_files:0`).
- **Initcalls integrados verificados en `E8_BASE_KERNEL_BOOT.log`:** `drm_core_init` (`0`), `dwc3_driver_init`/`dwc3_qcom_driver_init` (`0`, IOMMU group 0), `tsens_driver_init` (`0`), `Bluetooth HCI UART H4/QCA registered`, `ufshcd_core_init` (`0`), `ufs_qcom_pltform_init` (`0`), `qnoc_driver_init` ×4 (`0`, incluyendo `qnoc-sm6225`), `qcom_interconnect_rpm_smd_driver_init` (`0`), `6/6` proveedores Interconnect enlazados (`4480000`, `1880000`, `1900000`, `clk`, `mmrt`, `mmnrt`), `qcom_smd_qrtr_driver_init` (`0`), `pstore_init` (`0`).
- **Ausencia de imagen en pantalla:** Comportamiento esperado conforme a Sección 4 (`MDSS` permanece `disabled` en `E8-BASE`).

---

## 3. Contraste con referencias primarias Linux 6.6

- **ARM64 booting (`docs.kernel.org/6.6/arch/arm64/booting.html`):** Entrada limpia desde Samsung ABL v2 (`kernel_offset 0x8000`, `dtb_offset 0x1f00000`, `ramdisk_offset 0x2000000`).
- **Device Tree usage (`docs.kernel.org/6.6/devicetree/usage-model.html`):** FDT fusionado (`83 569 B`, `+3 870 B` slack) pobló `39` dispositivos activos y respetó `status = "disabled"` en UFS, MDSS, Bluetooth y MPSS.
- **USB Gadget ConfigFS (`docs.kernel.org/6.6/usb/gadget_configfs.html`):** Dual-ACM (`ttyGS0` + `ttyGS1`) enlazado a `4e00000.usb` (`configured`, `high-speed`) sin interrupciones ni `EPROTO`.
- **Ramoops (`docs.kernel.org/6.6/admin-guide/ramoops.html`):** `pstore_init` exitoso (`pstore=0` montado en PID 1, `0` archivos de crash tras prueba y recuperación).
