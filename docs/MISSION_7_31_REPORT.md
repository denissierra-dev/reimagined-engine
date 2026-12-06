# MISIÓN 7.31 — Validación Física de `E8-U` y OpenUFS — Informe Maestro

**Fecha de ejecución física:** 2026-12-06 UTC (`21:07:03Z` – `21:13:10Z`)  
**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, `rev09`, Qualcomm SM6225 / Khaje, serial `R58T43LK9LJ`)  
**Candidatos flasheados (autorización expresa):**
- `BOOT`: [`boot-e8-u-linux-6.6.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/boot-e8-u-linux-6.6.img) — SHA256 `66981a0ed9534fec98b002dc59cf5ec98d81d3dc52390c079cf27eda4ce3c824`
- `DTBO`: [`dtbo-control-e3-g.img`](file:///mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.29/candidates/dtbo-control-e3-g.img) — SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`

**Resultado global de Misión 7.31:** **INTERRUMPIDA CONFORME A SECCIÓN 6 TRAS IDENTIFICAR 2 CAUSAS RAÍZ EXACTAS EN 1 LÍNEA (`qnoc-sm6225` `.name` duplicado + bug upstream Linux `6.6.163` `ufs_qcom_setup_clocks()` NULL deref). PHY UFS `4807000.phy` SUPERÓ PROBE FÍSICO (`rc=0`). CERO ESCRITURAS A UFS. STOCK `4.19.157-perf` RESTAURADO Y VERIFICADO.**

---

## 1. Veredictos independientes por etapa (U1–U5)

| Etapa | Veredicto | Evidencia directa y diagnóstico |
|---|---|---|
| **U1 — Arranque general** | **`PASS`** | Flasheo `21:07:16Z` → `21:07:23Z` (`7 s`, `rc=0`); enumeración Dual-ACM en **`+8 s`** (`21:07:30Z`, `Bus 003 Device 076`); `Linux 6.6.163-00036-g6583ebc0fce8`, `8/8` CPUs, `MemAvailable = 3 434 372 kB`, `16/16` TSENS (`37.4–39.3 °C`), `0` desconexiones USB, `0+0` fallos SMMU. |
| **U2 — Interconnect SM6225 Stage I2** | **`FAIL`** | `drivers/interconnect/qcom/sm6225.c:1487` declaró `.driver.name = "qnoc-sm6115"`, colisionando con `sm6115.c` en `platform_driver_register()` (`-EEXIST`). Ninguno de los 6 nodos `qcom,sm6225-*` enlazó (`glink-rpm = 45` IRQs vs `215` en `E8-BASE`), dejando a `4804000.ufs` en `-EPROBE_DEFER` hasta `deferred_probe_timeout` (`10.979 s`). **Corrección exacta (1 línea):** `.name = "qnoc-sm6225"`. |
| **U3 — Controlador y PHY UFS** | **`FAIL` (Host) / `PASS` (PHY `4807000.phy`)** | **PHY UFS QMP v4 (`4807000.phy`, `qcom,sm6225-qmp-ufs-phy`, `qref` XO, `L4A`/`L18A`, orden PCS A235M):** **`probe of 4807000.phy returned 0 after 2552 usecs` (`PASS` físico)**. **Host UFS (`4804000.ufs`):** Oops `NULL pointer dereference at 0x0000000000000008` a `10.979645 s` en **upstream Linux `6.6.163`** `drivers/ufs/host/ufs-qcom.c:1069` (`ufs_qcom_setup_clocks+0x20/0x124`): lee `host->generic_phy` antes de `if (!host) return 0;` (línea `1077`). **Corrección exacta (1 línea):** mover `if (!host) return 0;` antes de `host->generic_phy`. |
| **U4 — DMA y SCSI** | **`NOT VERIFIED`** | El probe del host `4804000.ufs` abortó en `ufshcd_setup_clocks()` antes de inicializar HCI, link startup UIC/DME, DMA o enumeración SCSI. `arm-smmu` faults = `0+0`. |
| **U5 — Lectura controlada** | **`NOT VERIFIED`** | Sin dispositivos SCSI/LUNs enumerados debido al fallo previo en U3; además, conforme a lo documentado en preflight, el initramfs inmutable E6 no permite lecturas directas de sectores `/dev/sd*` con SHA-256 desde espacio de usuario. **Cero escrituras ejecutadas al almacenamiento UFS.** |

---

## 2. Recuperación verificada a Stock `4.19.157-perf` (Sección 8)

- **Restauración Heimdall:** `21:12:21Z` → `21:12:29Z` (`8 s`, `rc=0`, exclusivamente `BOOT` + `DTBO`).
- **Android restaurado (`+40 s`, `21:13:10Z`):** `Linux localhost 4.19.157-perf #1 SMP PREEMPT Thu Nov 26 22:33:49 UTC 2026 aarch64 Toybox`, `sys.boot_completed=1`, sin regresiones.
- **Hashes verificados en `/dev/block/by-name/{boot,dtbo}`:**
  - `boot`: `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` (**MATCH 100 %**)
  - `dtbo`: `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` (**MATCH 100 %**)
- **Registros persistentes capturados:** `reset_klog.txt` (`2.0 MiB`), `last_kmsg.txt` (`2.0 MiB`), `reset_history.txt` (`19 KiB`), `reset_summary.txt` (`25 KiB`), `pstore-dump.txt` (vacío).

---

## 3. Veredicto para siguiente ciclo (`E8-U2` / Misión 7.32)

- **Estado actual de `boot-e8-u-linux-6.6.img` (`66981a0e...`):** **`NO-GO`** para repetir sin corregir los 2 bugs de 1 línea demostrados físicamente.
- **Acción requerida (handoff a integración / OpenUFS):** Aplicar las 2 correcciones exactas de 1 línea (`drivers/interconnect/qcom/sm6225.c:1487` `.name = "qnoc-sm6225"` y `drivers/ufs/host/ufs-qcom.c:1069` mover `if (!host) return 0;` antes de `host->generic_phy`), recompilar en GitHub Actions (`E8-U2`) y solicitar nueva autorización expresa.
