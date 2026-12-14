# Guion del video · Frame Gen NEXT by LenonART

Duración: unos 4 minutos. Cada bloque tiene lo que dices (**VOZ**) y lo que se ve (**PANTALLA**).
Habla con tus palabras; las cifras marcadas «estimado» dilo así, porque todavía no están medidas en la consola.

---

## 0:00 · Gancho (10 s)
**PANTALLA:** el juego corriendo; abres el menú nuevo con L1 + R1 + táctil.
**VOZ:** «Esto es Frame Gen NEXT: generación de cuadros en PS5, con menos latencia, un menú nuevo y 49 parches dentro.
Te explico qué cambié y por qué.»

## 0:10 · De dónde viene (30 s)
**PANTALLA:** el repositorio original de Sword en GitHub, y luego el tuyo.
**VOZ:** «Esto no empieza de cero. La base es ps5-mvfg, el proyecto de Sword y su comunidad, que ya generaba cuadros
en PS5 y PS5 Pro: de 30 a 60 o de 40 a 120 FPS. Yo hice un fork, una copia que respeta su licencia y sus créditos, y
me enfoqué en una cosa: que el juego responda más rápido.»

## 0:40 · Qué es la latencia y por qué importa (40 s)
**PANTALLA:** un esquema simple: mando → juego → GPU → pantalla. (Puedes usar `docs/readme/how-it-works.png`.)
**VOZ:** «Generar cuadros hace que el juego se vea más fluido, pero tiene un coste: para inventar un cuadro intermedio
hay que tener los cuadros reales, y eso añade espera entre que pulsas el botón y lo ves en pantalla. Esa espera es la
latencia. Mi objetivo fue recortarla en cada paso del camino.»

## 1:20 · Los cambios de latencia (70 s)
**PANTALLA:** el log `ps5-lsfg-run.txt` con la línea `latency:`; luego las carpetas en `/data/` por FTP.
**VOZ:**
1. «Primero, medir. Añadí una línea al log que dice cuántos milisegundos pasan desde que el juego lee el mando hasta
   que el cuadro sale en pantalla. Sin medir no se puede mejorar.»
2. «Segundo, la cola de pantalla. Antes, con MOTION, podían acumularse varios cuadros esperando su turno. Ahora hay
   como máximo uno, con todos los generadores.»
3. «Tercero, el reparto uniforme de cuadros. Sirve para TVs con VRR, pero en un TV normal solo añadía espera, así que
   ahora viene apagado.»
4. «Cuarto, el Anti-Lag, que duerme al juego justo antes de leer el mando: le quité un milisegundo de margen.»

## 2:30 · El modo «mismo cuadro» (45 s)
**PANTALLA:** dos líneas de tiempo, antes y después: el cuadro generado esperando al siguiente vs. calculado al momento.
**VOZ:** «El cambio grande es este. Antes, el cuadro generado se calculaba cuando el juego ya había terminado el
cuadro siguiente: eso es un cuadro entero de espera, unos 30 milisegundos a 30 FPS. En el modo "mismo cuadro" se
calcula justo después de su propio cuadro real. Lo probé y se siente mucho más directo, casi sin input lag. Pero el
juego bajó de 27 a 20 FPS reales: la GPU se quedaba parada esperando a que el procesador copiara cada imagen. Así que
lo cambié: ahora la propia GPU copia la imagen con su motor de copia, sin esperar a nadie. Por eso viene apagado y
marcado como experimental: se activa quitando la almohadilla de sameframe en settings.txt.»
**TEXTO EN PANTALLA:** «~30 ms menos (estimado) · experimental · apagado por defecto».
**NOTA:** cuando tengas la prueba con la copia por GPU, cambia esta frase por los FPS y ms medidos.

## 3:15 · El menú nuevo (20 s)
**PANTALLA:** recorrido por el menú: página principal, Ajustes, Parches.
**VOZ:** «También le di una identidad propia: Obsidian Amber. Panel oscuro con esquinas cortadas, tonos ámbar y
tipografía nueva. Abajo sigue el crédito a Sword, porque el proyecto es suyo.»

## 3:35 · Los 49 parches (25 s)
**PANTALLA:** Parches del juego → Tus parches XML; pasas por la lista y enseñas el autor en la descripción.
**VOZ:** «Y metí dentro un pack de 49 parches de la comunidad: cámara, clima, efectos, trucos. Antes había que copiar el
XML a la consola; ahora están en el menú. Empiezan apagados, cada uno con el nombre de su autor, y se aplican al
reiniciar el juego. Ojo: los de 60 o 40 FPS y los de resolución pueden chocar con la generación de cuadros, actívalos de
uno en uno.»

## 4:00 · Cierre (15 s)
**PANTALLA:** el repositorio y el archivo `framegen-next-by-LenonART.elf` en Releases.
**VOZ:** «El archivo se llama framegen-next-by-LenonART.elf y está en Releases. Si lo pruebas, mándame tu log para
medir cuánta latencia ganamos de verdad. Gracias a Sword y a todos los que hicieron posible el proyecto original.»

---

### Para grabar
- Captura el menú en la consola (o usa `docs/readme/menu-obsidian-amber.png`).
- Si tienes el log con la línea `latency:`, enséñala con el modo «mismo cuadro» apagado y encendido: es la mejor prueba.
- No muestres `Lossless.dll` ni lo enlaces: no se puede distribuir.
