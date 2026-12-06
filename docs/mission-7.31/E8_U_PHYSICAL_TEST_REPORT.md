# Informe de Prueba Física `E8-U` — Misión 7.31

**Fecha:** 2026-12-06 UTC  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, serial `R58T43LK9LJ`)  
**Preflight vivo:** Stock `4.19.157-perf`, `sys.boot_completed=1`, batería `86 %` (`4.215 V`, `34.3 °C`), 6 LUNs UFS stock capturados (`sda..sdf`, `KM5P9001DM-B424`, `4096 B/sector`).

---

## 1. Cronología exacta (UTC)

| Evento | Timestamp UTC | Detalle |
|---|---|---|
| Inicio captura USB continua | `21:06:44Z` | [`E8_U_USB_EVENTS.log`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.31/E8_U_USB_EVENTS.log) |
| `adb reboot download` → Download Mode | `21:07:03Z` → `21:07:14Z` | `+10 s`, `heimdall detect` OK |
| Flasheo único `E8-U` + `DTBO E3-G` | `21:07:16Z` → `21:07:23Z` | `7 s`, `rc=0` |
| Enumeración Dual-ACM (`1d6b:0104`) | `21:07:30Z` | **`+8 s`**, `Bus 003 Device 076`, `/dev/ttyACM0` + `/dev/ttyACM1` |
| Snapshot `t=0 s` (`dmesg` completo) | `21:08:47Z` | `UPTIME_LIVE = 72.36 s`, detectado Oops en `ufs_qcom_setup_clocks` (`10.979645 s`) |
| Interrupción controlada (Sección 6) | `21:09:31Z` | Detención inmediata de captura sin panic fatal, `0` desconexiones USB |
| Restauración Stock `4.19.157` | `21:12:21Z` → `21:12:29Z` | `8 s`, `rc=0` (`BOOT` + `DTBO` originales) |
| Retorno Android `4.19.157-perf` | `21:13:10Z` | `+40 s`, `sys.boot_completed=1`, hashes 100 % verificados |

---

## 2. Resumen de telemetría viva capturada (`snap-t000`)

- **Kernel:** `Linux 6.6.163-00036-g6583ebc0fce8 #1 SMP PREEMPT Sun Dec 6 20:36:03 UTC 2026 aarch64`
- **PID 1:** `KHAJE_CORE_E6_BOOT=OK`, `BOOT_UPTIME_INITIAL=0.86 5.89`, `ELF_RW_CHECK: data=1 bss_zero=1`
- **CPUs y memoria:** `8/8` (`0-7`), `MemTotal = 3 536 164 kB`, `MemAvailable = 3 434 372 kB`
- **TSENS (`16/16` zonas):** `37.4–39.3 °C`
- **Reguladores:** `l4 = 880 mV (use=1, open=2)`, `l11 = 1704 mV (use=0)`, `l12 = 1704 mV (use=1)`, `l15 = 3056 mV (use=1)`, `l18 = 1104 mV (use=0, open=1)`, `l24 = 2704 mV (use=0)`.
- **Interrupciones:** `glink-rpm = 45`, `arm-smmu global/context fault = 0 + 0`, `dwc3` activo sin `EPROTO`, `ufs` IRQ `0` (probe abortó antes de registrar handler).
- **Oops capturado en `E8_U_KERNEL_BOOT.log` (`10.979645 s`):** `Unable to handle kernel NULL pointer dereference at virtual address 0000000000000008`, `pc: ufs_qcom_setup_clocks+0x20/0x124`, `lr: ufshcd_setup_clocks+0x5c/0x28c`, `Workqueue: events_unbound deferred_probe_work_func`.
