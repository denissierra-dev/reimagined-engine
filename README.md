# Proyecto Khaje Core — Soporte nativo SM6225 (Snapdragon 680) para Linux 6.6

Soporte base experimental del SoC Qualcomm Snapdragon 680 (**SM6225 / Khaje**) sobre **Linux 6.6.163** orientado al **Samsung Galaxy A23 4G (SM-A235M, revisión 09)**.

## Contenido del repositorio

- `patches/`: serie reproducible de 11 parches atómicos generados sobre `v6.6.163` (`e2bb30811e063ce0db964484357973b855b06572`, rama local `khaje-core/sm6225-6.6`).
- `docs/`: documentación técnica completa (investigación, arquitectura, mapa de hardware SM6225, comparativa SM6115 vs SM6225, matriz de drivers abiertos, mapas de relojes/memoria/energía/interrupciones, reportes de compilación, pendientes y referencias fijadas).
- `.github/workflows/khaje-core-6.6-build.yml`: flujo de compilación remota ARM64 en GitHub Actions que clona `v6.6.163`, aplica los parches, compila `Image`, `qcom/sm6225-samsung-a235m.dtb`, los módulos de Khaje Core y ejecuta auditoría DTB + `dtbs_check`.

## Estado
**Experimental (validación offline únicamente).** No se ha realizado flasheo ni arranque físico sobre el teléfono.
