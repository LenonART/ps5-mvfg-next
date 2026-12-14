# Frame Gen NEXT by LenonART · v1.0

Textos listos para publicar. Primero las notas largas (para el Release de GitHub), después un post corto (Discord, X,
Instagram).

---

## Notas del Release (GitHub)

**Frame Gen NEXT** es un fork de [ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg), el proyecto de generación de
cuadros para PS5 y PS5 Pro creado por **Sword (@Swordpdf)** y sus colaboradores. Esta versión parte de su trabajo y
busca una cosa: **la mejor imagen con el menor tiempo de respuesta**.

**Descarga:** `framegen-next-by-LenonART.elf`. Se envía igual que el original: juego cerrado, puerto `9021`, abre el juego
y carga tu partida. Menú: **L1 + R1 + panel táctil**.

### ⚡ Menos latencia
- **Cola de pantalla más corta con todos los generadores.** Antes solo FSR3 limitaba los cuadros en espera a uno;
  ahora también MOTION y LSFG.
- **Reparto uniforme de cuadros apagado por defecto.** En un TV de frecuencia fija solo añadía espera. Si tienes VRR,
  vuelve con `/data/ps5-fg-evenpace`.
- **Anti-Lag más ajustado:** margen base de 3 a 2 ms.
- **Medición de latencia** en el log (`latency:` en `ps5-lsfg-run.txt`): del mando a la pantalla, cuadro por cuadro.
- **Copia del cuadro en 3 hilos.** Medido en una PS5 base: de 4.5 a 3.4 ms por copia. Si notas tirones:
  `/data/ps5-fg-copy1`.
- **Menos esperas de pantalla:** en las pruebas, el tiempo que el loop esperaba a la pantalla bajó un 80 %.
- 🧪 **Modo «mismo cuadro» (experimental, apagado por defecto).** El cuadro generado se calcula justo después de su
  propio cuadro real, sin esperar al siguiente: unos **30 ms menos de latencia a 30 FPS** (estimado). En la primera
  prueba se notaba muy directo, pero el juego bajaba a ~20 FPS reales porque la GPU esperaba la copia de la CPU. Esta
  versión hace que la GPU copie el cuadro ella misma con su motor DMA; todavía falta probarlo. Se activa quitando el
  `#` de `sameframe` en `/data/ps5-fg/settings.txt` (o creando la carpeta `/data/ps5-fg-sameframe`). Si ves fallos de
  imagen con él: `sf-cpucopy`.

### 🎨 Estética nueva: «Obsidian Amber»
Menú rediseñado: panel de grafito con esquinas cortadas, borde de brasa a ámbar y dorado, selección en barra ámbar,
valores en chips y tipografía Lato. Mismo tamaño y rendimiento que antes.

### 🧩 49 parches integrados
El pack «GTA VI All Patches» viene dentro del ELF: aparece en **Parches del juego → Tus parches XML** sin copiar nada a la
consola. Todos empiezan apagados, se aplican al siguiente inicio y pasan los mismos controles de seguridad que cualquier
XML. Cada uno muestra a su autor: EizoVoid, HSgod, ZiZc3, Criminal, OverkillLabs3, Kemerd, TaPiOn- e idarius.
⚠️ Los de 60/40 FPS, resolución y los presets de HSgod pueden chocar con la generación de cuadros: actívalos de uno en
uno.

### Estado
- ✅ Probado en consola: cola corta, reparto uniforme apagado, Anti-Lag a 2 ms, medición de latencia, copia en 3
  hilos, menú nuevo, avisos en español y pack de parches.
- 🧪 Experimental: modo «mismo cuadro» con copia por GPU. Si los pruebas, manda tu
  `ps5-lsfg-run.txt` (líneas `latency:` y `pipeline:`).

### Créditos
Proyecto original: **Sword (@Swordpdf)** y sus colaboradores (lista completa en `README_EN.md` del repositorio y en [ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg#contributors)). Driver Vulkan de PS5:
Mihawk-99. LSFG: lsfg-vk y Eden Emulator Project. FSR 3.1: AMD. Fuentes: DejaVu y Lato. Parches: sus autores.
Licencia GPL-3.0. `Lossless.dll` no se incluye.

---

## Post corto

> 🔥 **Frame Gen NEXT by LenonART v1.0** ya disponible
>
> Fork del frame gen de PS5 de **Sword (@Swordpdf)**, enfocado en la menor latencia:
> ⚡ cola de pantalla más corta, Anti-Lag más fino y un modo experimental que calcula el cuadro generado sin esperar al
> siguiente (~30 ms menos, estimado)
> 🎨 menú nuevo «Obsidian Amber»
> 🧩 49 parches de la comunidad integrados en el menú, cada uno con su autor
>
> 📥 `framegen-next-by-LenonART.elf` en Releases · L1 + R1 + táctil para el menú
> Créditos completos en el repositorio. GPL-3.0.
