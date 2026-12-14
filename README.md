<h1 align="center">PS5 MVFG · NEXT</h1>

<p align="center">
  <b>Generación de cuadros para PS5 y PS5 Pro, con el menor tiempo de respuesta posible.</b><br>
  Fork de <a href="https://github.com/Swordpdf/ps5-mvfg">ps5-mvfg</a>, creado por <b>Sword</b> (<a href="https://github.com/Swordpdf">@Swordpdf</a>) · mantenido por <b>LenonART</b>
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licencia-GPL--3.0-ffa826?style=flat-square" alt="Licencia: GPL-3.0"></a>
  <img src="https://img.shields.io/badge/PS5%20%C2%B7%20PS5%20Pro-jailbreak-34e2c4?style=flat-square" alt="PS5 y PS5 Pro con jailbreak">
  <img src="https://img.shields.io/badge/juego-01.002.001-ff4e2a?style=flat-square" alt="Versión del juego 01.002.001">
</p>

<p align="center">
  <img src="docs/readme/menu-obsidian-amber.png" alt="El menú del fork: Obsidian Amber" width="520">
</p>

---

## Autor original

**PS5 MVFG es obra de Sword ([@Swordpdf](https://github.com/Swordpdf)) y de sus colaboradores.** Él creó el proyecto:
el generador MOTION, el menú integrado, el bucle de presentación, los parches del juego y casi todo lo que hay en este
repositorio. Todos sus colaboradores están nombrados en [README_EN.md → Contributors](README_EN.md#contributors).

**ps5-mvfg-next** es un fork de LenonART que parte de ese trabajo y le añade cambios propios, con un objetivo:
**la mejor imagen con el menor tiempo de respuesta**. Todo lo que no aparece en la lista de cambios de abajo es el
trabajo original de Sword, sin modificar.

- Repositorio original: **https://github.com/Swordpdf/ps5-mvfg**
- README original (inglés, completo): [README_EN.md](README_EN.md)
- Guía de uso en español: [README_ES.md](README_ES.md)
- Créditos y archivos modificados, uno por uno: [NOTICE.md](NOTICE.md)

## Qué cambia en este fork

### 1. Menos latencia

| Cambio | Qué hace | Cómo se usa | Estado |
|---|---|---|---|
| **Medición de latencia** | Mide cada cuadro real desde la lectura del mando hasta la pantalla y lo escribe en la línea `latency:` de `ps5-lsfg-run.txt`. | Siempre activo. | Probado en consola |
| **Cola de VideoOut corta con todos los generadores** | Antes solo FSR3 limitaba los cuadros en cola a 1; ahora también MOTION y LSFG, así que hay menos cuadros esperando. | Siempre activo. `/data/ps5-fg-nodrain` vuelve al comportamiento original. | Probado en consola |
| **Reparto uniforme de cuadros desactivado por defecto** | En un TV de frecuencia fija solo añadía espera. | `/data/ps5-fg-evenpace` lo vuelve a activar (para TV con VRR). | Probado en consola |
| **Anti-Lag más ajustado** | El margen base pasa de 3.0 a 2.0 ms. | Con Anti-Lag activado. | Probado en consola |
| **Modo «mismo cuadro» (sameframe)** | El cuadro generado se calcula justo después de su propio cuadro real, sin esperar al siguiente: aproximadamente **un cuadro del juego menos de latencia** (~30 ms a 30 FPS). | **Apagado por defecto.** Opcional: crea la carpeta `/data/ps5-fg-sameframe` (o quita el `#` de `sameframe` en `settings.txt`) y abre el juego. | **Experimental** |
| **Copia por GPU en el modo sameframe** | En la primera versión la GPU esperaba a que la CPU copiara cada cuadro, y en una PS5 base el juego bajaba de ~27 a ~20 FPS reales. Ahora cada bloque copia el cuadro con el motor DMA de la propia GPU, sin esperar a la CPU. | Automática con sameframe. `/data/ps5-fg-sf-cpucopy` vuelve a la copia por CPU. | **Sin probar en consola** |
| **Copia del cuadro en 3 hilos** | La copia de cada cuadro se reparte entre 3 hilos. Medido en una PS5 base: de 4.5 a 3.4 ms por copia. | Activa por defecto. `/data/ps5-fg-copy1` vuelve a un solo hilo. | Probado en consola |

### 2. Estética propia: «Obsidian Amber»

El menú del juego tiene un diseño nuevo, propio del fork:

- Panel de grafito con dos esquinas cortadas en diagonal y líneas de escaneo finas.
- Borde que pasa de brasa a ámbar y dorado, con una barra de acento en el lado izquierdo.
- La fila seleccionada se marca con una barra ámbar. Los valores van en chips cuadrados, turquesa cuando están activos.
- Tipografía **Lato** (SIL OFL 1.1, [licencia](third_party/lato-fonts/LICENSE)); los iconos siguen en DejaVu Sans.
- Título «FRAME GEN · NEXT», con «Fork de LenonART» en la página principal. El crédito a **@SWORD_PDF** se mantiene en el pie.

El tamaño, la posición y el coste del menú son los mismos de antes: solo cambia el dibujo.

### 3. Pack de parches integrado

Los **49 parches** del pack «GTA VI All Patches» vienen dentro del ELF y aparecen en
**Parches del juego → Tus parches XML**, sin copiar ningún archivo a la consola:

- Todos empiezan **apagados**. Se activan desde el menú y se aplican en el siguiente inicio del juego.
- Pasan los mismos controles que cualquier XML propio: solo la versión `01.002.001`, nunca sobre las partes que usa la
  generación de cuadros, y nunca encima de otro parche activo.
- Cada parche muestra a su **autor** al principio de su descripción: EizoVoid; HSgod (parches originales) con EizoVoid
  (conversión a XML); ZiZc3; Criminal; OverkillLabs3; Kemerd (VIctory); TaPiOn-; idarius.
- **Ojo:** los parches de 60 o 40 FPS, de resolución y los presets de HSgod cambian la tasa de cuadros o la resolución
  del juego, y pueden chocar con la generación de cuadros. Activa uno a la vez y pruébalo.

Origen: [`patches/bundled/PPSA38500-pack.xml`](patches/bundled/PPSA38500-pack.xml), convertido con
[`patches/make_bundled.py`](patches/make_bundled.py). Esos parches son obra de sus autores, no de este proyecto.

### 4. Otros

- `native/m2r/fwprobe.c`: una sección nueva [7] que indica qué biblioteca PSSR (`libScePsml*`) carga el juego.
- Documentación actualizada a FSR 3.1.6 (AMD FSR SDK 2.4.0).
- Plan del fork: [docs/diseno-proyecto-nuevo.md](docs/diseno-proyecto-nuevo.md) (reescalado FSR 3.1.6, extrapolación en
  MOTION, Frame Warp de cámara).

## Instalación

1. Descarga **`framegen-next-by-LenonART.elf`** de la sección **[Releases](../../releases/latest)** de este repositorio.
2. Cierra el juego y envía `framegen-next-by-LenonART.elf` a la consola por el puerto `9021`. Al cargar, la consola avisa «Frame Gen NEXT by LenonART se está cargando» y recuerda los botones del menú.
3. Abre el juego y carga tu partida. La generación de cuadros se activa al entrar en el mundo.
4. Abre el menú con **L1 + R1 + panel táctil**.

Los requisitos, la compatibilidad por firmware y los perfiles son los del proyecto original: [README_ES.md](README_ES.md).

### Interruptores nuevos de este fork

Son carpetas en `/data/` (puedes crearlas por FTP). Las marcadas «al iniciar» se leen al abrir el juego.

| Carpeta | Efecto |
|---|---|
| `/data/ps5-fg-sameframe` | Activa el modo «mismo cuadro» (al iniciar). |
| `/data/ps5-fg-sf-cpucopy` | En el modo sameframe, la copia del cuadro la hace la CPU en vez de la GPU (al iniciar). |
| `/data/ps5-fg-copy1` | Copia del cuadro en un solo hilo, como el original (al iniciar). |
| `/data/ps5-fg-evenpace` | Vuelve a repartir los cuadros de forma uniforme (para TV con VRR). |
| `/data/ps5-fg-nodrain` | Cola de VideoOut corta solo con FSR3, como el original. |

### Cómo medir la latencia

Después de jugar un rato, abre `/data/ps5-framegen-logs/ps5-lsfg-run.txt`:

- La línea `latency:` muestra los ms desde que se lee el mando hasta la pantalla, y si el modo sameframe está activo.
- La línea `pipeline:` muestra cuánto tarda la copia de cada cuadro (`flush_ms`, `stream_ms`, `split`).

## Compilar

Igual que el original: [BUILD.md](BUILD.md). Las pruebas del pack de parches:
`bash native/one/tests/run_bundled_xml_test.sh`.

## Licencia y créditos

- **GPL-3.0-or-later**, la misma del proyecto original ([LICENSE](LICENSE)). Este fork mantiene los avisos de copyright
  y los créditos de ps5-mvfg; cada archivo modificado lo indica en su cabecera y en [NOTICE.md](NOTICE.md).
- **Proyecto original:** [ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg) de **Sword (@Swordpdf)** y sus
  [colaboradores](README_EN.md#contributors).
- **Driver Vulkan de PS5** (`driver/`): Mihawk-99, GPL-3.0. **LSFG** (`third_party/lsfg-vk/`): lsfg-vk y Eden Emulator
  Project, GPL-3.0. **FSR 3.1**: AMD FidelityFX SDK, MIT. **Fuentes:** DejaVu Sans y Lato (OFL 1.1).
- **Pack de parches:** de sus autores (ver arriba). No está cubierto por la licencia de este repositorio.
- `Lossless.dll` no se incluye: cada jugador necesita su propia copia de Lossless Scaling.

<p align="center"><sub>ps5-mvfg-next · fork de LenonART sobre el trabajo de Sword</sub></p>
