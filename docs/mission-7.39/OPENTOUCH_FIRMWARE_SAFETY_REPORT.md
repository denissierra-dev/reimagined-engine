# OPENTOUCH_FIRMWARE_SAFETY_REPORT — Seguridad del Firmware Privado y Descarga a SRAM

- **Misión:** 7.39 — Integración OpenTouch-A23
- **Fecha:** 2026-12-10
- **Ruta lógica solicitada por `request_firmware()`:** `tsp_novatek/nt36672_a23_csot.bin` (`/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` en initramfs privado)

---

## 1. Integridad y procedencia del binario local de referencia

| Propiedad | Valor verificado |
|---|---|
| **Archivo de referencia local (solo lectura)** | `/mnt/khaje-linux/home/kernel-4.19.157/firmware/tsp_novatek/nt36672_a23_csot.bin` |
| **Tamaño exacto** | `139 264` bytes (`0x22000`) |
| **SHA-256 esperado** | `3f5b36e3aeac67a0a3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` |
| **SHA-256 medido localmente** | `3f5b36e3aeac67a0a3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` (**EXACT MATCH**) |
| **Marcador de fin / `write_size`** | `"NVT"` en `0x1fffd` → `write_size = 0x20000` (`128 KiB`) |
| **Metadatos internos verificados** | `ver = 0x12` (`~ver = 0xed`, suma `0xff`), `ic_id = 0x02`, `project_id = 0x35`, `panel_id = 0x00` |
| **Particiones parseadas (`18` en total)** | `ILM` (`bin=0x100`, `sram=0x0`, **`size=0x12d17` = `77 079 B`**, `crc=0xfc7060db`), `DLM` (`bin=0x180d0`, `sram=0x27110`, `size=0x4477`, `crc=0x5c2dd8c4`), `13` info (`info[12]`: `size=0xff`), `3` overlays (`0xc47`, `0xa33`, `0x703`) |

---

## 2. Garantía de descarga estrictamente volátil a SRAM (cero programación persistente)

- El controlador Novatek NT36672C del SM-A235M es arquitectura **host-download / no-flash** (confirmado por `nt36xxx_fw_update.c` de Samsung `4.19.157`).
- `drivers/input/touchscreen/novatek-nt36672c-spi.c` **únicamente** ejecuta escrituras SPI a direcciones volátiles SRAM (`0x000000..0x02FFFF`) y registros volátiles de bootloader (`0x3F0FE`, `0x3F100..0x3F133`, `0x3F30E`, `0x3F310`, `0x7FFF80`).
- **No existe ninguna operación de borrado, escritura ni programación de flash/OTP/EEPROM/NVRAM.** Al apagar el panel (`unprepare()`) o reiniciar el equipo, la SRAM del IC pierde su contenido inmediatamente y Stock `4.19.157` recarga su propio binario en el arranque siguiente.

---

## 3. Hallazgos críticos T5 corregidos en el protocolo de descarga y CRC

La auditoría directa frente a `nt36xxx_mem_map.h` y `nt36xxx_fw_update.c` descubrió y corrigió **tres defectos que habrían impedido la descarga y validación CRC en hardware real**:

1. **Perfil `NT36672C` (`0x0C xx xx 72 66 03`) → `NT36675_memory_map` (`hw_crc = 2`, `EVENT_BUF_ADDR = 0x22D00`):**
   - El binario real `nt36672_a23_csot.bin` tiene `ILM.size = 0x12D17` (**17 bits**, `> 65 535`).
   - El código T4 fijaba longitud de 2 bytes (`hw_crc = 1`), truncando `0x12D17` a `0x2D17`, fijaba `EVENT_BUF_ADDR = 0x21C00` y omitía el trim ID `0x0C 72 66 03`.
   - Parche `0053` selecciona dinámicamente el perfil exacto desde la tabla Samsung (`hw_crc = 2` → escritura de 3 bytes en `0x3F118`/`0x3F130` y `EVENT_BUF_ADDR = 0x22D00`; `hw_crc = 1` → 2 bytes y `0x21C00`).
2. **Verificación HW CRC (`0x3F120` y `0x3F124`):**
   - El código T4 leía `18 × 4 = 72 bytes` desde `0x3F120` (invadiendo `ILM_DES_ADDR @ 0x3F128` y otros registros de control), lo que garantizaba `-EILSEQ`.
   - Parche `0053` replica `nvt_download_firmware_hw_crc()` + `nvt_read_bld_hw_crc()`: verifica `EVENT_MAP_RESET_COMPLETE` (`0xA0..0xAF`), lee `BLD_ILM_DLM_CRC_ADDR (0x3F133)`, compara los 4 bytes de `R_ILM_CHECKSUM_ADDR (0x3F120)` contra `0xfc7060db` y los 4 bytes de `R_DLM_CHECKSUM_ADDR (0x3F124)` contra `0x5c2dd8c4`, y lee `EVENT_MAP_FWINFO (0x78)` verificando `fw_ver + ~fw_ver == 0xFF`.
3. **Tamaño de bloque SPI seguro (`NVT_FW_CHUNK = 3968 B`):**
   - Evita asignaciones `kmalloc(64513)` orden 4 y garantiza `nents == 1` (`<= 4096 B`) en `FIFO`, `SE_DMA` y `GPI_DMA`.

---

## 4. Política de aislamiento y redistribución del firmware privado

- **Cero blobs en Git/GitHub:** el binario `nt36672_a23_csot.bin`, cualquier initramfs que lo contenga y cualquier `boot.img` que incluya dicho initramfs **nunca** se añaden a repositorios Git ni se suben a GitHub (`reimagined-engine`).
- **Candidato limpio (`nofw`) vs staging privado autorizado:**
  - En esta fase de preparación se empaqueta y valida `boot-e8-dut-ft1-nofw-linux-6.6.img` (sin blob propietario) y se entrega el script local determinista `stage_private_fw_initramfs.sh` dentro de `/mnt/khaje-linux/home/KhajeCore-A23/first-boot/mission-7.39/`.
  - `stage_private_fw_initramfs.sh` exige confirmación explícita (`--authorized`), verifica `sha256sum == 3f5b36e3aeac67a0a3bc89bd7120b28e0f904faf3df2821131606a23b88064ee` antes de copiar el archivo a `/lib/firmware/tsp_novatek/nt36672_a23_csot.bin` en un initramfs estrictamente privado (`initramfs-e6-drm-touch-diag4-private.cpio.gz`) y empaqueta `boot-e8-dut-ft1-private-linux-6.6.img` localmente en `/mnt/khaje-linux` fuera de Git.
