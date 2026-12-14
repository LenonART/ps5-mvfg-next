# NOTICE

**ps5-mvfg-next** is a fork of **[ps5-mvfg](https://github.com/Swordpdf/ps5-mvfg)** (GPL-3.0-or-later), maintained
by **LenonART**. It keeps ps5-mvfg's license, copyright notices and credits, and adds its own work on top.

*ps5-mvfg-next es un fork de ps5-mvfg (GPL-3.0-or-later), mantenido por LenonART. Conserva la licencia, los avisos de
copyright y los créditos de ps5-mvfg, y añade su propio trabajo encima.*

## Original work

- **ps5-mvfg** by [Swordpdf](https://github.com/Swordpdf) and its contributors, listed by name in
  [README_EN.md > Contributors](README_EN.md#contributors). Everything not listed under "Changes in this fork" below is
  their work, unchanged.
- **PS5 Vulkan driver** (`driver/`): Copyright (C) 2026 Mihawk-99, GPL-3.0-or-later.
- **LSFG backend** (`third_party/lsfg-vk/`): lsfg-vk and the Eden Emulator Project, GPL-3.0.
- **FSR 3.1 shaders** (`native/m3b3/fsr3/`): adapted from AMD FidelityFX SDK, MIT (`native/m3b3/fsr3/README.md`).
- **VKLoader + VMA** (`native/m3b3/vkloader/`): AMD, MIT.
- **DejaVu Sans** (`third_party/dejavu-fonts/`): its own license.
- **Lato** (`third_party/lato-fonts/`): Copyright (c) 2010-2011 Łukasz Dziedzic, SIL Open Font License 1.1. The
  menu's text since this fork's "Obsidian Amber" look (glyphs drawn into `native/m3b3/menu_font.h`).
- **Game patch pack** (`patches/bundled/PPSA38500-pack.xml`, built into the payload as `native/one/bundled_xml.h`):
  the "GTA VI All Patches" PS Patch System XML, kept as received. Each patch is its authors' work, credited in its
  `Author` attribute and shown in the menu: EizoVoid; HSgod (original patches) with EizoVoid (XML conversion); ZiZc3;
  Criminal; OverkillLabs3; Kemerd (VIctory); TaPiOn-; idarius. Not covered by this repository's license: their terms
  are their authors'.

## Changes in this fork

Modified by **LenonART** (GPL-3.0 section 5a: modified files and dates):

| Date | File | Change |
|---|---|---|
| 2026-12-12 | `NOTICE.md` | New: this file |
| 2026-12-12 | `docs/diseno-proyecto-nuevo.md` | New: the fork's design (FSR 3.1.6 upscaling, MOTION extrapolation, camera Frame Warp, Anti-Lag, phases) |
| 2026-12-12 | `native/m2r/fwprobe.c` | New section [7]: which PSSR library (`libScePsml*`) the game loads |
| 2026-12-12 | `README.md`, `README_ES.md` | Fork note; FSR 3.1.6 version |
| 2026-12-12 | `docs/fsr3.md`, `docs/technical.md`, `native/m3b3/fsr3/README.md` | FSR 3.1.6 / AMD FSR SDK 2.4.0 version |
| 2026-12-12 | `native/m3b3/latency.inc` | New: input-to-screen latency of every real frame (the `latency:` line in ps5-lsfg-run.txt) |
| 2026-12-12 | `native/m3b3/loop_label_inline.inc` | Latency timestamps; the VideoOut queue drain for every generator, not FSR3 only (`/data/ps5-fg-nodrain` turns it back); even pacing off by default (`/data/ps5-fg-evenpace` turns it on) |
| 2026-12-12 | `native/m3b3/antilag.inc` | Anti-Lag base margin 3.0 -> 2.0 ms |
| 2026-12-12 | `native/m3b3/setup.sh` | Stages latency.inc |
| 2026-12-12 | `native/one/settings.inc` | Rows for `evenpace` and `nodrain` |
| 2026-12-14 | `native/m3b3/loop_label_inline.inc`, `mvfg.inc`, `fsr3.inc`, `lsfg_test.cpp`, `latency.inc` | Same-frame mode (`/data/ps5-fg-sameframe`, read at launch): each frame's generated block runs right after that frame, not after the next one; 4 chain slots; the block built one frame ahead |
| 2026-12-14 | `native/m3b3/loop_label_inline.inc` | The frame copy split over the worker and two helper threads (`/data/ps5-fg-copy1` turns it off) |
| 2026-12-14 | `native/one/settings.inc` | Rows for `sameframe` and `copy1` |
| 2026-12-14 | `native/m3b3/menu_draw.h`, `native/m3b3/gen_menu_font.py`, `native/m3b3/menu_font.h` | The menu's own look, "Obsidian Amber": graphite panel with cut corners and scanlines, ember / amber / gold edge, amber selection bar, square chips, Lato text, "FRAME GEN NEXT" title, "Fork de LenonART" subtitle; the original author's credit kept in the footer |
| 2026-12-14 | `third_party/lato-fonts/LICENSE` | New: Lato's license (SIL OFL 1.1) |
| 2026-12-14 | `patches/bundled/PPSA38500-pack.xml`, `patches/make_bundled.py`, `native/one/bundled_xml.h` | New: the patch pack built into the payload (49 entries, each credited to its author) |
| 2026-12-14 | `native/one/user_patches.inc`, `native/m3b3/menu.inc` | The built-in pack listed first among the XML patches (all off until switched on, same checks as a player's own); up to 160 entries |
| 2026-12-14 | `native/one/tests/bundled_xml_test.c`, `run_bundled_xml_test.sh`, `user_patches_test.c` | New test of the pack; the players' files test leaves the pack out |
| 2026-12-14 | `README.md` (new), `README_EN.md` (was `README.md`), `README_ES.md`, `docs/technical.md` | The fork's front page in Spanish (original author, every change, new switches); the original English README kept whole as `README_EN.md`; links |
| 2026-12-14 | `docs/readme/menu-obsidian-amber.png` | New: picture of the fork's menu |
| 2026-12-14 | `toolchain/build-all.sh`, `native/one/ps5fg.c`, `BUILD.md`, `README.md` | The payload's release name `framegen-next-by-LenonART.elf` (a copy of `ps5-fg-tester.elf`); "Frame Gen NEXT by LenonART" in the loading notice |
| 2026-12-14 | `native/one/ps5fg.c`, `native/m3b3/menu.inc`, `native/m3b3/gen_menu_font.py`, `native/m3b3/menu_font.h` | The console notices in Spanish, the loading notice says how to open the menu; the in-game banner says it too after "GENERACIÓN ACTIVA" |
| 2026-12-14 | `native/m3b3/loop_label_inline.inc`, `native/m3b3/lsfg_test.cpp`, `native/m3b3/latency.inc`, `native/one/settings.inc` | Same-frame mode: each block copies its frame into the ring itself with the command processor's DMA (the driver's DMA_DATA encoding) instead of the GPU waiting for the worker's CPU copy; the hook writes the game buffer's address into the block; a missed block is copied by the present thread; `/data/ps5-fg-sf-cpucopy` goes back to the CPU copy |
| 2026-12-14 | `README.md`, `docs/publicacion/notas-v1.0.md`, `docs/publicacion/guion-video.md` | The measured console results (copy 4.5 -> 3.4 ms, screen waits -80 %), same-frame off by default and experimental with its GPU copy, the `sf-cpucopy` switch |

Every later change adds a row here, and each modified source file says so in its header.

## License

GPL-3.0-or-later, the same as ps5-mvfg: see [LICENSE](LICENSE).
