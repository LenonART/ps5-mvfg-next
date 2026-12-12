# Diseño del proyecto nuevo: máxima calidad con el menor tiempo de respuesta

**Autor:** LenonART. **Estado:** borrador de diseño, 2026-12-12. Todavía no hay código.
**Base:** fork de `ps5-mvfg` (GPL-3.0, así que el proyecto nuevo también es GPL-3.0). Nombre provisional: `ps5-mvfg-next`.
**Juego y hardware:** los mismos que `ps5-mvfg`: `PPSA38500` `01.002.001`, PS5 base y PS5 Pro con jailbreak.

---

## 1. Objetivo y cómo se mide

Dos objetivos a la vez, que el jugador puede equilibrar desde el menú:

1. **Calidad:** el mejor reescalado y la mejor generación de frames que se pueden usar legalmente en esta consola.
2. **Tiempo de respuesta:** el menor posible entre el mando y la imagen.

**Cómo se mide la latencia:** se reutiliza la sonda de `antilag.inc` (`pad(i) -> gpu(i+1)`, ver `docs/fsr3.md` §9) y se
le añade el momento en que el frame sale a pantalla (`flip` del frame que ya contiene esa entrada). Cada fase de este
plan se acepta o se descarta midiendo en la consola, 300 frames por prueba, como en `docs/fsr3.md` §9.4.

**Punto de partida medido** (PS5 base 13.42, FSR3 30→60 HDR, Anti-Lag v3 activado):

| Medida | Valor |
|---|---:|
| `pad(i) -> gpu(i+1)` p50 / p95 | 83.7 ms / 88.7 ms |
| Lo mismo sin Anti-Lag | 95.2 ms / 108.7 ms |

**De dónde salen esos ms:**

| Parte | Aproximado | ¿Lo podemos reducir? |
|---|---|---|
| Juego: simula N+1 mientras dibuja N | casi 2 frames reales | Solo con más fps reales (§4.1) |
| Retención de la interpolación | ~1 frame real (25 ms a 40 fps, 33 ms a 30 fps) | Sí: extrapolación (§4.3) |
| Cola de GPU con entrada vieja | 13–18 ms (ya recortados por Anti-Lag) | Ya hecho; reajustar (§4.5) |
| Giro de cámara | todo lo anterior | Sí: Frame Warp (§4.4) |
| Televisor | 5–15 ms en modo juego | No (consejo al usuario) |

**Objetivos, por confirmar midiendo:**
- **Modo RESPUESTA:** quitar la retención de la interpolación, es decir, aproximadamente un frame real menos que hoy.
- **Giro de cámara con Frame Warp:** que el giro responda en el siguiente refresco de pantalla tras leer el mando (8.3 ms a 120 Hz, 16.7 ms a 60 Hz), y no casi dos frames reales después.

---

## 2. Qué se toma de cada fuente

| Fuente | Licencia | Qué se usa | Qué no se usa |
|---|---|---|---|
| `ps5-mvfg` | GPL-3.0 | Todo lo que ya funciona en la consola: hooks del flip y del upscaler (`mvview.inc`, `upscale_live.inc`), driver `ps5vk`, pacing (`loop_label_inline.inc`), Anti-Lag v3, MOTION, el port de FSR3, máscaras de UI, snapshot temprano con PSSR, menú, perfiles de firmware, `fwprobe` | **LSFG** (`lsfg_hdr.inc` y su ruta): el más pesado, depende del `Lossless.dll` de cada usuario y da peor calidad |
| AMD FidelityFX SDK 2.4.0 | MIT | **Reescalador FSR 3.1.6** (`Kits/FidelityFX/upscalers/fsr3/include/gpu/fsr3upscaler/`), interpolación FSR 3.1.6, optical flow | Todo lo de `signedbin/` (FSR 4, FG por IA): binario cerrado y su licencia prohíbe la ingeniería inversa |
| OptiScaler | GPL-3.0 | Ideas y, si hace falta, código de sus shaders propios: comparación HUD/sin HUD (`hudless_compare_compute`), escalado de salida, RCAS | Su carga de FSR 4 (`fsr4/`): solo funciona con las DLL de AMD en Windows |
| PSSR / PSSR 2.0 (Sony) | sistema | En PS5 Pro, el PSSR del juego tal cual (con "Mejorar la calidad de imagen de PSSR", PSSR 2.0) | Llamar nosotros a la librería: es privada |

---

## 3. Arquitectura

```text
 mando ──► [Anti-Lag: retrasa la lectura] ──► juego simula N+1 / dibuja N
                                                  │ color + profundidad + vectores (apply, slot 13)
                                                  ▼
                         ┌──────────── REESCALADO ────────────┐
                         │ PS5 base: FSR 3.1.6 (nuevo)         │
                         │ PS5 Pro:  PSSR del juego (o 2.0)    │
                         └──────────────────┬─────────────────┘
                                            ▼
                 ┌──────────── GENERACIÓN DE FRAMES ────────────┐
                 │ CALIDAD:   FSR3 interpolación (N-1 → N)       │
                 │ RESPUESTA: MOTION extrapolación (N → N+1/3…)  │
                 └──────────────────┬──────────────────────────┘
                                    ▼
             [FRAME WARP: gira la imagen con el último estado del stick]
                                    ▼
                    pacing a 120 Hz / 60 Hz ──► pantalla
```

**Modos del menú** (fila *Modo de respuesta*, en vivo):

| Modo | Reescalado | Generación | Frame Warp | Para qué |
|---|---|---|---|---|
| **CALIDAD** | FSR 3.1.6 / PSSR | FSR3 interpolación | apagado | La mejor imagen, latencia como hoy |
| **EQUILIBRADO** | FSR 3.1.6 / PSSR | FSR3 interpolación | encendido | Imagen de CALIDAD con la cámara rápida |
| **RESPUESTA** | FSR 3.1.6 / PSSR, render más bajo | MOTION extrapolación | encendido | La menor latencia posible |

Anti-Lag sigue siendo una fila aparte, encendida por defecto en los tres modos.

---

## 4. Componentes

### 4.1 Reescalador FSR 3.1.6 (PS5 base)

**Por qué:** en la PS5 base solo existe el TAA del juego. FSR 3.1.6 da más calidad con el mismo render, o la misma
calidad con menos render, y menos render significa más fps reales y menos latencia del juego.

**Cómo:**
- Mismo método que el port de interpolación: los shaders de `fsr3upscaler/` pasan a GLSL/SPIR-V para `ps5vk`, en FP32,
  con reducciones en LDS, ≤ 128 hilos por grupo, ≤ 4 imágenes de escritura y ≤ 16 KB de LDS (`native/m3b3/fsr3/README.md`).
- Punto de entrada: el apply del upscaler de reserva (slot 13, `mv_apply_hook` en `mvview.inc`), que ya recibe el
  color, la profundidad y los vectores. En modo FSR 3.1.6 ejecuta nuestros pases **en lugar** del original y escribe
  en la imagen de salida del juego.
- Resolución de render: la que ya cambia `upscale_live.inc` en vivo (1440p / 1080p / 720p), más los pasos intermedios
  que ya existen (1116p).

**Incógnitas que hay que resolver primero:**
1. **El jitter de la cámara:** FSR necesita el desplazamiento subpíxel de cada frame. El TAA del juego tiene "fases de
   jitter" (`upscale_live.inc`), así que existe; falta encontrar dónde guarda el valor de cada frame.
2. **La imagen de salida:** su descriptor y su formato, para escribir en ella sin romper el resto de la cadena de posproceso.
3. **El coste en la GPU:** a medir en la consola. Si a 1440p→4K no cabe en el presupuesto de 40 fps, se usa con salida 1440p.

### 4.2 Reescalado en PS5 Pro

Sin cambios respecto a `ps5-mvfg`: PSSR 35 % o el TAA del juego. Lo nuevo:
- La fila Upscaler muestra `PSSR 2` cuando lo detecta. Para eso hacen falta los dos logs de `fwprobe` [7], con el
  ajuste activado y desactivado.
- La opción FSR 3.1.6 también se ofrece en la Pro en modo TAA, para comparar.

### 4.3 MOTION con extrapolación (modo RESPUESTA)

**Por qué:** la interpolación espera al frame N+1 para generar los frames entre N y N+1. La extrapolación genera
N+1/3 y N+2/3 solo a partir de N, y el frame real N sale a pantalla en cuanto está listo.

**Cómo:**
- Los vectores del juego apuntan de N a N-1. Para proyectar hacia delante se invierten y se escalan por t (1/3, 2/3),
  suponiendo velocidad constante.
- Se proyecta hacia delante con prueba de profundidad: los pases `fi_mv_scatter_keys` / `fi_mv_scatter_write` del
  port de FSR3 ya lo hacen.
- Los huecos se rellenan con la pirámide de 9 niveles de MOTION. El HUD y el personaje se copian del frame real
  (máscaras de UI y protección del personaje).
- Pacing: el frame real va primero, después los generados (`real, +1/3, +2/3`). Esto cambia el orden actual de
  `loop_label_inline.inc` (`gen 1/3, gen 2/3, real`) y hace que ya no haga falta retener el frame.

**Riesgos:**
- Cuando un objeto cambia de dirección de golpe, la suposición de velocidad constante falla y el objeto se pasa de largo un momento.
- En las zonas que quedan al descubierto no hay información en ningún frame. Son peores que con la interpolación,
  que sí tiene el frame siguiente.
- Mitigación: limitar cuánto se extrapola en píxeles que se mueven rápido, y no generar en cortes de cámara (como ahora).

### 4.4 Frame Warp de cámara (modos EQUILIBRADO y RESPUESTA)

**Por qué:** el giro de cámara es lo que más se nota. Justo antes de mostrar cada frame, real o generado, se gira la
imagen lo que la cámara habría girado con la entrada más reciente del stick derecho.

**Cómo:**
- **Entrada:** `menu_pad_hook` ya ve cada estado del mando que lee el juego (`padhook.inc`). Para el warp hace falta
  además leer el mando al presentar cada frame, así que se añade una lectura propia con el mismo handle, sin cambiar
  lo que recibe el juego.
- **Modelo del stick:** cuántos grados por segundo gira la cámara del juego según la posición del stick, incluidas su
  curva, su aceleración y su suavizado. Se calibra con `padhook.inc` (`set`, `sweep`), midiendo el giro real en las
  capturas de vectores (`mvview`).
- **Warp:** solo rotación. Es una homografía que no depende de la profundidad, así que cuesta muy poco. El FOV se
  conoce porque el proyecto ya tiene el parche de campo de visión.
- **Bordes:** al girar aparece una franja sin imagen. Se rellena estirando el borde, con un desenfoque suave; más
  adelante se podría renderizar con margen.
- **Corrección:** cuando el juego ya ha aplicado ese giro en un frame real, el warp del frame siguiente resta lo que
  ya está aplicado. Lo ideal es leer la orientación de la cámara del juego en memoria; mientras tanto se estima con
  los vectores de movimiento.

**Riesgos:**
- Si el modelo del stick no coincide con el juego, la imagen "rebota": se pasa y luego vuelve. Por eso va detrás de
  una opción y se ajusta midiendo.
- En el coche y en las cinemáticas la cámara no obedece directamente al stick: el warp se apaga en vehículos, menús y
  cortes de cámara.

### 4.5 Anti-Lag y pacing

- Anti-Lag v3 (`antilag.inc`) se mantiene. En modo RESPUESTA, sin retención, el plazo `due_flip` adelanta; hay que
  volver a ajustar el margen anti-burbuja midiendo.
- La lectura del mando para el Frame Warp va al final del todo, justo antes del flip, independiente de cuándo lea el juego.

---

## 5. Plan por fases

Cada fase termina con una medición en la consola y la decisión de seguir o no.

| Fase | Trabajo | Se da por buena si… |
|---|---|---|
| **0. Fork** | Copiar `ps5-mvfg`, renombrar, compilar, comprobar que todo funciona como antes. *Hecho el fork (2026-12-12); LSFG pasa a la fase 0b* | Mismos fps y misma latencia que `ps5-mvfg` |
| **0b. Quitar LSFG** | El módulo arranca desde el backend de LSFG (`lsfg_test.cpp`, `heap.cpp`) y su build lee `Lossless.dll`: separar el arranque del dispositivo Vulkan de LSFG, quitarlo del build, del menú y de los presets. Necesita el entorno completo del módulo (`BUILD.md`: checkout de PS5SX2) y una prueba en la consola | El módulo compila sin `Lossless.dll` y MOTION / FSR3 funcionan igual |
| **1. Medición** | Ampliar la sonda de Anti-Lag hasta el flip que muestra la entrada; registrarla en el log | Tenemos la línea base de los tres modos actuales |
| **2. Extrapolación** | MOTION extrapolación + pacing `real, +1/3, +2/3` | Aproximadamente un frame real menos de latencia, y artefactos aceptables al conducir y girar |
| **3. Frame Warp** | Lectura del mando al presentar, calibración del stick, warp de rotación, bordes | Giro de cámara en el siguiente refresco tras leer el mando, sin rebote visible |
| **4. FSR 3.1.6 reescalado** | Jitter, imagen de salida, port de los shaders, hook en el apply | Mejor imagen que el TAA del juego con el mismo render, y que quepa a 40 fps |
| **5. Modos y menú** | Fila *Modo de respuesta*, presets, `PSSR 2` en la Pro, documentación en español e inglés | Los tres modos funcionan en vivo en PS5 base y Pro |

Las fases 2 y 3 van primero porque son las que más reducen la latencia. La fase 4 mejora la calidad y, con un render
más bajo, también la latencia.

---

## 6. Lo que queda fuera, y por qué

- **FSR 4 / FSR 4.1:** solo existe como DLL firmadas de AMD para Windows. La licencia prohíbe la ingeniería inversa,
  y las versiones de la comunidad parten del código que AMD publicó por error y retiró.
- **Generación de frames por IA (FSR "Redstone"):** cerrada y solo para RDNA 4.
- **QSSR en PS5 base:** cada juego tiene que integrar la librería de Sony, y `PPSA38500` 01.002.001 no la trae.
- **LSFG:** se quita para simplificar; los otros dos generadores lo superan en calidad y en coste.
