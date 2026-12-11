# OPENTOUCH_FT6_ROOT_CAUSE_REPORT — Análisis Forense del Falso Error HW CRC en `E8-DUT-FT1`

## 1. Síntoma Físico Observado en Linux `6.6.163-00055-g68b2673f4f0e`

Durante el arranque físico (`t = 2.024–2.653 s`) y tras el ciclo de energía del panel (`panel_cycle 1`, `t = 207.769–213.773 s`), el controlador `novatek-nt36672c-spi` produjo la siguiente secuencia idéntica en ambas ocasiones:

```text
[    2.024486] novatek-nt36672c-spi spi0.0: NT36xxx trim ID 0c0000726603 @ 0x1f64e -> NT36672C/NT36675 (event_buf=0x22d00 hw_crc=2)
[    2.025210] novatek-nt36672c-spi spi0.0: NT36672C firmware tsp_novatek/nt36672_a23_csot.bin parsed: write_size=0x20000 ver=0x12 ic=02 proj=35 panel=00 parts=18
[    2.234118] novatek-nt36672c-spi spi0.0: HW CRC mismatch: flag=0xff ILM 0xffffffff!=0xfc7060db DLM 0xffffffff!=0x5c2dd8c4
[    2.444147] novatek-nt36672c-spi spi0.0: HW CRC mismatch: flag=0xff ILM 0xffffffff!=0xfc7060db DLM 0xffffffff!=0x5c2dd8c4
[    2.652983] novatek-nt36672c-spi spi0.0: HW CRC mismatch: flag=0xff ILM 0xffffffff!=0xfc7060db DLM 0xffffffff!=0x5c2dd8c4
[    2.653128] novatek-nt36672c-spi spi0.0: panel is powered but touch init failed: -84
```

## 2. Evidencia Empírica de Que la Descarga SRAM y el Arranque del Firmware SÍ Tuvieron Éxito

1. **Comunicación SPI0 + GPI DMA validada en lectura y escritura:**
   - El trim ID real de 6 bytes `0c 00 00 72 66 03` se leyó exactamente desde `0x1f64e` tanto en el arranque como tras `panel_cycle 1`.
   - En `/proc/interrupts`, `gpi-dma` IRQ `84` (GPII0 / SE0 `spi0`) registró `319` interrupciones en el arranque y `+314` (`633` total) en `panel_cycle 1`, mientras `gpi-dma` IRQ `85` (GPII1 / SE2 `i2c2`) registró `18` y `+15` (`33` total), con `0` errores SPI y `0` fallos SMMU (`17..22: 0`).
2. **Paso exitoso de `nvt_check_reset_state()` en 6 de 6 intentos:**
   - En `novatek-nt36672c-spi.c:285-296`, `nvt_configure_download()` escribe `0x00` en `0x22d60` (`EVENT_BUF_ADDR | NVT_EVENT_RESET`), escribe `0xAE` en `0x22d50`, activa `NVT_BOOT_RDY_ADDR (0x3f10d) = 1`, espera `5–6 ms` y llama a `nvt_check_reset_state()`.
   - `nvt_check_reset_state()` exige `buf[0] >= 0xA0 && buf[0] <= 0xAF`; si leyera `0x00` (firmware no arrancado) o `0xFF` (bus flotante), haría timeout tras 20 iteraciones e imprimiría `"firmware reset state timeout at 0x22d60"`.
   - **Jamás se imprimió ese timeout en ninguno de los 6 intentos.** El tiempo por intento en arranque fue `208–210 ms` (`50 ms` bootloader reset + `~110 ms` transferencia SPI `128 KiB @ 9.6 MHz` + `5 ms` espera + `~43 ms` configuración/poll).
   - Por tanto, en **6 de 6 intentos**, el MCU Novatek NT36672C verificó internamente los golden CRCs (`ILM=0xfc7060db`, `DLM=0x5c2dd8c4`), salió del ROM bootloader y ejecutó el firmware en SRAM, escribiendo `RESET_STATE_INIT (0xA0..0xAF)` en `0x22d60`.

## 3. Contraste Línea por Línea con Samsung `4.19.157` (`nt36xxx_fw_update.c`)

En `/mnt/khaje-linux/home/kernel-4.19.157/drivers/input/touchscreen/novatek/nt36523_spi/nt36xxx_fw_update.c:954-972`:

```c
/* Set Boot Ready Bit */
nvt_boot_ready();

ret = nvt_check_fw_reset_state(RESET_STATE_INIT);
if (ret) {
    input_err(..., "%s: nvt_check_fw_reset_state failed. (%d)\n", __func__, ret);
    goto fail;
} else {
    break; /* ÉXITO: NO se leen registros BLD HW CRC tras salir del bootloader */
}

fail:
retry++;
if (unlikely(retry > 2)) {
    input_err(..., "%s: error, retry=%d\n", __func__, retry);
    nvt_read_bld_hw_crc(); /* SOLO diagnóstico cuando el MCU quedó detenido en bootloader */
    break;
}
```

Por el contrario, `novatek-nt36672c-spi.c:400-407` ejecutaba:

```c
ret = nvt_configure_download(ts, &image, &reset_state);
if (ret)
    continue;
ret = nvt_verify_hw_crc(ts, &image, reset_state); /* BUG: lee 0x3f133/0x3f120/0x3f124 con FW ya corriendo */
```

Cuando el MCU abandona el ROM bootloader hacia la ejecución normal en SRAM, el banco de registros bootloader `0x3F1xx` queda desconectado por hardware y retorna `0xFF` (`flag=0xff`, `ILM=0xffffffff`, `DLM=0xffffffff`), provocando el falso `-EILSEQ (-84)` que impidió a `nvt_start_io()` ejecutar `enable_irq(89)`.

## 4. Resolución Precisa Requerida (Próximo Parche `0056` / Candidato `E8-DUT-FT2`)

1. Si `nvt_configure_download()` (`nvt_check_reset_state()`) retorna `0`, considerar la descarga SRAM + HW CRC hardware completada (`break;`), verificar `nvt_log_fw_info()` (`EVENT_MAP_FWINFO 0x78`, `(buf[0]+buf[1]) == 0xff`, con hasta 3 reintentos como Samsung `nt36xxx.c:957-1002`), y habilitar IRQ 89 (`GPIO34`).
2. Llamar a `nvt_dump_bld_hw_crc()` **únicamente** en la ruta de error cuando `nvt_check_reset_state()` falle (MCU detenido en bootloader).
3. Observación secundaria a vigilar en `E8-DUT-FT2`: tras `panel_cycle 1` cada reintento tardó `~1.8–2.4 s` frente a `~208 ms` en arranque (sin errores SPI/DMA). Al eliminar los reintentos espurios, una única carga post-ciclo tardará `< 2 s` o menos; medir latencia exacta en FT11.
