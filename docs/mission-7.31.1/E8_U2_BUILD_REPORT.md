# Informe de Compilación `E8-U2` / `E8-BASE2` — Misión 7.31.1 (GitHub Actions `47703172899`)

**Rama CI:** `ci/a235m-e8-mission-7.29` (commit `066787427106d8283ebfa44a5b6394a24a9fb4b8`)  
**Run GitHub Actions:** [`47703172899`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47703172899)  
**Kernel release:** `6.6.163-00038-ga3d3f55a2373`  
**Kernel tree SHA:** `cb7268c3b8621a18b1aabfc5754fb4c62b2a4b95` (verificado bit-a-bit)

---

## 1. Rendimiento con `ccache` activo y validación de build

- **Duración `build`:** **`6m28s`** (vs `38m46s` en Misión 7.29 — aceleración `6×`).
- **Duración `devicetree`:** **`3m34s`** (job `146253821294`, PASS).
- **Estadísticas `ccache`:** **`Hits: 7 814 / 8 968 (87.13 %)`**, `Misses: 1 154 / 8 968 (12.87 %)` (recompilación de `sm6225.c`, `ufs-qcom.c` y módulos dependientes del nuevo `vermagic`/`utsrelease`), tamaño cache `0.9 GB / 4.0 GB (23.39 %)`.
- **Productos verificados (`W=1`, GCC `13.3.0`, Binutils `2.42`, DTC `1.7.0`):**
  - `Image`: `0cc5a5bb86c11632d0c4379b5a9df8ad7d97c0888a3f60164f737bfcb8443ad2`
  - `Image.gz`: `fecc303556ff13fd2bf0a3575bb18686fa8d63c1bff3d43bf3d3096347357359`
  - `vmlinux`: `b070e3af164674b498f4dda647d30eca116f229164faa7a86ae1db9ec57db214`
  - `System.map`: `5fea0d5e611bf144b079b454a45f38920de103a43d0164b1900f262e88a15fba`
  - `.config`: `545e9c9d9a97c61f671f7af81cf42fe70c7bdd4311aaffa2f01f30fc884fc007` (**idéntica a E8**)
  - `Module.symvers`: `69a87c071ab5b5a61ba11399c9363d1671edc1276f5355d339e744dd5c410375` (`19 398` símbolos, **idéntico a E8**)
  - `modules_count`: `1 141` `.ko` AArch64 con `vermagic` exacto `6.6.163-00038-ga3d3f55a2373` (`0` errores/warnings MODPOST en drivers propios).
  - `5/5` DTBs (`a235m`, `e7ti`, `e8-base`, `e8-u`, `openufs-a23-experimental`): **idénticos byte-a-byte** a run `47694863284`.
  - `dt_binding_check`: `8/8` PASS (`rc=0`); `dtbs_check`: `4/4` PASS (`rc=0`: `a235m=diag:3`, `e8-base=diag:2`, `e8-u=diag:2`, `openufs-a23-experimental=diag:2`, `0` diagnósticos nuevos).
