# MISIÓN 7.24 — Validación Física Controlada de E3-G

**Dispositivo:** Samsung Galaxy A23 4G (`SM-A235M`, SM6225/Khaje, rev09, serial `R58T43LK9LJ`)  
**Candidato probado:** `BOOT` = `boot-control-e3-419.img` (`f5e6cfef...`) + `DTBO` = `dtbo-control-e3-g.img` (`2758b258...`)  
**Resultado global:**
- **ABL / libufdt / ExitBootServices / Transferencia al kernel:** **PASS FÍSICO COMPLETO (100 % CONFIRMADO EN DOS ARRANQUES CONSECUTIVOS `RWC=139` Y `RWC=140`)**
- **Linux 4.19.157 (arranque inicial y SMP 8 CPUs):** **PASS hasta `t = 0.954 s` (`RWC=139`) / `t = 0.960 s` (`RWC=140`)**
- **Android / userspace:** **NO ALCANZADO** debido a un **Kernel Panic secundario en `4.19.157` (`s2mu106_update_reg+0x2c/0x120`)**, cuya causa raíz queda demostrada abajo y es **100 % ajena a ABL y a `dtbo-control-e3-g.img`** (proviene del orden invertido de hermanos `flash_led` / `s2mu106@3D` introducido por `fdtoverlay` al pre-fusionar `boot-control-e3-419.img` en Misión 7.18).
- **Recuperación del dispositivo:** **100 % RECUPERADO** restaurando exclusivamente `BOOT` y `DTBO` originales (`backup-live-2026-12-04`); Android 4.19.157 + ADB + hashes de particiones verificados byte a byte.

---

## 1. Fase A — Resumen de Preflight (8/8 PASS)

Informe completo en `control-e3-g-preflight-2026-12-05/PREFLIGHT_REPORT.md` (17/17 checksums verificados en `PREFLIGHT_SHA256SUMS.txt`):

1. Commit de investigación `81a7202f16aee4109fcf0be8ab31217508dff09b` en `ci-repo` y **30/30** checksums de `MISSION_7_23_SHA256SUMS.txt`: **OK**.
2. Dispositivo en línea por ADB (`R58T43LK9LJ`), `Linux 4.19.157-perf`, `sys.boot_completed = 1`, `reset_reason = MPON`, `RWC = 138`, particiones activas `/dev/block/by-name/{boot,dtbo}` idénticas a los respaldos originales: **OK**.
3. Respaldos originales `backup-live-2026-12-04/{boot.img,dtbo.img,recovery.img,vbmeta.img}` verificados (**4/4 OK**), `heimdall v2.2.2` operativo y particiones PIT (`BOOT`, `DTBO`) verificadas: **OK**.
4. `boot-control-e3-419.img` (`19,378,176` B, SHA256 `f5e6cfef2cbfe575590adf9733cdb2fc4c881b6e9f266e4c46163209af857269`): **idéntico a E3-F**.
5. `dtbo-control-e3-g.img` (`4,096` B, SHA256 `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a`): **verificado**.
6. Padding incluido dentro de `fdt_totalsize` de `Entry[1]`: `used = 364` B (`off_strings=296 + size_strings=68`), `fdt_totalsize = 3896` B, `internal_fdt_pad = 3532` B (`trailing_all_zero = True`): **verificado**.
7. Entrada seleccionada por ABL (`Entry[1]`, `dt_offset = 200`, `dt_size = 3896 == fdt_totalsize`) coincide con `qcom,msm-id = <0x206 0x10000>` y `qcom,board-id = <0x10022 0x09>`, mientras `Entry[0]` (`101` B) solo contiene `dtbo-version = <1>`: **verificado**.
8. Re-validación offline con el harness de Misión 7.23 (`repro_harness_ubsan_mem` y `repro_harness_o0`): **PASS (`EXIT=0`)**, `ABL out_fdt_size = 520,412`, `used = 517,109`, `slack = +3,303` B.

---

## 2. Fase B — Cronología exacta de la prueba física (UTC)

Registrada en `control-e3-g-test-2026-12-05/timeline.log`, `observation-90s.log` y `CONTROL_E3_G_USB_EVENTS.log`:

| Timestamp (UTC) | Evento | Evidencia / Resultado |
| :--- | :--- | :--- |
| `2026-12-05T23:37:27Z` | Inicio de monitorización USB (`udevadm monitor`) | `CONTROL_E3_G_USB_EVENTS.log` activo |
| `2026-12-05T23:37:53Z` | `adb -s R58T43LK9LJ reboot download` | Desconexión USB ADB en `23:37:56.717Z` |
| `2026-12-05T23:38:05Z` | Modo Download detectado (`t = 10 s`) | `04e8:685d` + `heimdall detect` = `Device detected` |
| `2026-12-05T23:38:31Z` | Inicio de flasheo único `BOOT E3 + DTBO E3-G` | `heimdall flash --BOOT ... --DTBO ...` |
| `2026-12-05T23:38:37Z` | Fin de flasheo (`rc = 0`) y reinicio automático | `BOOT` 100 % OK, `DTBO` 100 % OK; USB desconectado `23:38:37.788Z` |
| `2026-12-05T23:38:38Z` – `23:39:54Z` | Dos arranques de E3-G (`RWC=139` y `RWC=140`) con bootloop tras Kernel Panic a `0.954 s` / `0.960 s` | `USB: NONE`; el usuario interrumpe el ciclo sin watchdog prolongado |
| `2026-12-05T23:39:55Z` | Re-entrada a Modo Download (`t = 77 s`) | `Bus 003 Device 043: ID 04e8:685d`, `heimdall detect` = `0` |
| `2026-12-05T23:40:49Z` | Inicio de recuperación exclusiva `BOOT` + `DTBO` originales | Verificación SHA256 de respaldos 2/2 OK antes de flashear |
| `2026-12-05T23:40:58Z` | Fin de recuperación (`rc = 0`) y reinicio | `BOOT` y `DTBO` originales restaurados |
| `2026-12-05T23:41:24Z` | Android + ADB en línea (`t = 27 s`) | `R58T43LK9LJ`, `4.19.157-perf`, `sys.boot_completed = 1` |
| `2026-12-05T23:41:50Z` | Extracción forense completa finalizada | `reset_reason = KPON`, `RWC = 140`, `last_kmsg.log`, `reset_klog.log`, `reset_history.log`, `reset_summary.html`, `reset_tzlog.log`, hashes `/dev/block/by-name/{boot,dtbo}` idénticos a stock |

---

## 3. Fase C — Evaluación de hitos obligatorios

Todos los hitos de ABL y transferencia al kernel quedan demostrados con líneas literales extraídas de `control-e3-g-test-2026-12-05/last_kmsg.log` (arranque E3-G #1 `RWC=139`, líneas 14268–15356, y arranque E3-G #2 `RWC=140`, líneas 17125–18216):

| Hito de Misión 7.24 | Estado físico | Evidencia literal (E3-G Boot #1 `RWC=139` y Boot #2 `RWC=140`) |
| :--- | :---: | :--- |
| **Ausencia del Data Abort en RVA `0x47280`** | **PASS** | Cero apariciones de `data fault` / `0x13E3B6280` / `FAR 0x0` / `Not enough space` en ambos arranques E3-G |
| **Finalización de la serialización del FDT (`ufdt_to_fdt`)** | **PASS** | `Apply Overlay` finaliza sin error y ABL lee `Final Dtb version = 0` y `!!!!!!! Dtbo_Version = 0` |
| **`Apply Overlay total time`** | **PASS** | Boot #1: `{ 5757759 }[ ABL ] Apply Overlay total time: 144 ms`<br>Boot #2: `{ 18638702 }[ ABL ] Apply Overlay total time: 144 ms`<br>*(Referencia Stock 242 KiB DTBO en recuperación: `314 ms`)* |
| **`Update Device Tree total time`** | **PASS** | Boot #1: `{ 5964000 }[ ABL ] Update Device Tree total time: 64 ms`<br>Boot #2: `{ 18844242 }[ ABL ] Update Device Tree total time: 64 ms` |
| **`Exit EBS`** | **PASS** | Boot #1: `{ 6165575 }[ XBL ] Exit EBS [ 6161] UEFI End`<br>Boot #2: `{ 19045755 }[ XBL ] Exit EBS [19050] UEFI End` |
| **Transferencia de control al kernel** | **PASS** | Inmediatamente tras `Exit EBS`, el kernel emite `<5>[ 0.000000] [0: swapper: 0] Linux version 4.19.157-perf ...` |
| **Arranque de Linux 4.19.157** | **PASS parcial (hasta `0.954 s`)** | `Machine model: Samsung Galaxy A23 4G (SM-A235M, rev09)`, `androidboot.dtbo_idx=1 androidboot.dtb_idx=0 androidboot.revision=9`, `smp: Brought up 1 node, 8 CPUs` (`CPU0`..`CPU7` `[Running]`), `i2c_geni 4a84000.i2c`, `s2mu106_i2c_probe : ver=0x1`, `s2mu106_pmeter_probe` OK, `pn547_probe` OK; panic a `0.954 s` (`RWC=139`) y `0.960 s` (`RWC=140`) |
| **Android y ADB operativos bajo E3-G** | **NO ALCANZADO** | Interrumpido por Kernel Panic en `s2mu106_update_reg+0x2c/0x120` a `0.954 s` (causa raíz en Sección 5) |
| **Extracción de `/sys/firmware/fdt` bajo E3-G** | **NO APLICABLE** | No se alcanzó userspace bajo E3-G; no obstante, `Machine model` y `Kernel command line` (`chosen/bootargs` inyectado por ABL) sí fueron verificados en `e3g-boot1-full-kernel.log`, confirmando `androidboot.dtbo_idx=1`, `RAM Partitions` y `UpdateDeviceTree` íntegros |

---

## 4. Comparación directa: E3-F frente a E3-G

| Dimensión | **E3-F** (Misión 7.22) | **E3-G** (Misión 7.24) |
| :--- | :--- | :--- |
| **`BOOT` flasheado** | `boot-control-e3-419.img` (`f5e6cfef...`) | **Idéntico** (`f5e6cfef...`) |
| **DTS fuente de `DTBO entry 1`** | `e3-f-entry-1.dts` (`/__fixups__ {}`, `fragment@0` vacío) | **Idéntico** (0 líneas de diff en DTS) |
| **`fdt_totalsize` (`dt_size`) de `entry 1`** | `364` B (`slack = 0` B) | **`3,896` B** (`internal_fdt_pad = 3,532` B) |
| **Capacidad `out_fdt_size` asignada por ABL** | `516,516 + 364 = 516,880` B (`0x7E310`, confirmado en `X26 = 0x7E310` del dump real de E3-F) | `516,516 + 3,896 = 520,412` B (`+3,303` B sobre los `517,109` B requeridos) |
| **Resultado en `output_property_to_fdt()`** | **Data Abort NULL ptr** en `PC = 0x13E3B6280` (RVA `0x47280`), `FAR = 0x0`, `X8 = 0x0`, `X22 = 0xFFFFFFFD` (`-3`), `X23 = 0x17` (`23`), `X27 = 0x40` (`64`), `X1 = 0x2000` (`8192`) | **ÉXITO limpio** (0 errores de `libufdt`) |
| **`Apply Overlay total time`** | Nunca alcanzado | **`144 ms`** (x2 arranques) |
| **`Update Device Tree total time`** | Nunca alcanzado | **`64 ms`** (x2 arranques) |
| **`Exit EBS`** | Nunca alcanzado | **`Exit EBS [ 6161] UEFI End`** / **`[19050]`** |
| **Ejecución de Linux 4.19.157** | Nunca alcanzado (`CPU1..7 Power Collapsed`) | **Sí** (`Linux 4.19.157-perf`, `8 CPUs Running`, hasta `t = 0.954 s`) |
| **Upload Cause final (`reset_history`)** | `TZBSP_ERR_FATAL_NON_SECURE_WDT` tras Data Abort en ABL | `0xc8000000 / KERNEL PANIC (s2mu106_update_reg+0x2c/0x120)` dentro del kernel 4.19 |

> **Nota forense adicional:** El dump real de registros de E3-F en `control-e3-f-test-2026-12-05/last_kmsg.log` (líneas 23832–23855) confirma bit a bit el modelo offline de Misión 7.23: `X26 = 0x7E310` (`516,880` = `out_fdt_size`), `X27 = 0x40` (`64` = `off_dt_struct`), `X23 = 0x17` (`23` = `len` de `/__symbols__/cam_ppi1`), `X28 = 0x26` (`23 + 15`), `X1 = 0x2000` (`8192` = `dict->mem_size`), `X11 = 0x334B` (`13131` = `HASH_BASE`), `X22 = 0xFFFFFFFD` (`-3`), `X30 = 0x13E3B60C0` (`LR RVA 0x470c0`) y `PC = 0x13E3B6280` (`RVA 0x47280`).

---

## 5. Diagnóstico exacto del Kernel Panic a `t = 0.954 s` (ajeno a ABL / E3-G)

En ambos arranques de E3-G (`RWC=139` y `RWC=140`), Linux `4.19.157-perf` alcanza `do_one_initcall` → `s2mu106_led_driver_init` y falla en la misma secuencia exacta (`e3g-boot1-full-kernel.log`, líneas 798–811):

```text
[    0.953138] s2mu106_led_probe: s2mu106_fled start
[    0.953549] s2mu106_led_dt_parse_pdata : could not find led sub-node np
[    0.953558] s2mu106_led_probe: not found leds dt! ret=-22
[    0.953577] leds-s2mu106: probe of leds-s2mu106 failed with error -1
[    0.953592] s2mu106_led_driver_init: s2mu106_fled i2c_add_driver start...
[    0.953880] s2mu106_led_i2c_probe i2c addr = 0x74 g_fled_data=          (null)
[    0.953953] s2mu106_fled_set_mode: channel: 1, mode: 2
[    0.953991] Unable to handle kernel read from unreadable memory at virtual address 00000000000000e8
pc : s2mu106_update_reg+0x2c/0x120   (x0 = struct i2c_client *i2c = NULL)
lr : s2mu106_fled_set_mode.isra.0+0x128/0x1c4
```

### Causa raíz verificada en fuente (`kernel-4.19.157/drivers/leds/leds-s2mu106.c:911-922`)
1. `s2mu106_led_dt_parse_pdata()` busca el nodo hermano `flash_led` mediante:
   ```c
   led_np = dev->parent->of_node;               // apunta a s2mu106@3D
   np = of_find_node_by_name(led_np, "flash_led");
   ```
2. En Linux, `of_find_node_by_name(from, name)` recorre la lista plana `allnodes` **únicamente hacia adelante a partir de `from`** (`s2mu106@3D`).
3. Comparando el orden de nodos hermanos bajo `i2c@4a84000`:
   - **Stock `running.dts`** (fusionado en caliente por `libufdt` de ABL):
     - Línea `11693`: `s2mu106@3D`
     - Línea `11768`: `flash_led` (**DESPUÉS** de `s2mu106@3D` → `of_find_node_by_name` lo encuentra).
   - **`boot-control-e3-419.img`** (pre-fusionado offline en Misión 7.18 con `fdtoverlay` de `libfdt`, que inserta nodos nuevos de overlay al inicio del padre):
     - Línea `12862`: `flash_led` (**ANTES** de `s2mu106@3D`!).
     - Línea `12928`: `s2mu106@3D`.
4. Al estar `flash_led` antes que `s2mu106@3D` en el DTB pre-fusionado de `boot-control-e3-419.img`, `of_find_node_by_name` devuelve `NULL`, `s2mu106_led_probe` aborta dejando `g_fled_data == NULL`, y `s2mu106_led_i2c_probe` (`0x74`) desreferencia `s2mu106->i2c == NULL` al llamar a `s2mu106_update_reg()`.

### Conclusión sobre el impacto en Linux 6.6
- **El problema de ABL está 100 % resuelto y validado físicamente.** `dtbo-control-e3-g.img` (`dtc -@ -S 3896`, `4096` B) demuestra físicamente en el hardware real que ABL supera por completo `ufdt_apply_multi_overlay`, `ufdt_to_fdt`, `UpdateDeviceTree` y `ExitBootServices`, entregando el control al kernel sin modificar el bootloader propietario.
- El panic en `leds-s2mu106.c` es exclusivo del artefacto de control 4.19 pre-fusionado con `fdtoverlay` y del driver propietario 4.19 de Samsung; **no existe en nuestro árbol de Linux 6.6** (donde el DTB se compila directamente desde DTS nativo y no usa `leds-s2mu106.c`).
- Siguiendo las instrucciones de la misión, **nos detenemos aquí y presentamos la evidencia completa** antes de preparar cualquier prueba con Linux 6.6 (o, si se deseara como control opcional adicional, un `boot-control-419` pre-fusionado con `libufdt` en lugar de `fdtoverlay` para preservar el orden de nodos hermanos).

---

## 6. SHA256 de los artefactos de Misión 7.24

### 6.1 Preflight (`control-e3-g-preflight-2026-12-05/PREFLIGHT_SHA256SUMS.txt` — 17/17 OK)
```text
c381d6bd8000a2b53671fedec9ed62a0cf44013b635a64d65716bf1fa81ce1cb  adb-devices.txt
d3430394ef944458468133f630eac2fd84976b36e299aeb41b0d53669e551073  android-state-before.txt
8618222b6dcd4dee34ebf3e0fe2c06e258e7d493b7d1f53a84811bc96d09c44e  last_kmsg-before.log
11679b82c920a9f0a95c64c242aa04e693a07a0ddfc231061569d11c3ea9ac73  lsusb-before.txt
03929f62eda2e114887d44605fb121844b869a229781eed4c2e3e3d946aafdd5  offline-recheck-e3g.dtb
03929f62eda2e114887d44605fb121844b869a229781eed4c2e3e3d946aafdd5  offline-recheck-e3g-o0.dtb
4e10d66f670de8e12209f79ca155341da20a189a037524e9cbd06696d8a1e38b  partition-hashes-before.txt
12aaa4771139a64bc4559a7c6f504c13b58a4da23a19b017da9f011a72c81938  pmsg-ramoops-0-before.bin
c9823d5b8362512ec193fb8bf4db9948dc24e93cdfb7d19b199882122115bec0  preflight-status.json
c729b8addc9506976eb807aa3eef2e784e3d709c97356e0a03d272db83c9211d  pstore-before.txt
8c771aae97a2209e0e177cb43df6c18a1c1604380f79d8209af56bf9976c365d  reset_history-before.log
7bd200bb0331581ec05ee1ff67a6ff8a82a171cf8c8333602b3cd37acc372a67  reset_klog-before.log
c1305ce68b200b852906bf28f0cb3fa77132d49c1c7b0a080c9ac9efa2909642  reset-reason-before.log
d6a4031733610bb080d0bfa794fcc9dbdcff74834aeaab7c6b927e21e9754037  reset-rwc-before.log
abaeb479e848e62892e2ef2410b18bcd328aad40dcc5bd0aa5916079135692b5  reset_summary-before.html
539148b8d6abb72075470342974b42973c5c8855cce0800322a6a4209e86d2f1  start-utc.txt
59d969b183e70ae2b22a5d9dcc4579edc7fa1ab91e9bf3d90d0df9e9ba2810ef  PREFLIGHT_REPORT.md
```

### 6.2 Evidencia física E3-G (`control-e3-g-test-2026-12-05/E3G_EVIDENCE_SHA256SUMS.txt` — 26/26 OK)
```text
44fafba1d423d7777266cfbe5fb0350d14ddff2002ca95a8d5ffa1c158e89e59  CONTROL_E3_G_USB_EVENTS.log
8164f2cb54ad75921c9df77945ee96d8041c91c08746fc43b6038986f9f4af9b  adb-after.log
7329c4817cc0ca9c49e28496284bbb564c207cc55d62433fd7661067a8f75625  boot_stat.log
c1310bc76beef1fdcd4505bb4f6524c004955bdbef8348342767d2d464a9bdb9  e3g-boot1-abl-and-early-kernel.log
21ad24bc901452a9041feb353cec999d74ec855b0c6a7bc88953af9708d9548d  e3g-boot1-full-kernel.log
741a84bc0c3451fc9a751ab60e0eb7a52481f20f3cfa424d1674f8415065708f  e3g-boot1-panic-context.log
960928a71fe31120abea732c0baeff6ceffc18a988d70a6274b880b53be93b9d  enhanced_boot_stat.log
38ba9867ff6cf3d7c8d1e7c42152c956bb3580cba25ff6bb2d1dae80ba0b5891  heimdall-detect-before.txt
c153fe2c3a826f720393d1fb04be62455f12dfa6d9cada367143e7a0bb3b398e  heimdall-flash-e3-g.log
32cc87498779958a164a8a1bd3570f44efb3fe7e0015e5ecb5e98ec2a958f75d  heimdall-restore-e3-g.log
b20c0fc8389e4373e9f84cbd74a8b24add000505c21607c559ec32c4da053548  last_kmsg.log
04295a6dcc3d08eada1e890bd7cdb8ec2fa33100a99f4ee4ee90fcfa0e973715  lsusb-after-90s.txt
310ce953b9ceac7e42d2b47d0e1a2c144d41a23a79043f63e7bf91fb4221423a  lsusb-download.txt
fba977a4633a037f8eea38b7c5cae88e7cb8c9e3104cfeddd1d838350afd2fa9  observation-90s.log
4e10d66f670de8e12209f79ca155341da20a189a037524e9cbd06696d8a1e38b  partition-hashes-after.txt
8a149add735670097ece6a7c7ab0e6338a22a118d860150948f05baa8972f6a8  proc-log-nodes.txt
fbb2f673ee37b32b73de85fc298b41f4ab126a1371b7d8c8bb345749eee0c9bd  pstore-after-ls.log
1d7fcf6339be4258a2a58aa5d6156f12efccaeabf2f936b7f7e269d0533b55cb  reset-reason-after.log
dbae772db29058a88f9bd830e957c695347c61b6162a7eb9a9ea13def34be56b  reset-rwc-after.log
941b4bc843206c040fd9e80f964bafd33375f50c61a562f8c0450a4ec62f99ae  reset_history.log
feb30078a6b39a7ab774f792ca9557613d378286e1c0e07b1523fc18290af60f  reset_klog.log
50ec33deea0421003aa6910977ed8e2f01b6cd5142d33fd4986abb1a587538bb  reset_summary.html
07f28986d30955739cff707929358c3420321779af692d3dd0e86d55efd857a7  reset_tzlog.log
31f175d06e2cb3e66f7c0bb0c77eeeb107839748b6e1354e9b5c2d6033388612  state-after.log
0fb1f3107abcc481f96f1b3505407548c7a0741c264f2b1a9de877e7c9852a53  test-start-utc.txt
2d17bb4808b6c1199db4e477d9d959a16df68c6f69f510187e9e1ef75dbd36a7  timeline.log
```
(El hash de `PREFLIGHT_REPORT.md` y de este `MISSION_7_24_REPORT.md` se validan y registran en `mission-7.24/MISSION_7_24_SHA256SUMS.txt`.)
