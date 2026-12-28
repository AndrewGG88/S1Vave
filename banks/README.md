# S1Vave V3.0 Sound Banks

This folder contains the official **S1Vave V3.0 Factory Sound Bank** (`s1vave_factory_v3.fxb`), which ships pre-loaded in the firmware, desktop plugins, and release bundles.

## 128-Slot Bank Layout (8 Banks × 16)

| Slot Range | Bank Range | Default Contents | Default Name |
| :---: | :---: | :--- | :--- |
| **`001 – 095`** | `1-01` – `6-15` | Pre-loaded V3.0 Factory Bank (`s1vave_factory_v3.fxb`) | `PTN 1-01` .. `PTN 6-15` |
| **`096 – 128`** | `6-16` – `8-16` | Empty User Slots | `INIT` (auto-becomes `PTN B-SS` on save) |

## Loading & Backing Up Banks

- **Native JUCE Plugin (VST3 / AU / Standalone)**:
  - Click **`LOAD`** to import `s1vave_factory_v3.fxb` (or any legacy 99-slot V2.0 `.fxb` bank or single `.fxp` patch).
  - Click **`SAVE`** to export a single `.fxp` patch or full 128-slot `.fxb` bank.
  - Use **`GRAB 128`** / **`SEND 128`** to back up or write all 128 presets on connected M-VAVE FM-1 / SMK-37 hardware. **`SEND 128`** shows a confirmation prompt defaulting to **Cancel**.
- **VIBE FM Plugin (`s1vave.zip`)**:
  - Copy `.fxb` / `.fxp` files into `Music/VIBE FM/s1vave/` (or load directly via the custom editor).
  - Use **`GRAB` / `SEND`** for single patches and **`GRAB ALL` / `SEND ALL`** for full-bank hardware transfers.
- **WebMIDI Patch Editor** (self-host from `web/editor/`, or optional external mirror at [andrewgg.one/s1vave/editor/](https://andrewgg.one/s1vave/editor/) — separate closed-source site, not part of this open-source project):
  - Audition patches safely over USB-MIDI using the **`0xFF` live-patch sentinel** (never overwrites slot `#128`).
  - Hold **`GLO` + press `D5`** on the FM-1 to dump the active preset's SysEx snapshot into the editor.

> **Backup first:** Always run **`GRAB 128`** (Native JUCE) or **`GRAB ALL`** (VIBE FM) and save a dated `.fxb` backup before pushing a new full bank to your hardware.

## Baking a Custom Factory Bank into Firmware

Before compiling firmware from source, you can replace the built-in factory bank with any 99- or 128-slot `.fxb` file:

```bash
python3 tools/gen_patches_from_fxb.py banks/s1vave_factory_v3.fxb
```
