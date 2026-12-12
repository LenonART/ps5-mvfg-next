# NOTICE

**ps5-mvfg-next** is a fork of **[ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg)** (GPL-3.0-or-later), maintained
by **LenonART**. It keeps ps5-mvfg's license, copyright notices and credits, and adds its own work on top.

*ps5-mvfg-next es un fork de ps5-mvfg (GPL-3.0-or-later), mantenido por LenonART. Conserva la licencia, los avisos de
copyright y los créditos de ps5-mvfg, y añade su propio trabajo encima.*

## Original work

- **ps5-mvfg** by [Swordpdf](https://github.com/Swordpdf) and its contributors, listed by name in
  [README.md > Contributors](README.md#contributors). Everything not listed under "Changes in this fork" below is
  their work, unchanged.
- **PS5 Vulkan driver** (`driver/`): Copyright (C) 2026 Mihawk-99, GPL-3.0-or-later.
- **LSFG backend** (`third_party/lsfg-vk/`): lsfg-vk and the Eden Emulator Project, GPL-3.0.
- **FSR 3.1 shaders** (`native/m3b3/fsr3/`): adapted from AMD FidelityFX SDK, MIT (`native/m3b3/fsr3/README.md`).
- **VKLoader + VMA** (`native/m3b3/vkloader/`): AMD, MIT.
- **DejaVu Sans** (`third_party/dejavu-fonts/`): its own license.

## Changes in this fork

Modified by **LenonART** (GPL-3.0 section 5a: modified files and dates):

| Date | File | Change |
|---|---|---|
| 2026-12-12 | `NOTICE.md` | New: this file |
| 2026-12-12 | `docs/diseno-proyecto-nuevo.md` | New: the fork's design (FSR 3.1.6 upscaling, MOTION extrapolation, camera Frame Warp, Anti-Lag, phases) |
| 2026-12-12 | `native/m2r/fwprobe.c` | New section [7]: which PSSR library (`libScePsml*`) the game loads |
| 2026-12-12 | `README.md`, `README_ES.md` | Fork note; FSR 3.1.6 version |
| 2026-12-12 | `docs/fsr3.md`, `docs/technical.md`, `native/m3b3/fsr3/README.md` | FSR 3.1.6 / AMD FSR SDK 2.4.0 version |

Every later change adds a row here, and each modified source file says so in its header.

## License

GPL-3.0-or-later, the same as ps5-mvfg: see [LICENSE](LICENSE).
