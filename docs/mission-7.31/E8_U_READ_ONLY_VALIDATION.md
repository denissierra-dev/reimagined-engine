# Informe de Validación de Solo Lectura `E8-U` — Misión 7.31 (Etapa U5)

**Veredicto etapa U5:** **`NOT VERIFIED`**  
**Integridad de almacenamiento UFS:** **`PASS` (CERO escrituras, CERO daños, retorno limpio a Android `4.19.157-perf`)**

---

## 1. Estado de las protecciones contra escritura

- **A nivel de kernel:** `4804000.ufs` abortó en `ufs_qcom_setup_clocks()` (`10.979 s`) **antes** de inicializar el HCI, el enlace UniPro o registrar el host SCSI. No se envió ningún comando SCSI ni operación UFS de escritura, descarte, formateo o aprovisionamiento.
- **A nivel de espacio de usuario:** El initramfs inmutable `khaje-diag-e6-v1.0` mantuvo activa su política `SECURITY=READ_ONLY_ALLOWLIST (no-block-mount, no-dev-mem, no-mmio, no-net)`.
- **Verificación post-recuperación en Android `4.19.157-perf`:** `sys.boot_completed=1`, todas las particiones y datos de usuario intactos, hashes `BOOT` (`fdf58351...`) y `DTBO` (`9d490f7e...`) verificados al 100 %.

---

## 2. Alcance de U5 y lecturas repetidas con SHA-256

- **Reconocimiento automático de tablas GPT (`CONFIG_EFI_PARTITION=y`):** `NOT VERIFIED` en Misión 7.31 (bloqueado por el fallo previo en U3).
- **Lecturas repetidas de sectores seleccionados mediante SHA-256 desde userspace:** **`NOT VERIFIED`** — conforme a la restricción explícita de Misión 7.31, el initramfs E6 se mantuvo intacto y no permite acceso directo de espacio de usuario a `/dev/sd*`. Su ejecución requerirá primero superar U2–U4 con `E8-U2` y posteriormente un lector de solo lectura dedicado y autorizado.
