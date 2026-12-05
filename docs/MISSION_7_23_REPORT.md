# MISIÓN 7.23 — Root Cause Analysis: ABL/libufdt NULL Pointer (Data Abort en E3-F)

**Dispositivo objetivo:** Samsung Galaxy A23 4G (`SM-A235M`, SM6225/Khaje, rev09, build `A235MUBS4DXA5`)  
**Binario analizado:** `LinuxLoader.efi` (ABL extraído en Misión 7.17, solo lectura, sin modificaciones)  
**Estado:** **Causa raíz 100 % confirmada** (correlación binaria instrucción por instrucción + reproducción determinista offline en C con `libufdt 780c3b0f` + `libfdt 4.19` + GDB/UBSan)  
**Flasheo:** **DETENIDO** (pendiente de revisión y autorización explícita del usuario)

---

## 1. Resumen ejecutivo

El Data Abort de puntero nulo observado en el experimento **E3-F** (`PC = 0x13E3B6280`, RVA `0x47280`, `LR RVA = 0x470c0`, llamador `0x46d78`, instrucción `ldr w0, [x8]`, `X8 = 0x0`, `FAR = 0x0`, `X22 = 0xFFFFFFFD`) queda **demostrado sin ambigüedad**:

1. **Fase exacta del fallo:** **Serialización del árbol UFDT fusionado hacia el buffer FDT de salida** (`ufdt_apply_multi_overlay` → `ufdt_to_fdt` → `output_ufdt_node_to_fdt` → `output_property_to_fdt` → `fast_fdt_sw_property` inlined → `_fdt_grab_space` → `ufdt_node_dict_add` → `_ufdt_node_dict_find_index_in_ht`).  
   El árbol UFDT se construye correctamente, los fixups (`/__fixups__` vacío) pasan correctamente (a diferencia de E3, que fallaba de forma limpia antes en `ufdt_overlay_do_fixups`), y el merge de fragmentos (`fragment@0` vacío) completa sin error.
2. **Por qué se agota el buffer de salida en E3-F (y no en Stock):**
   - `ufdt_apply_multi_overlay()` (`0x411d0`) en `LinuxLoader.efi` calcula la capacidad del buffer de salida **sin margen adicional**:
     $$\text{out\_fdt\_size} = \text{fdt\_totalsize}(\text{main\_dtb}) + \sum_i \text{fdt\_totalsize}(\text{overlay}_i)$$
   - Para **E3-F**: `516,516 + 364 = 516,880` bytes.
   - Sin embargo, la versión antigua de `libufdt` compilada en `LinuxLoader.efi` (coincidente con AOSP commit `780c3b0fba4bb4dbd39091ebbd1ddc3eacb2deb9`) **reconstruye la tabla de strings (`dt_strings`) propiedad por propiedad mediante `_fdt_add_string()`**, deduplicando únicamente nombres de propiedad con coincidencia **exacta** en `ufdt_node_dict` (sin compartición de sufijos).
   - El DTB base de `boot-control-e3-419.img` (`516,516` B, `slack = 0` B) fue compilado con `dtc`, que aplicó **compartición de sufijos** en **60 nombres de propiedad** (por ejemplo, `'id'` como sufijo de `'qcom,msm-id'`, `'address-cells'` de `'#address-cells'`, `'vdd-io-supply'` de `'qca,bt-vdd-io-supply'`), ahorrando **585 bytes** en `dt_strings`.
   - Además, `fdt_create()` (`0x7aa68`) en `LinuxLoader.efi` establece `off_mem_rsvmap = 48` (`0x30`), lo que sitúa `off_dt_struct = 64` frente a `56` en el DTB de `dtc` (**+8 bytes** adicionales de alineación de cabecera).
   - Por tanto, re-serializar **incluso el DTB base de E3 sin añadir ninguna propiedad del overlay** requiere exactamente:
     $$64 + 464{,}612 + 52{,}433 = \mathbf{517{,}109\text{ bytes}} \quad (+593\text{ bytes sobre } 516{,}516)$$
   - En **E3-F**, el buffer asignado es de `516,880` bytes → **déficit exacto de `229` bytes** (`225` bytes antes del token final `FDT_END`).
3. **Origen exacto de `X22 = 0xFFFFFFFD` y del puntero nulo (`X8 = 0x0`):**
   - Al llegar a la propiedad `/__symbols__/cam_ppi1` (con `size_dt_strings = 52,394`), `_fdt_grab_space()` dentro de `fast_fdt_sw_property()` (inlined en `output_property_to_fdt` `0x46b40`) falla por falta de espacio.
   - En `0x46ca0`–`0x46ca8`, Samsung conserva **exactamente** el bug de AOSP `780c3b0f`:
     - `0x46ca0`: `mov w22, #0xfffffffd` → asigna `err = -3` (`-FDT_ERR_NOSPACE`) en `w22`/`x22`.
     - `0x46ca4`: `str xzr, [x20]` → sobrescribe `prop_node->fdt_tag_ptr = NULL`.
     - `0x46d44`–`0x46d6c`: imprime `ERROR: output_property_to_fdt():Not enough space for the string space: %d\n`.
     - **`0x46d78`**: **sin verificar `err < 0`**, invoca `bl 0x47080` (`ufdt_node_dict_add(props_dict, prop_node)`).
   - `ufdt_node_dict_add` (`0x47080`) conserva `x22 = 0xFFFFFFFD` intacto y llama en `0x470bc` (dejando **`LR = 0x470c0`**) a `_ufdt_node_dict_find_index_in_ht` (`0x47248`).
   - `_ufdt_node_dict_find_index_in_ht` carga `x8 = prop_node->fdt_tag_ptr` (`0x47270: ldr x8, [x2]` → `x8 = 0x0`) para evaluar `tag_of(x)` dentro de `name_of(x)`, y ejecuta **`0x47280: ldr w0, [x8]`** → **Data Abort en `FAR = 0x0`**.
4. **Por qué las pruebas previas con Android 12/15 `libufdt` y `fdtoverlay` pasaron:**
   - En Android 12 (`libufdt-7.14`, commit `65a82e5`) y Android 15 (`dce02c5`), `_ufdt_output_strtab_to_fdt()` copia las tablas `dt_strings` originales **verbatim** con `dto_memcpy()`, preservando la compartición de sufijos de `dtc` (0 bytes de expansión en `dt_strings`).
   - Por ello las pruebas con `libufdt` moderno o `libfdt`/`fdtoverlay` **no reproducen** el fallo de la implementación antigua de Samsung.
5. **Candidato E3-G propuesto (respaldado por evidencia completa):**
   - Compilar exactamente el mismo `e3-f-entry-1.dts` con **`dtc -I dts -O dtb -@ -S 3896`** (añadiendo padding nulo al final del blob FDT de `entry 1`, elevando `fdt_totalsize` de `364` B a `3,896` B) y empaquetarlo en `dtbo-control-e3-g.img` (exactamente `4,096` B = 1 página, `dt_offset[1] = 200`, `dt_size[1] = 3896`, `boot-control-e3-419.img` **sin cambios**).
   - En nuestro harness exacto (`libufdt 780c3b0f` + `libfdt 4.19` + UBSan), **E3-G pasa con `+3,303` bytes de margen** sobre `boot-control-e3-419.img` (`+3,518` B sobre DTB stock, `+3,870` B sobre Linux 6.6) y **0 líneas de diferencia semántica** en DTS en los 4 motores validados.

---

## 2. Auditoría del código upstream de AOSP `libufdt` y contraste con `LinuxLoader.efi`

### 2.1 Referencias primarias auditadas
- `ufdt_node.c` @ [`780c3b0fba4bb4dbd39091ebbd1ddc3eacb2deb9`](https://android.googlesource.com/platform/system/libufdt/+/780c3b0fba4bb4dbd39091ebbd1ddc3eacb2deb9/ufdt_node.c) (copia local: `upstream/ufdt_node_780c3b0f.c`)
- `include/libufdt.h` @ [`3084ce7cbdff84093286459758f99c15082e6556`](https://android.googlesource.com/platform/system/libufdt/+/3084ce7cbdff84093286459758f99c15082e6556/include/libufdt.h) (idéntico byte a byte a `780c3b0f/include/libufdt.h`)
- `ufdt_node_dict.c`, `ufdt_convert.c`, `ufdt_overlay.c`, `fdt_internal.h`, `include/ufdt_types.h`, `ufdt_util.h` @ `780c3b0f`
- Contraste contra árboles locales modernos: `libufdt-7.14` (Android 12, `65a82e5`) y `libufdt-android15-7.14` (Android 15, `dce02c5`).

### 2.2 Secuencia defectuosa en AOSP `780c3b0f`
En `ufdt_node.c:195-224`:
```c
int output_property_to_fdt(struct ufdt_node *prop_node, void *fdtp,
                           struct ufdt_node_dict *props_dict) {
  ...
  err = fast_fdt_sw_property(fdtp, name_of(prop_node), data, len, &nameoff,
                             (struct fdt_property **)&(prop_node->fdt_tag_ptr));

  if (err < 0) {
    dto_error("Not enough space for the string space: %d\n",
              fdt_size_dt_strings(fdtp));
  }
  ufdt_node_dict_add(props_dict, prop_node); // BUG: se ejecuta incluso si err < 0 y prop_node->fdt_tag_ptr == NULL
  return err;
}
```
Dentro de `fdt_internal.h:125-143`:
```c
static int fast_fdt_sw_property(void *fdt, const char *name, const void *val,
                                int len, int *pnameoff,
                                struct fdt_property **prop_ptr) {
  FDT_SW_CHECK_HEADER(fdt);

  if (*pnameoff == 0) {
    *pnameoff = _fdt_add_string(fdt, name);
    if (*pnameoff == 0) return -FDT_ERR_NOSPACE; // -3; NO modifica *prop_ptr
  }

  *prop_ptr = _fdt_grab_space(fdt, sizeof(**prop_ptr) + FDT_TAGALIGN(len));
  if (*prop_ptr == NULL) return -FDT_ERR_NOSPACE; // -3; ESCRIBE NULL en prop_node->fdt_tag_ptr
  ...
}
```
A continuación, `ufdt_node_dict_add(props_dict, prop_node)` (`ufdt_node_dict.c:116`) invoca `_ufdt_node_dict_find_index_in_ht(dict->nodes, dict->mem_size, node)` (`ufdt_node_dict.c:51`), que evalúa la macro `name_of(x)` (`ufdt_types.h:42-45`), la cual llama a `tag_of(node)` (`ufdt_types.h:92-95`):
```c
static uint32_t tag_of(const struct ufdt_node *node) {
  if (!node) return FDT_END;
  return fdt32_to_cpu(*node->fdt_tag_ptr); // NULL DEREFERENCE si fdt_tag_ptr == NULL
}
```

### 2.3 Confirmación de cadenas embebidas en `LinuxLoader.efi`
La tabla de strings en `.text` (`0xd135a`–`0xd1a2f`) de `LinuxLoader.efi` contiene literalmente los identificadores `__func__` y mensajes exactos de AOSP `780c3b0f` (más el wrapper Qualcomm `ufdt_apply_multi_overlay`):

| RVA en `LinuxLoader.efi` | String literal extraído | Correspondencia |
| :--- | :--- | :--- |
| `0xd135a` | `'ERROR: %s():'` | Macro `dto_error` |
| `0xd148d` | `'ufdt_apply_multi_overlay'` | Wrapper Qualcomm multi-overlay (`0x411d0`) |
| `0xd164d` | `'Bad main_symbols in ufdt_overlay_do_fixups\n'` | `ufdt_overlay_do_fixups` |
| `0xd1679` | `'Bad overlay_fixups in ufdt_overlay_do_fixups\n'` | Causa del rechazo limpio en E3 |
| `0xd190f` | `'output_property_to_fdt'` | Función `0x46b40` |
| `0xd1926` | `'Not enough space for the string space: %d\n'` | Log en `0x46d44`–`0x46d6c` |
| `0xd197a` | `'ufdt_node_dict_add'` | Función `0x47080` |
| `0xd198d` | `'failed to find new index in ufdt_node_dict add for entry :%s:\n'` | `0x47164`–`0x471c0` |
| `0xd19d7` | `'ufdt_node_dict_resize'` | Inlined en `0x470f8`–`0x4723c` |

---

## 3. Correlación binaria en `LinuxLoader.efi`

### 3.1 Mapa de funciones identificadas (RVA en `LinuxLoader.efi`, base runtime `0x13E36F000`)

| RVA | Runtime (`+0x13E36F000`) | Símbolo reconstruido | Evidencia |
| :--- | :--- | :--- | :--- |
| `0x05e98` | `0x13E374E98` | `fdt32_to_cpu` / `cpu_to_fdt32` (`bswap32`) | Invocado sobre todos los campos big-endian FDT |
| `0x15d78`–`0x15eac` | `0x13E384D78` | `ApplyOverlay` (llamador ABL) | Llama a `ufdt_install_blob` (`0x40858`) y `ufdt_apply_multi_overlay` (`0x411d0`) en `0x15dc4` |
| `0x40858` | `0x13E3AF858` | `ufdt_install_blob` | Referencia string `0xd1367`; llama a `fdt_check_header` (`0x7b098`) |
| `0x411d0` | `0x13E3B01D0` | `ufdt_apply_multi_overlay` | Referencia `0xd148d`; suma `main_fdt_size + sum(overlay_size)` y llama `ufdt_to_fdt` en `0x4130c` |
| `0x45228` / `0x452d8` | `0x13E3B4228` | Pre-buffer pool (`5 MiB = 0x500000`) / `dto_malloc` | `mov w0, #0x500000` (5,242,880 B bump allocator) |
| `0x45e50` | `0x13E3B4E50` | `fdt_to_ufdt` | Construye árbol UFDT y tabla de phandles |
| `0x46050` | `0x13E3B5050` | `ufdt_to_fdt` | Llama `fdt_create` (`0x7aa68`), `fdt_finish_reservemap` (`0x7ac18`), `ufdt_node_dict_construct` (`0x46fd0`), `output_ufdt_node_to_fdt` (`0x46e28`), `fdt_finish` (`0x7ae78`), `fdt_open_into` (`0x7a520`) |
| `0x46b40` | `0x13E3B5B40` | **`output_property_to_fdt`** | **Contiene `0x46ca0`, `0x46ca4` y el llamador `0x46d78`** |
| `0x46e28` | `0x13E3B5E28` | `output_ufdt_node_to_fdt` | Tail-call `b 0x46b40` si `tag == FDT_PROP (3)` |
| `0x47080` | `0x13E3B6080` | **`ufdt_node_dict_add`** | **Llama `bl 0x47248` en `0x470bc` → `LR = 0x470c0`** |
| `0x47248` | `0x13E3B6248` | **`_ufdt_node_dict_find_index_in_ht`** | **Contiene `0x47280: ldr w0, [x8]` (Faulting PC `0x13E3B6280`)** |
| `0x47380` | `0x13E3B6380` | `ufdt_node_dict_find_node` | Hash `HASH_BASE = 13131` (`0x334b`) en `0x473e4` |
| `0x7aa68` | `0x13E3E9A68` | `fdt_create` | Establece `off_mem_rsvmap = 0x30` (48) en `0x7aad8`–`0x7aae0` |
| `0x7b098` | `0x13E3EA098` | `fdt_check_header` | Valida `off_struct + size_struct <= totalsize` y `off_strings + size_strings <= totalsize` |

### 3.2 Flujo de control reconstruido del llamador `0x46d78` (`output_property_to_fdt`, `0x46b40`–`0x46e24`)

Parámetros de entrada: `x0 = prop_node` (guardado en `x20`), `x1 = fdtp` (guardado en `x21`), `x2 = props_dict` (guardado en `x19`).

1. **`0x46b74`–`0x46bb4` (inlined `ufdt_node_get_fdt_prop_data`):**
   - Si `tag_of(prop_node) == FDT_PROP (3)`: carga `x22 = prop->data` (`[x20] + 0xc`) y `w23 = fdt32_to_cpu(prop->len)`.
2. **`0x46bb8`–`0x46c00` (búsqueda en `props_dict`):**
   - Calcula `x1 = name_of(prop_node)` y llama `bl 0x47380` (`ufdt_node_dict_find_node(props_dict, name)`).
   - Si encuentra `same_name_prop != NULL`, carga `w24 = fdt32_to_cpu(same_name_prop->fdt_tag_ptr->nameoff)`; si no, `w24 = 0`.
3. **`0x46c00`–`0x46c3c` (inicio de `fast_fdt_sw_property` inlined):**
   - Calcula `x25 = name_of(prop_node)`.
   - Comprueba `fdt_magic(fdtp) == FDT_SW_MAGIC` (`0x2ff20112 = ~0xd00dfeed`). Si no coincide, salta a `0x46cac`: `mov w22, #-9` (`-FDT_ERR_BADMAGIC`), `b 0x46d44`.
   - `0x46c3c`: `cbz w24, 0x46cb4` → si `nameoff == 0`, salta al bloque `_fdt_add_string()`.
4. **`0x46cb4`–`0x46d40` (inlined `_fdt_add_string(fdtp, name)`):**
   - Calcula `offset = -(strlen(name) + 1) - size_dt_strings` (`w24`) y `struct_top = off_dt_struct + size_dt_struct` (`w29`).
   - `0x46d0c`–`0x46d14`: compara `(uint64_t)(uint32_t)(totalsize + offset)` contra `(int64_t)struct_top`. Si `totalsize + offset < struct_top`, salta a **`0x46d40`: `mov w22, #0xfffffffd` (`-3`)** y cae a `0x46d44` **sin modificar `[x20]` (`prop_node->fdt_tag_ptr`)**.
   - Si cabe, copia la cadena al final del buffer, actualiza `fdtp->size_dt_strings` y vuelve a `0x46c40` (`cbnz w24, 0x46c40`).
5. **`0x46c40`–`0x46ca8` (inlined `_fdt_grab_space(fdtp, sizeof(struct fdt_property) + FDT_TAGALIGN(len))`):**
   - `w25 = fdt_size_dt_struct(fdtp)` (`offset`).
   - `w9 = (w23 + 15) & ~3` (`12 + FDT_TAGALIGN(len)`).
   - `w8 = fdt_totalsize(fdtp) - fdt_off_dt_struct(fdtp) - fdt_size_dt_strings(fdtp)` (`spaceleft`).
   - `w0 = w25 + w9` (`offset + aligned_len`).
   - `0x46c98`: `cmp w0, w8`; `0x46c9c: b.le 0x46db4` (camino de éxito: escribe la propiedad en `0x46db4`–`0x46e1c`, pone `w22 = 0` y salta a `0x46d70`).
   - **Camino de agotamiento de espacio (`offset + aligned_len > spaceleft`):**
     ```asm
     46ca0: 12800056   mov w22, #0xfffffffd    // err = -3 (-FDT_ERR_NOSPACE)
     46ca4: f900029f   str xzr, [x20]          // prop_node->fdt_tag_ptr = NULL
     46ca8: 14000027   b   0x46d44             // continúa hacia log y ufdt_node_dict_add
     ```
6. **`0x46d44`–`0x46d78` (error logging y llamada incondicional a `ufdt_node_dict_add`):**
   ```asm
   46d44..46d54: bl 0x41698   // "ERROR: %s():", "output_property_to_fdt"
   46d58..46d6c: bl 0x41698   // "Not enough space for the string space: %d\n", fdt_size_dt_strings(fdtp)
   46d70: aa1303e0  mov x0, x19   // props_dict
   46d74: aa1403e1  mov x1, x20   // prop_node (con prop_node->fdt_tag_ptr == NULL!)
   46d78: 940000c2  bl  0x47080   // ufdt_node_dict_add(props_dict, prop_node)
   46d90: 2a1603e0  mov w0, w22   // (nunca alcanzado: retornaría -3)
   ```
7. **`0x47080`–`0x470c0` (`ufdt_node_dict_add`) → `0x47248`–`0x47280` (`_ufdt_node_dict_find_index_in_ht`):**
   ```asm
   47088: a90257f6  stp x22, x21, [sp, #32]  // preserva x22 = 0xFFFFFFFD sin alterarlo
   470b0: f9400660  ldr x0, [x19, #8]        // dict->nodes
   470b4: aa1403e2  mov x2, x20              // prop_node
   470b8: b9400261  ldr w1, [x19]            // dict->mem_size
   470bc: 94000063  bl  0x47248              // LR = 0x470c0
   ...
   47258: a90457f6  stp x22, x21, [sp, #64]  // x22 SIGUE siendo 0xFFFFFFFD
   4726c: b40006a2  cbz x2, 0x47340
   47270: f9400048  ldr x8, [x2]             // x8 = prop_node->fdt_tag_ptr == 0x0!
   47280: b9400100  ldr w0, [x8]             // DATA ABORT: PC RVA=0x47280, X8=0x0, FAR=0x0!
   ```

### 3.3 Demostración rigurosa de la procedencia de `X22 = 0xFFFFFFFD`

Existen exactamente **cuatro** escrituras a `w22` en `output_property_to_fdt` (`0x46b40`) antes de `0x46d78`, y **ninguna** escritura a `w22`/`x22` entre `0x46d78` y `0x47280`:

| Dirección | Instrucción | Condición | Valor de `[x20]` (`fdt_tag_ptr`) | ¿Compatible con el crash (`X22=0xFFFFFFFD`, `X8=0x0`)? |
| :--- | :--- | :--- | :--- | :--- |
| `0x46ca0` | `mov w22, #0xfffffffd` (`-3`) | `_fdt_grab_space()` devuelve `NULL` (`-FDT_ERR_NOSPACE`) | **`0x46ca4: str xzr, [x20]` → `0x0`** | **SÍ (ÚNICA RUTA POSIBLE)** |
| `0x46cac` | `mov w22, #0xfffffff7` (`-9`) | `magic != FDT_SW_MAGIC` (`-FDT_ERR_BADMAGIC`) | Intacto (no nulo) | NO (`w22 = -9`, `x8 != 0`) |
| `0x46d40` | `mov w22, #0xfffffffd` (`-3`) | `_fdt_add_string()` devuelve `0` (`-FDT_ERR_NOSPACE`) | Intacto (apunta al DTB de origen, no nulo) | NO (`x8 != 0`, no causaría Data Abort en `0x47280`) |
| `0x46e1c` | `mov w22, wzr` (`0`) | Éxito de `fast_fdt_sw_property()` | Apunta al nuevo `fdt_property` (no nulo) | NO (`w22 = 0`, `x8 != 0`) |

Conclusión demostrada: **`X22 = 0xFFFFFFFD` proviene de `0x46ca0` (`-FDT_ERR_NOSPACE = -3`) en la rama de fallo de `_fdt_grab_space()`, que es además la única instrucción de toda la función que pone a cero `prop_node->fdt_tag_ptr` (`0x46ca4`)**.

### 3.4 Reconstrucción exacta del cálculo de capacidad del buffer de salida en ABL

En `ufdt_apply_multi_overlay` (`0x411d0`–`0x4130c`), invocado desde `ApplyOverlay` (`0x15dc4`):
- `0x15db0`–`0x15dc0`: `main_fdt_size = fdt_totalsize(main_fdt_header)`.
- `0x41228`: `x20 = main_fdt_size`.
- `0x4122c`–`0x4125c`: para cada entrada en la lista enlazada de overlays:
  - Verifica `overlay_size >= 8` y `overlay_size == fdt_totalsize(overlay_fdtp)` (`0x41248`).
  - `0x41258: add x20, x8, x20` → `out_fdt_size += overlay_size`.
- `0x41260`–`0x41264`: `out_fdt_header = dto_malloc(out_fdt_size)` (desde el pre-buffer de `5 MiB` en `0x45228`).
- `0x41300`–`0x4130c`: `ufdt_to_fdt(main_tree, out_fdt_header, out_fdt_size)`.
- Tras el retorno (`0x15e38`–`0x15ea8`): verifica `fdt_totalsize(out_fdt_header) <= TagsBufSize` y copia el FDT fusionado a `TagsAddr`.

---

## 4. Validación offline y comparación cuantitativa (Stock vs E3 vs E3-F vs E4 vs E3-G)

### 4.1 Tabla comparativa de blobs DTB y DTBO (extraído mediante `analyze_fdt.py`)

| Artefacto | Tamaño archivo (B) | `fdt_totalsize` (B) | `off_struct` | `size_struct` (B) | `off_strings` | `size_strings` (B) | Slack (B) | Nodos | Props | Phandles (max) | `__symbols__` / `__fixups__` / `__local_fixups__` | Nombres únicos / Strings NUL | Sufijos compartidos (`dtc`) | Expansión `dt_strings` en `libufdt 780c3b0f` |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: | :---: | ---: | ---: |
| **Stock base DTB** (`unpacked-boot/dtb`) | 332,550 | 332,377 | 56 | 301,652 | 301,708 | 30,669 | 0 | 2,140 | 9,483 | 988 (988) | 1031 / 0 / 0 | 1860 / 1818 | 42 | **+370 B** (`31,039` B) |
| **Stock DTBO entry 1** (`dtbo-entry-1.dtbo`) | 242,198 | 242,198 | 56 | 217,748 | 217,804 | 24,394 | 0 | 1,058 | 4,386 | 198 (198) | 198 / 125 / 140 | 1241 / 1217 | 24 | +255 B |
| **Stock `running.fdt`** (post-ABL real) | 507,721 | 507,721 | 56 | 458,340 | 458,396 | 49,325 | 0 | 2,711 | 13,143 | 1180 (1186) | 1031 / 0 / 0 | 2675 / 2676 | 0 | -9 B |
| **E3 base DTB** (`boot-control-e3-419`) | 516,516 | 516,516 | 56 | 464,612 | 464,668 | 51,848 | 0 | 2,710 | 13,321 | 1180 (1186) | 1217 / 0 / 0 | 2854 / 2794 | **60** | **+585 B** (`52,433` B) |
| **E3 DTBO entry 1** (`v2-entry-1.dtbo`) | 344 | 344 | 56 | 220 | 276 | 68 | 0 | 3 | 6 | 0 (0) | 0 / **0 (sin nodo)** / 0 | 6 / 6 | 0 | 0 B |
| **E3-F DTBO entry 1** (`e3-f-entry-1.dtbo`) | 364 | 364 | 56 | 240 | 296 | 68 | 0 | 4 | 6 | 0 (0) | 0 / **0 (nodo vacío)** / 0 | 6 / 6 | 0 | 0 B |
| **E4 base DTB** (Linux 6.6 baseline) | 72,974 | 72,974 | 56 | 67,384 | 67,440 | 5,534 | 0 | 518 | 2,222 | 265 (265) | 265 / 0 / 0 | 446 / 443 | 3 | **+18 B** (`5,552` B) |
| **E3-G DTBO entry 1** (`e3-g-entry-1.dtbo`) | **3,896** | **3,896** | 56 | 240 | 296 | 68 | **3,532** | 4 | 6 | 0 (0) | 0 / 0 (nodo vacío) / 0 | 6 / 6 | 0 | 0 B |

### 4.2 Balance exacto de capacidad en el buffer de ABL (`off_dt_struct = 64` por `fdt_create` en `0x7aa68`)

| Escenario | `main_fdt_size` (B) | `overlay_size` (B) | Capacidad ABL `out_fdt_size` (B) | Espacio requerido por `ufdt_to_fdt` (B) | Margen / Déficit (B) | Resultado en ABL (`libufdt 780c3b0f`) |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| **Stock** (boot + dtbo entry 1) | 332,377 | 242,198 | **574,575** | 503,919 | **+70,656** | **ÉXITO** (los nodos de control del overlay no se serializan al FDT final) |
| **E3** (E3 boot + `v2-entry-1.dtbo`) | 516,516 | 344 | 516,860 | 517,109 | -249 | **Fallo limpio previo** en `ufdt_overlay_do_fixups` (sin `/__fixups__`) |
| **E3-F** (E3 boot + `e3-f-entry-1.dtbo`) | 516,516 | 364 | **516,880** | **517,109** | **-229** | **DATA ABORT NULL PTR** en `/__symbols__/cam_ppi1` (`size_dt_strings = 52394`) |
| **Control frontera 592 B** (E3 boot + `test-592.dtbo`) | 516,516 | 592 | 517,108 | 517,109 | **-1** | Fallo limpio en `fdt_finish()` (falta 1 B para `FDT_END`) |
| **Control frontera 596 B** (E3 boot + `test-596.dtbo`) | 516,516 | 596 | 517,112 | 517,109 | **+3** | **ÉXITO** (`used = 517,109`, `slack = 3`) |
| **Stock base + E3-F** (`unpacked-boot/dtb` + `e3-f`) | 332,377 | 364 | 332,741 | 332,755 | **-14** | **DATA ABORT NULL PTR** (mismo bug, déficit de 14 B) |
| **E4 (Linux 6.6) + E3-F** | 72,974 | 364 | 73,338 | 73,000 | **+338** | **ÉXITO** (`used = 73,000`, `slack = 338`) |
| **E3-G (propuesto)** (E3 boot + `e3-g-entry-1.dtbo`) | 516,516 | **3,896** | **520,412** | **517,109** | **+3,303** | **ÉXITO** (`used = 517,109`, `slack = 3,303`) |
| **E3-G + Stock base** | 332,377 | **3,896** | **336,273** | **332,755** | **+3,518** | **ÉXITO** (`used = 332,755`, `slack = 3,518`) |
| **E3-G + Linux 6.6 (E4)** | 72,974 | **3,896** | **76,870** | **73,000** | **+3,870** | **ÉXITO** (`used = 73,000`, `slack = 3,870`) |

Ejemplos verificados de los **60 nombres de propiedad con compartición de sufijos** en el DTB base de `boot-control-e3-419.img`:
- `'id'` ← sufijo de `'qcom,msm-id'` (+3 B en `libufdt 780c3b0f`)
- `'address-cells'` ← sufijo de `'#address-cells'` (+14 B)
- `'size-cells'` ← sufijo de `'#size-cells'` (+11 B)
- `'type'` ← sufijo de `'device_type'` (+5 B)
- `'method'` ← sufijo de `'enable-method'` (+7 B)
- `'vdd-io-supply'` ← sufijo de `'qca,bt-vdd-io-supply'` (+14 B)
- `'core-supply'` ← sufijo de `'qca,bt-vdd-core-supply'` (+12 B)
- `'governor'` ← sufijo de `'thermal-governor'` (+9 B)

---

## 5. Resultados reproducibles del harness offline (GDB + UBSan)

Se compiló un harness local (`harness/repro_harness.c`) enlazando **exactamente** las fuentes upstream de AOSP `libufdt` commit `780c3b0fba4bb4dbd39091ebbd1ddc3eacb2deb9` junto con `libfdt` de `~/kernel-4.19.157/scripts/dtc/libfdt/` (solo lectura, que coincide con `fdt_create` `off_mem_rsvmap = 48` de `LinuxLoader.efi`).

> **Nota de entorno sobre ASan/UBSan:** En el host Fedora no están instalados los paquetes compartidos `/usr/lib64/libasan.so.8.0.0` ni `/usr/lib64/libubsan.so.1.0.0`. Se utilizó **UBSan en modo trap sin librería runtime** (`-fsanitize=undefined -fsanitize-undefined-trap-on-error` y `-fsanitize=null,bounds,object-size,vla-bound,shift -fsanitize-undefined-trap-on-error`) junto con compilación `-O0`/`-O1 -g` inspeccionada en **GDB**.

### 5.1 Reproducción exacta del fallo de E3-F en GDB (`repro_harness_o0`)
```text
[harness] main=.../candidate-unpacked/dtb file=516516 fdt_totalsize=516516 (struct=464612 strings=51848)
[harness] overlay=.../e3-f-entry-1.dtbo file=364 fdt_totalsize=364 (struct=240 strings=68)
[harness] ABL out_fdt_size = 516516 + 364 = 516880
ERROR: output_property_to_fdt():Not enough space for the string space: 52394

Program received signal SIGSEGV, Segmentation fault.
tag_of (node=0x499760) at .../ufdt_types.h:94
94    return fdt32_to_cpu(*node->fdt_tag_ptr);
#0  tag_of (node=0x499760) at ufdt_types.h:94
#1  _ufdt_node_dict_find_index_in_ht (hash_table=0x4ae430, size=8192, x=0x499760) at ufdt_node_dict.c:51
#2  ufdt_node_dict_add (dict=0x7fffffffc0c0, node=0x499760) at ufdt_node_dict.c:116
#3  output_property_to_fdt (prop_node=0x499760, fdtp=0x7ffff7ca5010, props_dict=0x7fffffffc0c0) at ufdt_node.c:222
#4  output_ufdt_node_to_fdt (node=0x499760, ...) at ufdt_node.c:231
#5  output_ufdt_node_to_fdt (node=0x48ffb0, ...) at ufdt_node.c:240
#6  output_ufdt_node_to_fdt (node=0x411930, ...) at ufdt_node.c:245
#7  ufdt_to_fdt (tree=0x411900, buf=0x7ffff7ca5010, buf_size=516880) at ufdt_convert.c:281
#8  ufdt_apply_overlay (..., main_fdt_size=516516, ..., overlay_size=364) at ufdt_overlay.c:633
```
Variables locales inspeccionadas en el frame #3 (`output_property_to_fdt`) y frame #5 (`output_ufdt_node_to_fdt`):
- `err = -3` (`-FDT_ERR_NOSPACE` = `0xFFFFFFFD`)
- `prop_node->fdt_tag_ptr = (fdt32_t *) 0x0`
- `((struct fdt_prop_ufdt_node *)prop_node)->name = "cam_ppi1"` (`len = 23`, `nameoff = -52394`)
- Nodo padre (frame #5): `"__symbols__"`

### 5.2 Resultados con UBSan (`-fsanitize=... -fsanitize-undefined-trap-on-error`)
1. Con `-fsanitize=undefined` completo: detectó además un hallazgo secundario en `get_hash_len()` (`ufdt_util.h:53`, `res = res * HASH_BASE` sobre `int` con signo — desbordamiento de entero con signo UB en C, inocuo en ARM64 `madd` con complemento a dos).
2. Con `-fsanitize=null,bounds,object-size,vla-bound,shift -fsanitize-undefined-trap-on-error` (`repro_harness_ubsan_mem`):
   - **E3-F:** atrapa `SIGILL` (UBSan null-dereference trap) exactamente en `tag_of()` (`ufdt_types.h:94`).
   - **Frontera 592 B (`test-592.dtbo`):** fallo limpio (`EXIT=1`) en `fdt_finish()`.
   - **Frontera 596 B (`test-596.dtbo`):** `EXIT=0`, `used = 517,109`, `slack = 3`.
   - **Stock:** `EXIT=0`, `used = 503,919`, `slack = 70,656`.
   - **E3-G (`3,896` B):** `EXIT=0` sobre E3 (`slack = 3,303`), sobre Stock (`slack = 3,518`) y sobre Linux 6.6 (`slack = 3,870`).

### 5.3 Validación cruzada de E3-G en los 4 motores
| Motor | Entrada | Resultado | Diff semántico DTS vs DTB base E3 |
| :--- | :--- | :---: | :---: |
| `libufdt 780c3b0f` + `libfdt 4.19` (UBSan, modelo exacto ABL) | E3 base + `e3-g-entry-1.dtbo` | **PASS (`EXIT=0`, slack 3,303 B)** | **0 líneas** |
| Android 12 `libufdt` (`ufdt_overlay_test_app`) | E3 base + `e3-g-entry-1.dtbo` | **PASS (`EXIT=0`)** | **0 líneas** |
| Android 15 `libufdt` (`ufdt_overlay_test_app_15`) | E3 base + `e3-g-entry-1.dtbo` | **PASS (`EXIT=0`)** | **0 líneas** |
| `fdtoverlay` (`libfdt` moderno 1.8.1) | E3 base + `e3-g-entry-1.dtbo` | **PASS (`EXIT=0`)** | **0 líneas** |
| Diff DTS entre `e3-f-entry-1.dtbo` y `e3-g-entry-1.dtbo` | Decompilación `dtc -I dtb -O dts` | Idénticos | **0 líneas** |

---

## 6. Propuesta de candidato E3-G (evidencia suficiente verificada)

### 6.1 Principio de intervención mínima (una sola variable controlada)
- **Imagen `boot`:** **SIN CAMBIOS** (`boot-control-e3-419.img`, SHA256 `f5e6cfef2cbfe575590adf9733cdb2fc4c881b6e9f266e4c46163209af857269`).
- **Fuente DTS de `entry 1`:** **SIN CAMBIOS** (`e3-f-entry-1.dts`, SHA256 `982bf754a5b7f2d2e4d5e3a516b09acc8b23545b1769f1fc80c82ee6e4647db7`).
- **Único cambio respecto a E3-F:** compilar `entry 1` con `-S 3896`:
  ```bash
  dtc -I dts -O dtb -@ -S 3896 -o e3-g-entry-1.dtbo e3-f-entry-1.dts
  ```
- **Empaquetado `dtbo-control-e3-g.img`:**
  - Tamaño total exacto: **`4,096` bytes** (1 página de 4 KiB, idéntico tamaño de imagen que E3 y E3-F).
  - `dt_table_header`: `magic = 0xd7b7ab1e`, `total_size = 4096` (validado en `LinuxLoader.efi` `0x3e45c`–`0x3e464`, rango `[1, 0x100000]`), `header_size = 32`, `dt_entry_size = 32`, `dt_entry_count = 2`, `dt_entries_offset = 32`, `page_size = 4096`, `version = 0`.
  - `dt_table_entry[0]`: `dt_offset = 96`, `dt_size = 101` (byte a byte igual a E3-F).
  - `dt_table_entry[1]`: `dt_offset = 200` (alineación a 4/8 bytes igual a E3-F), `dt_size = 3896 == fdt_totalsize(e3-g-entry-1.dtbo)`.
- **Validaciones en `LinuxLoader.efi` verificadas en desensamblado:**
  - `fdt_check_header` (`0x7b098`–`0x7b1d8`): solo exige `off_struct + size_struct <= totalsize` y `off_strings + size_strings <= totalsize` → **acepta trailing zero padding (`totalsize = 3896 > 364`)**.
  - `ufdt_apply_multi_overlay` (`0x41238`–`0x4124c`): exige `dt_size == fdt_totalsize(overlay)` → **`3896 == 3896`**.
  - Post-overlay size check (`0x15e38`–`0x15e4c`): `520,412` B es **`54,163` B menor** que el `out_fdt_size` de Stock (`574,575` B).

### 6.2 Implicación arquitectónica permanente para Linux 6.6 (E4 y futuros DTBO nativos)
Todo DTBO mínimo destinado a arrancar bajo el ABL propietario de Samsung (`LinuxLoader.efi`) debe cumplir:
1. Incluir `/__fixups__ { };` (requisito de `ufdt_overlay_do_fixups` en `0xd1679`), con `/__symbols__` presente en el DTB base (`0xd164d`).
2. Garantizar que $\text{fdt\_totalsize}(\text{overlay}) \ge \Delta_{\text{suffix\_strings}}(\text{main\_dtb}) + 8 + \Delta_{\text{overlay\_merged}}$.  
   Usar **`dtc -@ -S 3896`** (o `-p 4096`) en cualquier DTBO mínimo/vacío proporciona >3 KiB de holgura segura tanto para el DTB 4.19 como para cualquier evolución futura del DTB de Linux 6.6, **sin modificar el bootloader ni el kernel**.

### 6.3 Estado antes de cualquier prueba física
- **No se ha flasheado nada.**
- **No se ha modificado ABL, XBL, TZ, firmware propietario, kernel 6.6 ni respaldos 4.19.157.**
- Si el usuario revisa este informe y autoriza una prueba controlada de **BOOT E3 + DTBO E3-G**, el resultado esperado es que ABL complete `ufdt_apply_multi_overlay()` sin Data Abort, ejecute `UpdateDeviceTree` y alcance `ExitBootServices` transfiriendo el control al kernel 4.19.157 de control.

---

## 7. SHA256 de los nuevos artefactos (Misión 7.23)

Directorio de trabajo: `/home/denissierra/KhajeCore-A23/first-boot/mission-7.23/`

```text
d6b25c6fac4b66c6baa2b663b2859c86cdc76f7dc468c0d640f1bc6592daeb3e  analyze_fdt.py
82ca958001f41e25db0ac93cb09f6e78d09cc728a74f990722126df24c1b48d2  disasm_46b00_47400.txt
59c073f657a6b6306e8c40b58554c37dcda3426bf226e7d1e56161b75e947a8d  disasm_ufdt_to_fdt.txt
91c2e5e14db1cc5db96fdfedb84f12408f38397221a65ec5853650f8cf2bce35  disasm_ufdt_apply_overlay.txt
0b1af71bcfdd89dd00c7ec46af5cfcfc16cac135f6d70d04a5da5cd62a035dc0  disasm_caller_15dc4.txt
9ea3d83a70d84b8b0c546eea125267c4dfd5c5fa0c2a5225fb95bc149b590537  harness/repro_harness.c
903a6594f9ef9fff58957d8d608f3194fdcfe832bf02d60204884a0bdefcedb6  harness/repro_harness_o0
f918353660e0ebfd73fe234c4dbe9bc140126555191a9770ef909e94667a6858  harness/repro_harness_dbg
f4639d67c345e82c9e0e9ecfc55cf252ccf7299409390ceab30bf2e68ac70cc8  harness/repro_harness_ubsan_mem
fc588c8b2b8f25574ee48266cf18054228108f09b1e135cc5266c0400b36fa56  e3-g-candidate/e3-g-entry-1.dtbo
2758b258a3d342ec730f610f514eec66d94956fc86f2ff8087aa44e9c2b0af6a  e3-g-candidate/dtbo-control-e3-g.img
1f61fe999c7924938ccf4aeca2bb38f006d0ba8c1d304ab341167e4f2a619d4d  e3-g-candidate/mkdtboimg-dump.txt
1e1135f9cd8d19cdc3dacf500d8fb82b47c018dcae8620fa8532ac76e56c644c  e3-g-candidate/package-manifest.json
03929f62eda2e114887d44605fb121844b869a229781eed4c2e3e3d946aafdd5  e3-g-candidate/out-e3g-780c3b0f.dtb
094a1686caa5a3dc98fc26c6001973f446c7534d2fa2f59a205bce59cdc0d9d5  e3-g-candidate/out-e3g-stockbase.dtb
bdfa212024c3d3a8670accd0079f5b8fc4bed0e3752a889f9a3c0ef6800f8be2  e3-g-candidate/out-e3g-linux66.dtb
2afef64c1ad0d15342caa857e00239c47a787059d83df824d0df1f5556950124  e3-g-candidate/merged-ufdt12.dtb
2afef64c1ad0d15342caa857e00239c47a787059d83df824d0df1f5556950124  e3-g-candidate/merged-ufdt15.dtb
ef7ab6c905917e7009496b5484740c1f78f7c891ea64fde14549dc0d56d62f7a  e3-g-candidate/merged-libfdt.dtb
ad52abfbd6d129d2eefb46382fe22af1226c6407e25eada7215d19cbc3745924  e3-g-candidate/test-592.dtbo
12b582895af31ae7e45ce33f496bf42db93f116b693efb0fcc3c49a7df7d2ece  e3-g-candidate/test-596.dtbo
b30d31c1ba75f401b8c0b13a8015eb08fe48eb64b2cbb3b4021cb868505e0cba  upstream/ufdt_node_780c3b0f.c
460f2a12e804858726ffe00ae3ebdd437ff0cc0fe579a8422d82d5094c337ff0  upstream/ufdt_node_dict_780c3b0f.c
eeab432dd0134e687a0bc364430ea52ef45b47ff159fa92737f26e0c49b78973  upstream/ufdt_convert_780c3b0f.c
fb61c33b8d51973857c8d9b48a9c555c617a6d8cfaf0595e74fdcbfd9a91ef70  upstream/ufdt_overlay_780c3b0f.c
91b1c61ff9979221c1d9d029d2eedefffbbafeae6168c59c445ff8b2a85bf56b  upstream/fdt_internal_780c3b0f.h
97d76ac29ec9bb3a280e6f7b6330b494ab4e21ab3957f0b67718dc2b78ade909  upstream/ufdt_types_780c3b0f.h
3b7491254cd6f22d612ccead90f67c9dc7accf1b7686e56ab58a368d05419e79  upstream/libufdt_3084ce7c.h
3b7491254cd6f22d612ccead90f67c9dc7accf1b7686e56ab58a368d05419e79  upstream/libufdt_780c3b0f.h
```
(El hash del propio `MISSION_7_23_REPORT.md` se registra en `MISSION_7_23_SHA256SUMS.txt` tras su escritura final.)
