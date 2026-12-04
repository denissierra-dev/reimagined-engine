# Mapa de Memoria — SM6225 en Samsung Galaxy A23 4G (SM-A235M)

Fuente primaria obligatoria: `/home/denissierra/OpenBluetooth-A23/evidence/a23-running.dts` (DT efectivo extraído del SM-A235M rev 09).

> Regla de seguridad aplicada: **NO** se han modificado, reducido ni eliminado regiones reservadas utilizadas por firmware, TrustZone, hipervisor, PIL, módem o bootloader Samsung. Todas las regiones `no-map` confirmadas en `a23-running.dts` se preservan literalmente en `arch/arm64/boot/dts/qcom/sm6225-samsung-a235m.dts`.

## 1. RAM física observada (`memory` en `a23-running.dts`)

El bootloader Samsung/ABL puebla dinámicamente el nodo `/memory` (4 GiB total, `androidboot.dram_info=01,08,00,4G`):

| Banco | Base física | Tamaño | Rango final (exclusivo) | Notas |
|---|---|---|---|---|
| Banco 0 | `0x40000000` | `0x3dd00000` (989 MiB) | `0x7dd00000` | RAM baja (incluye kernel + carve-outs PIL/SMEM/splash/sec_debug) |
| Banco 1 | `0x80000000` | `0x40000000` (1024 MiB) | `0xc0000000` | RAM media (incluye HDM/RKP/TIMA/KASLR/UH) |
| Banco 2 | `0xc0000000` | `0x80000000` (2048 MiB) | `0x140000000` | RAM alta (incluye `modem_shared_mem@d0000000`) |

## 2. Mapa completo de `reserved-memory` (ordenado por dirección física)

Todas las regiones están **verificadas sin solapamientos** en el DTB compilado `sm6225-samsung-a235m.dtb`:

| Nodo en `sm6225-samsung-a235m.dts` | Base física | Tamaño | Fin exclusivo | Atributos | Propietario / Propósito | vs `sm6115.dtsi` 6.6 | Estado |
|---|---|---|---|---|---|---|---|
| `hyp_mem: memory@45700000` | `0x45700000` | `0x00600000` (6 MiB) | `0x45d00000` | `no-map` | Hipervisor Qualcomm (EL2) | Igual (heredado) | [CONFIRMADO] |
| `xbl_aop_mem: memory@45e00000` | `0x45e00000` | `0x00140000` (1.25 MiB) | `0x45f40000` | `no-map` | XBL / RPM firmware | Igual (heredado) | [CONFIRMADO] |
| `sec_apps_mem: memory@45fff000` | `0x45fff000` | `0x00001000` (4 KiB) | `0x46000000` | `no-map` | TZ Sec Apps | Igual (heredado) | [CONFIRMADO] |
| `smem_mem: memory@46000000` | `0x46000000` | `0x00200000` (2 MiB) | `0x46200000` | `no-map`, `qcom,smem` | SMEM compartido (hwlock `tcsr_mutex 3`) | Igual (heredado) | [CONFIRMADO] |
| `cdsp_sec_mem: memory@46200000` | `0x46200000` | `0x01e00000` (30 MiB) | `0x48000000` | `no-map` | CDSP seguro (en 4.19 `disabled`, reservado en `sm6115.dtsi`) | Heredado | [CONFIRMADO] |
| `pil_modem_mem: memory@49f00000` | `0x49f00000` | `0x07500000` (117 MiB) | `0x51400000` | `no-map` | Imagen PIL MPSS (módem) | **DIFERENTE** (`sm6115`: `0x4ab00000/0x6900000`) | [CONFIRMADO] |
| `pil_video_mem: memory@51400000` | `0x51400000` | `0x00500000` (5 MiB) | `0x51900000` | `no-map` | Imagen PIL Venus (video) | Igual (heredado) | [CONFIRMADO] |
| `wlan_msa_mem: memory@51900000` | `0x51900000` | `0x00100000` (1 MiB) | `0x51a00000` | `no-map` | WLAN MSA (WCN39xx) | Igual (heredado) | [CONFIRMADO] |
| `pil_cdsp_mem: memory@51a00000` | `0x51a00000` | `0x01e00000` (30 MiB) | `0x53800000` | `no-map` | Imagen PIL CDSP | Igual (heredado) | [CONFIRMADO] |
| `pil_adsp_mem: memory@53800000` | `0x53800000` | `0x03b00000` (59 MiB) | `0x57300000` | `no-map` | Imagen PIL ADSP | **DIFERENTE** (`sm6115`: `0x2800000`; AuPad: `0x1e00000`) | [CONFIRMADO] |
| `pil_ipa_fw_mem: memory@57300000` | `0x57300000` | `0x00010000` (64 KiB) | `0x57310000` | `no-map` | Firmware IPA GSI (PAS 15) | **DIFERENTE** (`sm6115`: `0x56100000`; AuPad: `0x55600000`) | [CONFIRMADO] |
| `pil_ipa_gsi_mem: memory@57310000` | `0x57310000` | `0x00005000` (20 KiB) | `0x57315000` | `no-map` | IPA GSI | **DIFERENTE** (`sm6115`: `0x56110000`; AuPad: `0x55610000`) | [CONFIRMADO] |
| `pil_gpu_mem: memory@57315000` | `0x57315000` | `0x00002000` (8 KiB) | `0x57317000` | `no-map` | Adreno 610 zap-shader | **DIFERENTE** (`sm6115`: `0x56115000`; AuPad: `0x55615000`) | [CONFIRMADO] |
| `cont_splash_memory: splash_region@5c000000` | `0x5c000000` | `0x00f00000` (15 MiB) | `0x5cf00000` | `no-map`, `label = "cont_splash_region"` | Framebuffer splash continuo de ABL | Renombrado/etiquetado para ABL | [CONFIRMADO] |
| `dfps_data_memory: dfps_data_region@5cf00000` | `0x5cf00000` | `0x00100000` (1 MiB) | `0x5d000000` | `no-map`, `label = "dfps_data_region"` | Datos DFPS de pantalla | Etiquetado para ABL | [CONFIRMADO] |
| `removed_mem: memory@60000000` | `0x60000000` | `0x06300000` (99 MiB) | `0x66300000` | `no-map` | Carve-out TZ/firmware Qualcomm | **DIFERENTE** (`sm6115`: `0x3900000`) | [CONFIRMADO] |
| `sec_debug_mem: memory@78100000` | `0x78100000` | `0x00900000` (9 MiB) | `0x78a00000` | `no-map` | Samsung `sec_debug` / `sec_log` | Nuevo (SM-A235M) | [CONFIRMADO] |
| `ss_plog_mem: memory@78a00000` | `0x78a00000` | `0x00200000` (2 MiB) | `0x78c00000` | `no-map` | Samsung `ss_plog` | Nuevo (SM-A235M) | [CONFIRMADO] |
| `ramoops@78c00000` | `0x78c00000` | `0x00100000` (1 MiB) | `0x78d00000` | `compatible = "ramoops"` (4×256 KiB) | Consola persistente pstore/ramoops | Nuevo (SM-A235M) | [CONFIRMADO] |
| `hdm_mem: memory@9fb00000` | `0x9fb00000` | `0x00001000` (4 KiB) | `0x9fb01000` | `no-map` | Samsung HDM | Nuevo (SM-A235M) | [CONFIRMADO] |
| `rkp_mem: memory@b0200000` | `0xb0200000` | `0x00200000` (2 MiB) | `0xb0400000` | `no-map` | Samsung RKP / EL2 | Nuevo (SM-A235M) | [CONFIRMADO] |
| `tima_mem: memory@b1c00000` | `0xb1c00000` | `0x00100000` (1 MiB) | `0xb1d00000` | `no-map` | Samsung TIMA | Nuevo (SM-A235M) | [CONFIRMADO] |
| `kaslr_mem: memory@b1fff000` | `0xb1fff000` | `0x00001000` (4 KiB) | `0xb2000000` | `no-map` | Semilla KASLR bootloader | Nuevo (SM-A235M) | [CONFIRMADO] |
| `uh_heap_mem: memory@b2000000` | `0xb2000000` | `0x00e00000` (14 MiB) | `0xb2e00000` | `no-map` | Samsung uH (micro-hypervisor) heap | Nuevo (SM-A235M) | [CONFIRMADO] |
| `modem_shared_mem: memory@d0000000` | `0xd0000000` | `0x06000000` (96 MiB) | `0xd6000000` | `no-map` | Memoria compartida de módem (SM-A235M) | Nuevo (SM-A235M) | [CONFIRMADO] |

> Nota: `rmtfs_mem@89b01000` de `sm6115.dtsi` fue eliminado en `sm6225-samsung-a235m.dts` porque no existe en `a23-running.dts`. Cuando OpenModem integre el flujo `rmtfs`, deberá coordinarse si requiere un pool dedicado o usa `modem_shared_mem`.

## 3. SMMU / IOMMU y DMA

- **`apps_smmu@0c600000`** (`qcom,sm6115-smmu-500`, `arm,mmu-500`, tamaño `0x80000`, 64 bancos de contexto):
  - `qupv3_id_0`: SID `0xe3`, máscara `0x0` [CONFIRMADO]
  - `gpi_dma0`: SID `0xf6`, máscara `0x0` [CONFIRMADO]
  - `ufs_mem_hc`: SID `0x100`, máscara `0x0` [CONFIRMADO]
  - `usb` (`dwc3`): SID `0x120`, máscara `0x0` [CONFIRMADO]
  - `mdss`: SID `0x420` (máscara `0x2`), SID `0x421` (máscara `0x0`) [CONFIRMADO]
  - `ipa`: SID `0x140` [INFERIDO / `aupad-linux` + agatti]
- **`adreno_smmu@059a0000`** (`qcom,sm6115-smmu-500`, `qcom,adreno-smmu`, tamaño `0x10000`):
  - `gpu`: SID `0`, máscara `1` [CONFIRMADO]
- **Coherencia DMA**: ninguno de los periféricos base declara `dma-coherent` en `a23-running.dts` (`qcom,gsi-disable-io-coherency` presente en USB); los accesos son DMA no coherentes gestionados por el kernel ARM64/SMMU.
- **CMA**: en Linux 6.6 se utiliza el pool CMA estándar del kernel (`CONFIG_DMA_CMA=y`); las regiones dinámicas Android `qseecom_mem`/`secure_display_memory`/`camera_mem_region` de 4.19 no se reservan estáticamente en el DTS mínimo de Khaje Core.
