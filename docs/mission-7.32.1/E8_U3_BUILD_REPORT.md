# Informe de Compilación `E8-BASE3` / `E8-U3` — Misión 7.32.1 (GitHub Actions `47707565329`)

**Rama CI:** `ci/a235m-e8-mission-7.29` (commit `fccc4b48aa4eda3bc60cf52cf6109f869f52a13a`)  
**Run GitHub Actions:** [`47707565329`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/47707565329)  
**Kernel release:** `6.6.163-00039-g64cc3374f0ba`  
**Kernel tree SHA:** `038d44a490bc6530021364fe7c7599b1f82840fa` (`39` parches sobre `v6.6.163`)

---

## 1. Rendimiento con `ccache` activo y validación completa

- **Duración `build`:** **`9m16s`** (job `146265515211`, PASS).
- **Duración `devicetree`:** **`3m32s`** (job `146268665900`, PASS).
- **Estadísticas `ccache`:** **`Hits: 7 815 / 8 968 (87.14 %)`**, `Misses: 1 153 / 8 968 (12.86 %)`.
- **Productos verificados (`W=1`, GCC `13.3.0`, Binutils `2.42`, DTC `1.7.0`):**
  - `Image`: `f5aaef1542759488fe2150fdc9f288b7b013d568ff041d06c4b0347c46ab3802`
  - `Image.gz`: `1527a193953fc067933cda10a89513d7805d8a53e88021656fa0e3d949aa5e33`
  - `vmlinux`: `7d2668cda93d60475530b6964c055cf50a7a332ee02420ff249892aac9a815be`
  - `System.map`: `5e0dc447e108542fcaf19c29c51dbc4b10dc6fb270c14c761030cc0b3c366e4b`
  - `.config`: `545e9c9d9a97c61f671f7af81cf42fe70c7bdd4311aaffa2f01f30fc884fc007` (**idéntica a E8 / E8-U2**)
  - `Module.symvers`: `69a87c071ab5b5a61ba11399c9363d1671edc1276f5355d339e744dd5c410375` (`19 398` símbolos, **idéntico a E8 / E8-U2**, `0` cambios ABI)
  - `modules_count`: `1 141` `.ko` AArch64 con `vermagic` exacto `6.6.163-00039-g64cc3374f0ba` (`0` regresiones MODPOST).
  - `5/5` DTBs: **idénticos byte-a-byte** a M7.31.1 / M7.29.
  - `dt_binding_check`: **`8/8` PASS (`rc=0`)**; `dtbs_check`: **`4/4` PASS (`rc=0`)** (`a235m=diag:3`, `e8-base=diag:2`, `e8-u=diag:2`, `openufs-a23-experimental=diag:2`, `0` diagnósticos nuevos).
- **Verificación binaria directa en `vmlinux` / `Image`:**
  - `Image`: coexisten `"qnoc-sm6115"` y `"qnoc-sm6225"`.
  - `vmlinux` (`.data`): `qhs_ufs_mem_cfg` (`0xffff800082a4e430`, `+0x40` = `0xffff800082a4e470`) = `ffffffff ffffffff` (`mas_rpm_id=-1`, `slv_rpm_id=-1`); `xm_ufs_mem` (`0xffff800082a4e490`, `+0x40` = `0xffff800082a4e4d0`) = `ffffffff ffffffff` (`mas_rpm_id=-1`, `slv_rpm_id=-1`).
