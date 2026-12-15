# A17-3 — Comparación CI GCC y Clang/LLVM

**Fecha de corte:** 2026-12-15
**Kernel esperado:** `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`, reconstruido desde `e2bb30811e063ce0db964484357973b855b06572` con patches `9201–9213`.
**Rama CI:** `ci/a235m-e8-mission-7.39.18-ft10`; revisión final de workflows `04fd34374454f23c2e4933d05c32d4055e91d5b3`.

## Resultados aceptados

| Toolchain/run | Estado y tiempo | Evidencia comprobada localmente |
|---|---|---|
| GCC [`49467366397`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467366397) | `success`; 19m05s; build y `devicetree` verdes | Artifact del commit `04fd343`; árbol `a0168f…`; `1,268/1,268` SHA256; `CONFIG_FTRACE`, `CONFIG_TRACING`, `CONFIG_TRACE_GPU_MEM`, `CONFIG_CPU_FREQ_TIMES`, `CONFIG_ARM_QCOM_CPUFREQ_HW` habilitados; `SCSI_UFS_CRYPTO` deshabilitado; símbolos A17 presentes; `1,236` módulos ARM64; DTB experimental separado SHA256 `8479877a9fb147d0867e66d6a1ab575c5278c73d0e902f7d995c48444c243f6e`. `dt_binding_check`/`dtbs_check` terminaron `rc=0` para los bindings y DTBs enumerados en `RESULT.txt`. |
| Clang/LLVM [`49467385056`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49467385056) | `success`; 13m14s | Artifact del mismo commit y árbol; `.config` incluido; `1,254/1,254` SHA256; Clang, LLD, LLVM IAS, CFI y SCS habilitados; los cinco símbolos A17/MSM requeridos presentes; `1,236` módulos ARM64; el DTB CPUFreq separado tiene el mismo SHA256 que GCC. |

Los logs y artefactos descargados se conservan bajo `first-boot/mission-a17-3/ci-artifacts/{gcc-49467366397,clang-49467385056}/`. Las verificaciones locales SHA se guardaron en `gcc-49467366397-sha-verify.log` y `clang-49467385056-sha-verify.log`. El manifiesto GCC indica kernel commit replayado `f6b81a358b9823ba884de7b96efdffc79eb46bfd`; Clang indica `1f872a263a2428cf3376eee8214091f6382bdc5a`. Aunque los commits difieren por el replay de parches, ambos manifiestan el mismo árbol esperado.

## Incidencia Clang y corrección

El run [`49460721237`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49460721237) compiló correctamente y su verificación interna previa a la subida pasó, pero al descargarlo faltaba `.config`, que sí figuraba en `SHA256SUMS`. `actions/upload-artifact@v4` omitía archivos ocultos por defecto; por ello ese artifact no se aceptó como íntegramente verificado. Se corrigió el workflow en el commit independiente `04fd343`: `include-hidden-files: true` y `if-no-files-found: error`. El run final `49467385056` incluyó `.config` y pasó todas las comprobaciones locales.

La salida de `llvm-nm` se guarda como `logs/vmlinux.nm`; todos los `grep` se realizan sobre ese archivo, evitando el cierre prematuro de la tubería con `pipefail` observado en [`49420831716`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49420831716) (fallo previo, exit 74). En GCC también se inspecciona el archivo persistido.

## Matriz de configuración y símbolos

Ambas configuraciones incluyen `CONFIG_FTRACE=y`, `CONFIG_TRACING=y`, `CONFIG_TRACE_GPU_MEM=y`, `CONFIG_CPU_FREQ_TIMES=y` y `CONFIG_ARM_QCOM_CPUFREQ_HW=y`. En ambas, `CONFIG_SCSI_UFS_CRYPTO` no está habilitado. Los workflows verifican ausencia de `CONFIG_DRM_VGEM`; el `.config` no define un símbolo `CONFIG_QCOM_ICE` en estos candidatos. Están presentes `msm_gem_open`, `msm_gem_close`, `cpufreq_times_create_policy`, `proc_uid_sys_stats_init` y `default_key_ctr`.

Cada artifact cuenta `1,236` `.ko`, y `modules.order`/`logs/modules.log` contienen `1,236` entradas; los workflows validan ELF AArch64 y vermagic. El DTB CPUFreq se conserva separado del DTB E8 congelado y no agrega OPP ni voltajes. Los candidatos congelados no se modificaron.

## Historial relevante

- Runs `49449617321`/`49449618951` y `49451453964`/`49451459296`: cancelados durante iteraciones de accounting.
- GCC `49452428518`: success en `47m01s` sobre el mismo tree; artifacts precedentes. El run Clang paralelo `49452436299` fue cancelado.
- GCC/DT y Clang finales de arriba son los resultados de referencia para A17-3. Las ejecuciones CI validan compilación, configuración, símbolos y empaquetado; **no sustituyen** la lectura Stock ni las pruebas de runtime en el DUT.

## Límite de aceptación

CI está `PASS` para ambos toolchains y para el job de device tree. Esto no establece equivalencia exacta de LUT CPUFreq con Stock ni valida runtime de GPU accounting. A17-3 DUT permanece `DUT-INCOMPLETE` hasta obtener evidencia física autorizada.

## Candidato CPUFreq diferido como módulo — ejecución autorizada (2026-12-15)

En la rama independiente `ci/a17-3-cpufreq-module-diagnostic`, run [`49586442993`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49586442993) reconstruyó `EXPECTED_TREE=a0168fdea5540240994c7a77ab189ed3b8f03036`, resolvió Kconfig con `CONFIG_ARM_QCOM_CPUFREQ_HW=m` y compiló `Image`, módulos y DTB experimental con GCC. Falló después, en el paso de validar el ABI del módulo y empaquetar; no se publicó artifact. Las comprobaciones exactas de ese paso no quedaron impresas por el workflow inicial.

Se añadió un `ERR trap` que guarda línea y comando fallido dentro del artifact de diagnóstico, y se inició [`49596432700`](https://github.com/denissierra-dev/reimagined-engine/actions/runs/49596432700) sobre el mismo árbol/parches. Al corte de esta actualización la nueva corrida sigue en ejecución. No se cambió el árbol del kernel; los artifacts de las corridas GCC/Clang integradas anteriores se conservan sin cambios. Logs completos de la primera corrida: `worktrees/ci-cpufreq-module-a17-3/logs/run-49586442993.log`.

Después de esos runs solo cambió el initramfs diagnóstico y el empaquetado BOOT privado; no cambió el árbol del kernel ni el `.config`. El initramfs compiló localmente como freestanding ARM64 y pasó los `105` host tests existentes. No se inició una compilación CI nueva; Clang conserva su artifact independiente.

### Cierre FIX1 y variante de probe diferido

La etapa 1 FIX1 y la variante GPU E8 + initramfs A17-3 reutilizan el mismo kernel GCC ya verificado; no justifican un build kernel adicional. La propuesta `CONFIG_ARM_QCOM_CPUFREQ_HW=m` sí cambia `.config`, por lo que necesita workflow/build independiente y `.ko` con `vermagic` correspondiente antes de que exista un BOOT flashable. Se preparó y compiló localmente la copia initramfs con carga manual (`DEFERRED_PROBE.md`), pero no se disparó CI ni se reconstruyó kernel. Los runs GCC/Clang de esta tabla siguen describiendo exclusivamente el candidato anterior con driver integrado `=y`.
