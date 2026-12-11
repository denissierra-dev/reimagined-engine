# OPENTOUCH_INTEGRATION_REPORT — Auditoría T5, Reconciliación de Parches y Auditoría OpenGPU G4

- **Misión:** 7.39 — Integración OpenTouch-A23 sobre `E8-DU-STABLE`
- **Fecha:** 2026-12-10
- **Referencias OpenTouch auditadas íntegramente antes de modificar el árbol:**
  - Integración original: `b57fa0e9401c0eed5a3115cb74e6c0b10a546494`
  - Worktree OpenTouch: `09e583c7705e11a2d9894a6f08b6a7108ac18f97` (`opentouch/a23-6.6`)
  - Repositorio documental: `1463ba2738812189beb0d2e0974771f7eda7cb57` (`OpenTouch-A23/`, 9 documentos leídos íntegramente)
- **Base congelada preservada:** `E8-DU-STABLE` (`c6269aa19`, 50 parches `0001`–`0050`, CI `d2fe976`, `boot-e8-du-stable-linux-6.6.img` `d3f1e6a3...`).

---

## 1. Verificación del cierre C11 de Misión 7.38 y referencias congeladas

| Artefacto / Referencia | SHA-256 esperado (Misión 7.38) | Verificación local (`2026-12-10`) | Estado |
|---|---|---|---|
| Stock `boot.img` (`backup-live-2026-12-04`) | `fdf5835166de0260fe6d7b4ee54fdb82544dda6202a6de43b9444ba52f88274f` | `EXACT MATCH` | **PASS** |
| Stock `dtbo.img` (`backup-live-2026-12-04`) | `9d490f7e2d69d87ed84a59f6d53437a8bc685bfde4f6a822d057af6bfcf98a8b` | `EXACT MATCH` | **PASS** |
| `boot-e8-du-stable-linux-6.6.img` | `d3f1e6a37dc10429b54c7e0b67417a73b2d16d5e02bec67cc8ed380c6b124829` | `EXACT MATCH` | **PASS (CONGELADO)** |
| `boot-e8-d-drm-diag7-linux-6.6.img` | `51c5f1e3e2ed247bea02179b76eb61f0b7bac4167a0628bcda0edf272967c1ef` | `EXACT MATCH` | **PASS (CONGELADO)** |
| `boot-e8-u5-ro-linux-6.6.img` | `28c450c2124670dbfe80577fb706ad716819d312d57b4fa9ab3254d68e45973a` | `EXACT MATCH` | **PASS (CONGELADO)** |
| `dtbo-control-e3-g.img` | `2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a` | `EXACT MATCH` | **PASS (CONGELADO)** |
| 6 regiones GPT `sda–sdf` (`MISSION_7_38_SHA256SUMS.txt`) | `2edd20bf...`, `90334e8f...` (×2), `7e8bd378...`, `14523e4e...`, `2da58a67...` | Cierre C11 (`297ab1c`) íntegro; re-verificación live pendiente al reconectar ADB | **C11 VERIFICADO** |

---

## 2. Hallazgos críticos de la auditoría T5 sobre OpenTouch-A23 (`b57fa0e94` / `09e583c77`)

Como OpenTouch-A23 T4 entregó código fuente sin compilación kernel ni validación física, la auditoría exhaustiva T5 detectó y corrigió **7 defectos reales** (3 de compilación/integración y 4 de protocolo hardware) antes de generar la serie definitiva `0051`–`0055`:

| # | Severidad | Defecto hallado en `b57fa0e94` / `09e583c77` | Evidencia exacta | Corrección aplicada en Misión 7.39 |
|---|---|---|---|---|
| **T5-1** | **Bloqueante (build)** | `drivers/input/touchscreen/Makefile` perdió la línea `obj-$(CONFIG_TOUCHSCREEN_NOVATEK_NT36672C_SPI) += novatek-nt36672c-spi.o` en el commit de integración `b57fa0e94` (`git diff 09e583c77 b57fa0e94`). | El driver nunca se habría compilado en `vmlinux`. | Restaurada entrada en `Makefile` (parche `0053`). |
| **T5-2** | **Bloqueante (build)** | Redefinición de función `nvt_get_le32()`: definida `static inline` en `novatek-nt36672c-core.h:51` y redefinida `static` en `novatek-nt36672c-spi.c:163`. | Error inmediato de compilación C (`redefinition of 'nvt_get_le32'`). | Eliminada definición duplicada en `novatek-nt36672c-spi.c` (parche `0053`). |
| **T5-3** | **Bloqueante (Kconfig/W=1)** | `Kconfig` contenía `select INPUT_MT` (símbolo inexistente en Linux `6.6`); además `85f881753` eliminó el prototipo `W=1` `int s2dps01a01_configure(bool enable);` en `s2dps01a01.c`. | `Kconfig` warning de símbolo no definido + warning `-Wmissing-prototypes` en `W=1`. | Eliminado `select INPUT_MT`; `s2dps01a01.c` preservado intacto sin cambios (parches `0051`/`0053`). |
| **T5-4** | **Bloqueante (hardware)** | Trim ID **`NT36672C` (`0x0C xx xx 72 66 03`)** ausente de `nvt_chip_id_supported()`, `EVENT_BUF_ADDR` fijado a `0x21C00` y longitud BLD CRC fijada a 2 bytes (`hw_crc = 1`). | En Samsung `nt36xxx_mem_map.h:390`, `0x0C 72 66 03` usa `NT36675_memory_map` (`EVENT_BUF_ADDR = 0x22D00`, `hw_crc = 2`, 3 bytes). Prueba matemática: `nt36672_a23_csot.bin` tiene `ILM.size = 0x12D17` (**17 bits**), que se truncaría a `0x2D17` con 2 bytes. | Tabla completa `nvt_match_chip_profile()` soportando `NT36672C/NT36675` (`0x22D00`, `hw_crc = 2`, 3 bytes) y `NT36672A/B` (`0x21C00`, `hw_crc = 1`, 2 bytes), más fallback a `0x1F64E` (parche `0053`). |
| **T5-5** | **Bloqueante (hardware)** | `nvt_verify_fw_checksums()` leía `18 × 4 = 72 bytes` desde `R_ILM_CHECKSUM_ADDR (0x3F120)`. | En ICs con `hw_crc >= 1`, `0x3F120..0x3F127` son solo los 8 bytes de `R_ILM`/`R_DLM` (`0x3F128` ya es `ILM_DES_ADDR`); leer 72 bytes habría fallado con `-EILSEQ` en 100 % de arranques. | Reemplazado por `nvt_verify_hw_crc()` equivalente a Samsung `nvt_download_firmware_hw_crc()` + `nvt_read_bld_hw_crc()` + `nvt_log_fw_info()` (parche `0053`). |
| **T5-6** | **Alto (SPI/DMA/IRQ)** | `NVT_FW_CHUNK = 63 KiB` (`order-4` `kmalloc`), carrera entre `devm_request_threaded_irq()` y `disable_irq()`, y pinctrl `qup_spi0_default` heredado a `2 mA` + `bias-pull-up`. | `SE_DMA`/`GPI_DMA` requieren `nents == 1`; ventana de IRQ espuria antes de `prepare()`; señal 9.6 MHz sub-excitada frente a Stock `6 mA`/`bias-disable`. | `NVT_FW_CHUNK = 3968` (`31×128`, 1 página `order-0`), `IRQF_ONESHOT \| IRQF_NO_AUTOEN`, y `qup_spi0_a23_active` (`6 mA`, `bias-disable`) idéntico a Stock `qupv3_se0_spi_active` (parches `0053`/`0054`). |
| **T5-7** | **Medio (binding/notifier)** | `novatek,nt36672c-spi.yaml` no referenciaba `/schemas/spi/spi-peripheral-props.yaml#`; `nt36672c_panel_touch_register()` notificaba a toda la cadena al registrar un oyente tardío. | Cumplimiento estricto `dt_binding_check` y semántica limpia de replay. | Añadido `$ref: /schemas/spi/spi-peripheral-props.yaml#` y replay dirigido `nb->notifier_call()` (parches `0051`/`0052`). |

---

## 3. Reconciliación de la serie de parches (`0001`–`0055`)

Worktree limpio aislado: `/mnt/khaje-linux/home/KhajeCore-A23/worktrees/linux-6.6-e8-touch` (rama `khaje-core/sm6225-6.6-e8-touch`, HEAD `ce4e22f82`, árbol Git `5893903ae33b7c20fbd18a6d39040d87098374f5`).

- **`0001`–`0050`**: **100 % idénticos bit-a-bit** a la referencia congelada `E8-DU-STABLE` (`c6269aa19`).
- **`0051`**: `drm/panel: nt36672c-pm6585jb3: add private touch power lifecycle notifier` (`e4f1fac44`)
- **`0052`**: `dt-bindings: input: touchscreen: add Novatek NT36672C SPI binding` (`5ee078ded`)
- **`0053`**: `input: touchscreen: add audited Novatek NT36672C SPI driver and host core tests` (`7a1aaa4bf`)
- **`0054`**: `arm64: dts: qcom: sm6225-a235m: stage OpenTouch SPI0 binding and add E8-DUT-FT1 DTS` (`7557b9c39`)
- **`0055`**: `arm64: configs: khaje-core-a235m: enable built-in NT36672C SPI touch and evdev` (`ce4e22f82`)

---

## 4. Auditoría de OpenGPU G4 (commit `2339640b6a7c155a0d21c4983ae2687669606489`) — sin activación

Se auditó la serie `48aee3683^..2339640b6a7c155a0d21c4983ae2687669606489` en la rama `integration/a23-6.6-opengpu-g4`:

- `2339640b6` + `7d327db42`: añaden únicamente `arch/arm64/configs/opengpu-a235m-diag.config` (`CONFIG_DRM=y`, `CONFIG_DRM_MSM=y`, `DEBUG_FS`, `DYNAMIC_DEBUG`, `PSTORE`). No activan la GPU ni colisionan con `khaje-core-a235m.config` (donde `DRM`/`DRM_MSM` ya están `=y` por OpenDisplay).
- `53d699ce4`: confirma explícitamente que `&adreno_smmu` (`iommu@59a0000`) debe permanecer `status = "disabled";` en el DT de control para evitar que el proveedor SMMU gráfico se sondee y ejecute reset independientemente de `gpu@5900000`.
- `48aee3683..e1761aaae` + `7c9946750`: soporte Adreno 610 v2, GMU wrapper y ZAP shader mantenidos fuera de esta serie de integración.
- **Acción aplicada en Misión 7.39:** se incorporó únicamente la salvaguarda defensiva `&adreno_smmu { status = "disabled"; };` tanto en `sm6225-samsung-a235m.dts` como en `sm6225-samsung-a235m-e8-dut-ft1.dts`. **Ni la GPU (`gpu@5900000`), ni `gpucc`, ni `gmu`, ni `adreno_smmu` están activados.**
