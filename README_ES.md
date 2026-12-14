# PS5 MVFG — Guía en español

> **ps5-mvfg-next**, de **LenonART**, es un fork de [ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg) (GPL-3.0, con sus créditos: [NOTICE.md](NOTICE.md)) que busca la mejor imagen con el menor tiempo de respuesta:
> reescalado FSR 3.1.6, extrapolación en MOTION, Frame Warp de cámara y Anti-Lag. Plan: [docs/diseno-proyecto-nuevo.md](docs/diseno-proyecto-nuevo.md).
> Los cambios del fork están en la [portada](README.md#qué-cambia-en-este-fork); el resto de esta guía describe ps5-mvfg tal como lo creó Sword.

**PS5 MVFG** añade generación de cuadros a un juego de PS5 en una consola PS5 o PS5 Pro con jailbreak. Puede generar una salida de **40 → 120 FPS** en pantallas de 120 Hz o **30 → 60 FPS** en pantallas de 60 Hz, según el modo y la configuración compatibles.

El proyecto incluye tres generadores:

- **MOTION:** crea cuadros intermedios usando los vectores de movimiento y la profundidad del propio juego.
- **FSR3:** interpolación de cuadros AMD FidelityFX FSR 3.1.6 (SDK 2.4.0).
- **LSFG:** generación de cuadros de Lossless Scaling. Requiere tu propio archivo `Lossless.dll`.

La configuración se controla desde el menú integrado del juego. Después de enviar el ELF a la consola, no se necesita mantener un PC conectado.

## Menú en español

La interfaz del menú, sus descripciones y las notificaciones están traducidas al español. Los nombres técnicos y las claves internas de configuración se conservan para mantener la compatibilidad.

**Abrir o cerrar:** mantén **L1 + R1** y pulsa el panel táctil.

- **Arriba / Abajo:** seleccionar una opción.
- **Izquierda / Derecha / Cruz:** cambiar el valor.
- **Círculo:** volver a la página anterior; en la página principal, cerrar el menú.

| Página | Opciones principales |
|---|---|
| **Principal** | Perfil, modo, generador, nitidez, color y contraste |
| **Ajustes** | HUD, máscaras de interfaz, cambios de escena, protección del jugador, escala de flujo LSFG y Anti-Lag |
| **Escalado** | Escalador, salida 1440p/4K, resolución interna, detalle de texturas y guardar tras reiniciar |
| **Parches del juego** | Superposición de estadísticas, desenfoque, logos de inicio, clima dinámico, campo de visión, inicio automático y parches XML |

Los perfiles integrados son **AUTO**, **CALIDAD** y **RENDIMIENTO**. También puedes guardar tus propios perfiles desde **Ajustes → Guardar perfil**.

## Requisitos

- PS5 o PS5 Pro con jailbreak y un cargador ELF escuchando en el puerto `9021` (kstuff activo).
- Juego en la versión `01.002.001`.
- Tu propio `Lossless.dll` de Lossless Scaling `3.2.2.0` en `/data/ps5-lsfg/` para utilizar LSFG. No se incluye porque pertenece a una aplicación de pago.
- Si después de iniciar el juego no aparecen registros en `/data/ps5-framegen-logs/`, comprueba que el juego pueda acceder a `/data`; el proyecto recomienda iniciar ShadowMount+ primero.

## Instalación

1. Descarga el archivo ELF de la sección [Releases](../../releases/latest) de este fork (la versión original de Sword está en [ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg/releases/latest)) y revisa las notas para saber cuál debes enviar.
2. Cierra el juego y envía el `.elf` a la consola por el puerto `9021`.
3. Inicia el juego y carga tu partida. La generación de cuadros se activa al entrar al mundo.
4. Abre el menú con **L1 + R1 + panel táctil**. Una instalación nueva comienza con el perfil **AUTO**.

Para actualizar, envía el nuevo ELF en lugar del anterior. La configuración, los perfiles y los parches XML se conservan.

## Ajustes y perfiles personalizados

Los perfiles personalizados son archivos `.txt` dentro de `/data/ps5-fg-presets/`. Las claves y los valores del archivo deben conservar sus identificadores internos en inglés; no traduzcas esos valores. Ejemplo:

```ini
name=Mi perfil
mode=40-120          # 40-120 | 60-120 | 30-60 | unlocked | off
generator=fsr3       # motion | lsfg | fsr3
sharpness=med        # off | low | med | high
color=cinema         # off | subtle | vivid | cinema
```

El archivo `/data/ps5-fg/settings.txt` reúne los interruptores de configuración. También puedes editarlo mediante FTP.

Los parches XML propios deben estar en `/data/ps5-fg-patches/` o en la carpeta `xml_prospero` reconocida por el proyecto. Se muestran en **Parches del juego → Tus parches XML** y se aplican en el siguiente inicio cuando corresponda.

## Compatibilidad indicada por el proyecto

| Consola | Firmware indicado como probado |
|---|---|
| PS5 Pro | 11.60 · 13.00 · 13.40 · 13.60 |
| PS5 estándar (fat/slim) | 4.03 · 4.50 · 4.51 · 5.50 · 6.02 · 7.20 · 8.00 · 9.60 · 10.01 · 11.00 · 11.20 · 11.40 · 11.60 · 12.02 · 13.00 · 13.20 · 13.60 |

La documentación original aclara que el firmware sin un perfil específico utiliza una configuración genérica y puede no estar probado. La disponibilidad de memoria libre de la consola también influye en el funcionamiento.

## Compilación

Consulta [`BUILD.md`](BUILD.md) para ver los requisitos del SDK, LLVM, Vulkan y el orden de compilación. Esa guía técnica se conserva en su idioma original para no alterar comandos, nombres de herramientas ni instrucciones del entorno.

## Licencia

El proyecto se distribuye bajo **GPL-3.0-or-later**. Consulta [`LICENSE`](LICENSE). La fuente tipográfica DejaVu Sans conserva su licencia en `third_party/dejavu-fonts/LICENSE`.

> Esta traducción modifica los textos visibles del menú y añade los glifos españoles a la fuente generada. No cambia las claves de los interruptores, el formato de los perfiles ni la lógica de generación de cuadros.
