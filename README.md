# S1Vave V3.0 — 8-Voice Dual-Oscillator Virtual Analog Tweak Synth

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Hardware Target](https://img.shields.io/badge/Target-M--VAVE%20FM--1-orange.svg)](docs/PANEL_GUIDE.md)
[![SMK-37 Port](https://img.shields.io/badge/Also%20Runs%20On-M--VAVE%20SMK--37-purple.svg)](SMK37.md)
[![Native Plugin](https://img.shields.io/badge/Plugin-VST3%20%7C%20AU%20%7C%20Standalone-0ebafb.svg)](#software-ecosystem--plugin-installation)
[![VIBE FM](https://img.shields.io/badge/VIBE%20FM-SDK%2031%20Two--Flow-6f42c1.svg)](#option-2-vibe-fm-plugin-s1vavezip)
[![V3.0 Manual](https://img.shields.io/badge/Manual-S1Vave%20V3.0%20Guide-00b887.svg)](docs/S1VAVE_V3_GUIDE.md)

**S1Vave V3.0** transforms the **M-VAVE FM-1** and **M-VAVE SMK-37** series keyboards (JieLi AC791N 32-bit RISC MCU) into an **8-voice Dual-Oscillator virtual analog tweak synth** combining SH-101 / S-1 parity with **OSC 2 (`MORPH` / Hard Sync / Cross-FM / Ring Mod)**, **7 Filter Models (including an IR3109-inspired SH-101 VCF)**, **LFO 2 (16 targets, Bipolar/Unipolar)**, **Stereo Spread & Detune**, **8-Stage Phaser**, **Adv FX Slot (`REDUCE`/`DIST`)**, **128 unified flash presets**, **Bluetooth LE MIDI**, a **Native JUCE VST3/AU/Standalone plugin** (Windows x64, macOS Universal, Linux x64), and **VIBE FM SDK 31 Two-Flow** support.

<p align="center">
  <img src="docs/snapshots/oled-01-perform.png" width="240" alt="S1Vave V3.0 on M-VAVE FM-1: 001 PTN 1-01 PERFORM page">
  &nbsp;&nbsp;
  <img src="docs/snapshots/ui-editor-v3.png" width="540" alt="S1Vave V3.0 Custom Editor UI showing Dual-Oscillator, 7 Filter Models, LFO 1 & 2, Phaser, Adv FX, and 128-Preset Controls">
</p>

> **📖 Read the complete illustrated owner's manual (24 real OLED snapshots + UI captures): [docs/S1VAVE_V3_GUIDE.md](docs/S1VAVE_V3_GUIDE.md)** (offline HTML version: [docs/S1VAVE_V3_GUIDE.html](docs/S1VAVE_V3_GUIDE.html))

---

## What's New in V3.0

S1Vave V3.0 merges the expanded dual-oscillator synthesis engine, modulation matrix, stereo effects, and studio plugin suite into the main S1Vave lineage while preserving **100% compatibility with V1/V2 patches and 99-slot `.fxb` banks**.

| Feature Area | S1Vave V2.0 | S1Vave V3.0 |
| :--- | :--- | :--- |
| **Oscillators** | OSC 1 (Saw, Pulse/PWM, Sub, Noise, DRAW, CHOP) | **Dual Oscillator**: adds **OSC 2** (`SAW`, `SQR`, `TRI`, `SINE`, **`MORPH`**), **Hard Sync** (`CC 37`), **Linear Cross-FM** (`CC 39`), **Ring Mod** (`CC 40`), & continuous **`O2 SHP`** morph sweep (`CC 109`) |
| **Filter Models** | 2 modes (`S-1`, `WARM`) | **7 selectable models** (`S-1`, `WARM`, `V-DRV`, `V-SAT`, `BP 12`, `HP 12`, **`SH101`** IR3109 VCF) on dedicated **`HOME 2/2 · FILTER`** (`CC 108`) |
| **Modulation** | Single LFO 1 | **Dual LFO**: LFO 1 + **LFO 2** (`RATE` `CC 58`, `WAVE` `CC 57`, **16 targets** `CC 54`, `AMT` `CC 55`, **`BIP`/`UNI`** polarity `CC 56`) |
| **Effects Suite** | Stereo Chorus, Delay, Plate Reverb | Adds **Stereo Spread & Unison Detune** (`CC 41–42`), **Adv FX Slot** (`REDUCE`/`DIST`, `CC 45–47`), **8-Stage Phaser** (7 classic voicings + `CUST`, `CC 43–44, 48–53`), **Ping-Pong Delay**, **Reverb Pre-Delay**, **`HQ`/`ECO`**, & **20 Hz DC-blocker** |
| **Presets & Flash** | 99 slots (split patch/wave sectors) | **128 unified flash presets** (8 banks × 16: `001–095` factory, `096–128` user `INIT`), **auto-naming**, **11 KB less MCU RAM**, one-shot V2.0 → V3.0 migration |
| **Navigation & UX** | Button cycling only | **`SELECT` Fast-Pager** (all 25 pages left-to-right), **`OCT + PRESETS`** ±16 bank jump, **`GLO + SELECT`** BPM, **`OCT + SELECT/ALGO`** transpose, **`BT MIDI`** (`fm1-kit`), **`POLY LIM 4–8`**, live battery monitor, optional FM-1 `m-bootloader 3.1` OTA allow-list |
| **Software Ecosystem** | VIBE FM single-flow WASM | **Native JUCE VST3 / AU / Standalone** (1x–4x Multi-Engine Unison), **VIBE FM SDK 31 Two-Flow** (`VIBE_PARALLEL_AUDIO`), **WebMIDI Patch Editor**, & **WebAssembly Simulator** |

---

## Core Engine Overview

- **8-Voice Virtual Analog Engine**: `MONO` (SH-101 legato glide), `UNISON` (8-voice stack), `POLY` (dynamic 8-voice, configurable `POLY LIM 4–8`), and `CHORD` (4-voice programmable chord memory on `GLO 2/4`).
- **Dual Oscillators + S-1 Wave Shaping**: PolyBLEP Sawtooth, wide-range PWM Pulse/Square (`ENV`/`MAN`/`LFO`), Sub-Oscillator (`-2o.A`, `-2oc`, `-1oc`), Pink/White Noise, **OSC DRAW** (16-step wavetable, `STEP`/`SLOPE`, `1x–32x`), **OSC CHOP** (comb slicing `1x–32x`, overtone `0–200`), plus **OSC 2** (`SAW`/`SQR`/`TRI`/`SINE`/`MORPH`, ±24 st, ±50c, Hard Sync, Cross-FM, Ring Mod).
- **7 Filter Models & Calibrated ADSR**: 24 dB/oct cascaded SVF (`S-1`, `WARM`, `V-DRV`, `V-SAT`), 12 dB/oct `BP 12` / `HP 12`, and dedicated IR3109-inspired `SH101` 4-pole VCF (`sh101_vcf.h`). Hardware-calibrated exponential RC ADSR with `LFO` / `GATE` / `G+TRG` trigger modes.
- **Dual LFO & Effects**: LFO 1 (`0.30–35.76 Hz`, audio-rate `FAST`, 31 synced note divisions, key trigger) + LFO 2 (16 targets incl. `O2 SHP`, `CUTOFF`, `OSC FM`, `RING`, `PWM`, `PHR FRQ`, Bipolar/Unipolar). Stereo Chorus (4 types), Ping-Pong Tape-Slewing Delay, Dattorro Plate Reverb (7 room types + Pre-Delay), Stereo Spread/Detune, Adv FX (`REDUCE`/`DIST`), 8-Stage Phaser (`CUST`, `P-45`, `P-90`, `STONE`, `P-100`, `BI-PH`, `VIRS`, `DEEP`), and a 20 Hz DC-blocker.
- **Dual-Track 64-Step Sequencer & Arpeggiator**: Two polyphonic tracks (A & B) with independent length, division, swing, ratchet (1–4), probability, motion recording, 8 flash pattern slots, and 1-level undo/redo (`EDIT + OCT-`/`OCT+`). Hold `ARP` (450 ms) to toggle `HOLD` latch.
- **Connectivity**: Class-compliant USB-MIDI, 44.1 kHz / 16-bit stereo USB Audio (IN+OUT), and Bluetooth LE MIDI receiver on FM-1 (via vendored `fm1-kit` `fk_ble`, toggleable on `GLO 4/4 · SYSTEM`).

---

## Managing Presets & Sound Banks (`.fxp` / `.fxb` / Hardware Sync)

S1Vave V3.0 unifies presets and `OSC DRAW` / `OSC CHOP` wave data into **128 slots arranged as 8 banks × 16 (`001–128`)**.

| Slot Range | Bank Range | Default Contents | Default Name |
| :---: | :---: | :--- | :--- |
| **`001 – 095`** | `1-01` – `6-15` | Pre-loaded V3.0 Factory Bank | `PTN 1-01` .. `PTN 6-15` |
| **`096 – 128`** | `6-16` – `8-16` | Empty User Slots | `INIT` (auto-becomes `PTN B-SS` on save) |

### 1. On the Hardware (FM-1 & SMK-37)
- **Browse**: Turn **`PRESETS`** to step through `001–128`. Hold **`OCT-` or `OCT+` + turn `PRESETS`** to jump **±16 slots (one full bank)**.
- **Track B Sound**: Select Track B (`ALGORITHM`), then turn **`PRESETS`** to assign an independent program slot to Track B.
- **Save**: **Tap `SAVE` twice** to commit the live patch (including `OSC DRAW` and `OSC CHOP` tables) to flash. Turn **`PRESETS`** while `SAVE` is armed (with `OCT±` bank jump support) to choose any destination slot `001–128`.
- **Auto-Naming**: Empty `INIT` slots automatically receive `PTN B-SS` when saved (e.g., slot `096` → `PTN 6-16`, slot `128` → `PTN 8-16`). Custom patch names are preserved.
- **V2.0 → V3.0 Migration**: Upgrading from V2.0 (99 slots) automatically migrates your saved patches and DRAW/CHOP data into the unified V3.0 flash layout on first boot.

### 2. Native JUCE Plugin (VST3 / AU / Standalone)
- **Single Patches (`.fxp`) & Full Banks (`.fxb`)**: Use **`LOAD` / `SAVE`** to import or export individual `.fxp` patches or full 128-slot `.fxb` banks. Both **V3.0 (128-slot)** and legacy **V2.0 (99-slot)** `.fxb` banks load cleanly.
- **Hardware Sync**:
  - **`GRAB` / `SEND`**: Pull or push the currently selected single patch between hardware and plugin.
  - **`GRAB 128` / `SEND 128`**: Back up or replace all 128 hardware patches over USB-MIDI SysEx. **`SEND 128`** shows a confirmation dialog defaulting to **Cancel** so you never overwrite a bank by accident.

> **Recommended workflow:** Always run **`GRAB 128`** and save a backup `.fxb` file before sending a new full bank to your hardware.

### 3. VIBE FM Plugin (`s1vave.zip`)
- Stores patches, banks, and sequences in `Music/VIBE FM/s1vave/` (`.fxp` / `.fxb` / `.s1seq` / `.mid`).
- Use **`GRAB` / `SEND`** for single patches, **`SEND ALL`** for full-bank transfers (with a `Cancel`-default overwrite warning modal), **`GRAB SEQ` / `SEND SEQ`** for dual-track hardware patterns, and **`.mid` export** to drop patterns into your DAW piano roll.

### 4. WebMIDI Patch Editor
- Self-host the open-source editor from `web/editor/`, or use the optional external hosted instance at [andrewgg.one/s1vave/editor/](https://andrewgg.one/s1vave/editor/) *(separate closed-source site, not part of this repository)* in Chrome, Edge, or Brave to audition and edit connected hardware in real time.
- Uses the **`0xFF` live-patch SysEx sentinel** so unsaved edits never overwrite slot **`#128`** (`0x7F`).
- To push the active hardware preset's full SysEx + CC snapshot into the editor, **hold `GLO` and press `D5`** on the FM-1.

### 5. Building a Custom Factory Bank into Firmware
The official V3.0 factory bank lives at [banks/s1vave_factory_v3.fxb](banks/s1vave_factory_v3.fxb) (also available in `S1Vave-Sound-Banks.zip`). You can bake any 99- or 128-slot `.fxb` bank directly into your firmware build before compiling:
```bash
python3 tools/gen_patches_from_fxb.py banks/s1vave_factory_v3.fxb
```

> See **Section 5** of [docs/S1VAVE_V3_GUIDE.md](docs/S1VAVE_V3_GUIDE.md) for the complete sound bank, migration, and SysEx workflow guide.

---

## Hardware Panel Controls (M-VAVE FM-1)

Turn **`SELECT`** to walk all **25 pages** in faceplate left-to-right order: `FX → SEL → ENV → LFO → EDIT → GLO → HOME → ARP`. Hold **`GLO` + `SELECT`** for BPM, **`OCT±` + `SELECT`/`ALGORITHM`** for Transpose, and **`OCT±` + `PRESETS`** for ±16 bank jump.

| Button | Page | Title | `K1` | `K2` | `K3` | `K4` |
| :--- | :---: | :--- | :--- | :--- | :--- | :--- |
| **`HOME`** | 1/2 | `PERFORM` | `CUTOFF` `[CC 74]` | `RESO` `[CC 71]` | `ENV AMT` `[CC 24]` | `PORTA T` `[CC 5]` |
| **`HOME`** | 2/2 | `FILTER` | `FLT COL` (`S-1`..`SH101`) `[CC 108]` | `FLT LFO` `[CC 25]` | `KEY TRK` `[CC 26]` | `ENV AMT` `[CC 24]` |
| **`EDIT`** | 1/6 | `OSC CORE` | `RANGE` (`64'`..`2'`) `[CC 14]` | `SQR LVL` `[CC 19]` | `SAW LVL` `[CC 20]` | `SUB LVL` `[CC 21]` |
| **`EDIT`** | 2/6 | `OSC 2` | `O2 WAVE` (`SAW`..`MORPH`) `[CC 33]` | `O2 SEMI` (`-24..+24`) `[CC 34]` | `O2 DETN` (`-50..+50c`) `[CC 35]` | `O2 LVL` `[CC 36]` |
| **`EDIT`** | 3/6 | `OSC MOD` | `SYNC` `[CC 37]` | `FM DPTH` `[CC 39]` | `RINGMOD` `[CC 40]` | `O2 SHP` (Morph) `[CC 109]` |
| **`EDIT`** | 4/6 | `SUB/NOISE` | `SUB TYP` (`-2o.A`/`-2oc`/`-1oc`) `[CC 22]` | `NOISE` `[CC 23]` | `NOI MOD` (`PINK`/`WHITE`) `[CC 78]` | `FINE` `[CC 76]` |
| **`EDIT`** | 5/6 | `OSC DRAW` | `DRAW SW` (`OFF`/`STEP`/`SLOPE`) `[CC 107]` | `DRW MLT` (`1x–32x`) `[CC 102]` | `STEP` (`1–16`) | `AMPL` (`-100..+100%`) |
| **`EDIT`** | 6/6 | `OSC CHOP` | `OVRTONE` (`0–200`) `[CC 103]` | `COMB` (`1x–32x`) `[CC 104]` | `TARGET` (`SQR`..`NOI`) | `MASK` (presets) |
| **`ENV`** | 1/2 | `ENVELOPE` | `ATTACK` `[CC 73]` | `DECAY` `[CC 75]` | `SUSTAIN` `[CC 30]` | `RELEASE` `[CC 72]` |
| **`ENV`** | 2/2 | `ENV / PWM` | `ENV TRG` (`LFO`/`GATE`/`G+TRG`) `[CC 29]` | `AMP MOD` (`GATE`/`ENV`) `[CC 28]` | `PWM SRC` (`ENV`/`MAN`/`LFO`) `[CC 16]` | `PW/DUTY` `[CC 15]` |
| **`LFO`** | 1/3 | `LFO` | `RATE` `[CC 3]` | `WAVE` (`SAW`..`NOISE`) `[CC 12]` | `SYNC` `[CC 106]` | `FAST/N` `[CC 79]` |
| **`LFO`** | 2/3 | `LFO MOD` | `PITCH` `[CC 13]` | `FLT LFO` `[CC 25]` | `L2 POL` (`BIP`/`UNI`) `[CC 56]` | `KEY TRG` `[CC 105]` |
| **`LFO`** | 3/3 | `LFO 2` | `L2 RTE` `[CC 58]` | `L2 WAV` `[CC 57]` | `L2 TGT` (`OFF` + 16 targets) `[CC 54]` | `L2 AMT` (`0–100`) `[CC 55]` |
| **`FX`** | 1/3 | `FX MIX` | `CHORUS` `[CC 93]` | `DLY LVL` `[CC 92]` | `REV LVL` `[CC 91]` | `DLY TIM` `[CC 90]` |
| **`FX`** | 2/3 | `DELAY` | `DLY LVL` `[CC 92]` | `DLY TIM` `[CC 90]` | `DLY FB` | `DLY MOD` (`FREE`/`SYNC`/`PP`) |
| **`FX`** | 3/3 | `REVERB` | `REV LVL` `[CC 91]` | `REV TIM` `[CC 89]` | `REV TYP` (`AMB`..`MOD`) | `PRE-DLY` (`0–100ms`/sync) |
| **`SEL`** | 1/3 | `STEREO` | `SPREAD` (`0–100`) `[CC 41]` | `DETUNE` (`0–50c`) `[CC 42]` | — | — |
| **`SEL`** | 2/3 | `ADV SLOT` | `FX MODE` (`REDUCE`/`DIST`) `[CC 45]` | `FX AMT` (`0–100`) `[CC 46]` | `FX MIX` (`0–100`) `[CC 47]` | — |
| **`SEL`** | 3/3 | `PHASER` | `PHR TYP` (`CUST`..`DEEP`) `[CC 53]` | `PHR MIX` (`0–100`) `[CC 43]` | `PHR SPD` (`0–127`) `[CC 44]` | `PHR MOD` (`0–100`) `[CC 48]` |
| **`GLO`** | 1/4 | `VOICE` | `VOICING` (`MONO`..`CHORD`) `[CC 80]` | `PORTA M` `[CC 31]` | `TRANSP` `[CC 77]` | `VOLUME` `[CC 7]` |
| **`GLO`** | 2/4 | `CHORD` | `VOICING` `[CC 80]` | `VOICE 2` (`OFF`/`-12..+12 ST`) | `VOICE 3` (`OFF`/`-12..+12 ST`) | `VOICE 4` (`OFF`/`-12..+12 ST`) |
| **`GLO`** | 3/4 | `GLOBAL` | `TEMPO` (`40–240`) | `CLICK` (`OFF`..`COUNT`) | `MIDI CH` (`OMNI`/`1–16`) | `HQ MODE` (`HQ`/`ECO`) |
| **`GLO`** | 4/4 | `SYSTEM` | `BT MIDI` (`OFF`/`ADV`/`LINKED`) | `POLY LIM` (`4–8`) | `USB AUD` (read-only) | `FW VER` (`3.0`, read-only) |
| **`ARP`** | 1/2 | `ARPEGGIO` | `ARP SW` (`ON`/`OFF`) | `HOLD` (`ON`/`OFF`) | `TYPE` (`UP`..`RND.2`) | `RATE` (`1/4`..`32T`) |
| **`ARP`** | 2/2 | `ARP CONFIG` | `NOTE PRI` (`LAST`/`LOW`) | — | — | — |

> Full layer combinations, gesture shortcuts, and SMK-37 mappings: [docs/PANEL_GUIDE.md](docs/PANEL_GUIDE.md) and [SMK37.md](SMK37.md).

---

## MIDI CC Summary (87 Parameters)

| Section | Key MIDI CCs |
| :--- | :--- |
| **OSC 1 & Wave Shaping** | `14` Range · `15` PW/Duty · `16` PWM Src · `19` Sqr · `20` Saw · `21` Sub · `22` Sub Type · `23` Noise · `76` Fine · `78` Noise Mode · `102` Draw Mult · `103` Chop Overtone · `104` Chop Comb · `107` Draw Sw |
| **OSC 2 & Cross-Mod** | `33` O2 Wave (`0..4` incl. `MORPH`) · `34` O2 Semi · `35` O2 Detune · `36` O2 Level · `37` Hard Sync · `39` Cross-FM · `40` Ring Mod · `109` O2 Morph Shape |
| **Filter & Envelope** | `24` Env Amt · `25` Flt LFO · `26` Key Trk · `27` Flt Bend · `28` Amp Mode · `29` Env Trig · `30` Sustain · `71` Reso · `72` Release · `73` Attack · `74` Cutoff · `75` Decay · `108` Filter Model (`0..6`) |
| **LFO 1 & LFO 2** | `1` Mod Wheel · `3` Rate · `12` Wave · `13` Pitch Depth · `17` Mod Depth · `18` Osc Bend · `54` L2 Target (`0..16`) · `55` L2 Amt · `56` L2 Polarity (`BIP`/`UNI`) · `57` L2 Wave · `58` L2 Rate · `79` Fast · `105` Key Trig · `106` Sync |
| **Stereo, Adv FX & Phaser** | `41` Spread · `42` Unison Detune · `43` Phaser Mix · `44` Phaser Rate · `45` FX Mode · `46` FX Amt · `47` FX Mix · `48` Phaser Mod · `49–52` Custom Phaser (`FB`/`FRQ`/`SPR`/`STG`) · `53` Phaser Type (`0..7`) |
| **Chorus, Delay & Reverb** | `89` Rev Time · `90` Dly Time · `91` Rev Level · `92` Dly Level · `93` Chorus Mode (`0..4`) |
| **Voice & Chord Memory** | `5` Porta Time · `7` Volume · `31` Porta Mode · `64` Damper · `65` Porta Sw · `77` Transpose · `80` Poly Mode · `81–83` Chord Sw 2–4 · `85–87` Chord Shift 2–4 · `120`/`123` Panic |

> Complete parameter chart and value tables: [docs/MIDI_CC.md](docs/MIDI_CC.md).

---

## Downloads & Release Bundles

All installers and bundles use stable, version-independent filenames hosted on [GitHub Releases](https://github.com/AndrewGG88/S1Vave/releases/latest) for trusted browser downloads:

| Release Bundle | Contents | Direct Download |
| :--- | :--- | :--- |
| **`S1Vave-Windows-Setup.exe`** | Windows x64 Inno Setup Installer (Native VST3 + Standalone + Factory Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-Setup.exe) |
| **`S1Vave-Windows-x64.zip`** | Windows x64 Portable (`VST3`, `Standalone`, `install_vst3.ps1`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-x64.zip) |
| **`S1Vave-macOS-Universal.pkg`** | macOS Universal Installer (`arm64 + x86_64`, VST3 + AU + Standalone) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.pkg) |
| **`S1Vave-macOS-Universal.zip`** | macOS Universal Portable (`VST3`, `AU`, `Standalone`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.zip) |
| **`S1Vave-Linux-x64.deb`** | Debian / Ubuntu x64 Package (`VST3`, `/usr/bin/s1vave`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.deb) |
| **`S1Vave-Linux-x64.tar.gz`** | Linux x64 Portable (`VST3`, `Standalone`, `install.sh`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.tar.gz) |
| **`S1Vave-Hardware-Firmware.zip`** | All `.fwsc` packages (FM-1 + SMK-37) + `fm1_install.py` + SHA256SUMS | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Hardware-Firmware.zip) |
| **`s1vave.zip`** | VIBE FM Host Plugin Package (SDK 31 Two-Flow, drag-and-drop) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/s1vave.zip) |
| **`S1Vave-Sound-Banks.zip`** | Official V3.0 Factory Sound Bank (`s1vave_factory_v3.fxb` + guide) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Sound-Banks.zip) |
| **`S1Vave-Manual-Offline.zip`** | Complete Offline HTML Owner's Manual + 27 Snapshots & Docs | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Manual-Offline.zip) |

---

## Hardware Flashing & Installation

### Option 1: External WebMIDI Browser Flashers (Optional)
Use the Python CLI installer below, or an optional external WebMIDI flasher such as [thefirmwarehub.com](https://thefirmwarehub.com) or [andrewgg.one/s1vave/](https://andrewgg.one/s1vave/) *(separate closed-source site, not part of this repository)* in **Chrome**, **Edge**, or **Brave** with a USB **data** cable.

### Option 2: Python CLI Installer
```bash
# M-VAVE FM-1:
python3 tools/fm1_install.py docs/firmware/s1vave-3.0.fwsc --yes

# M-VAVE SMK-37 Pro / Donner Starrykey 37 Play:
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37.fwsc --yes

# M-VAVE SMK-37 Elite:
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37-elite.fwsc --yes

# M-VAVE MKE-P37:
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37-mke.fwsc --yes
```

- **USB Rescue Mode**: Hold **`OCT-`** while switching power **ON** to boot straight into the update loader.
- **Optional `m-bootloader 3.1` (FM-1 only)**: S1Vave V3.0 includes a strict CRC16-pinned OTA allow-list for `fm1-uboot-3.1.fwsc` (MIT by Julius Vitkauskas). It is **optional** and **never** for SMK-37 models (the SMK-37 build rejects it).
- **Checksums**: Verified SHA-256 digests are listed in [docs/firmware/SHA256SUMS](docs/firmware/SHA256SUMS) and [docs/firmware/smk37/SHA256SUMS](docs/firmware/smk37/SHA256SUMS).

---

## Software Ecosystem & Plugin Installation

### Option 1: Native JUCE Plugin (Recommended — VST3 / AU / Standalone)
Self-contained native plugin compiled directly from the S1Vave V3.0 C DSP engine with **1x–4x Multi-Engine Unison** (`DET`, `SPR`, `Free-Phase`), zero WebView2 dependency, and full variable-buffer stability across all major DAWs.

- **Pre-built releases**: Download `S1Vave-Windows-Setup.exe` (or portable `.zip`), `S1Vave-macOS-Universal.pkg` (or `.zip`), or `S1Vave-Linux-x64.deb` (or `.tar.gz`) from the [Downloads table above](#downloads--release-bundles).
- **Build locally via CMake**:
  ```bash
  cmake -S vst3 -B vst3/build -DCMAKE_BUILD_TYPE=Release
  cmake --build vst3/build --config Release --parallel
  ```
- On Windows, run `vst3/install_vst3.ps1` after building to install `S1Vave.vst3`.

### Option 2: VIBE FM Plugin (`s1vave.zip`)
Built against **VIBE FM SDK 31** (`Protokoll 7`, **Two-Flow `VIBE_PARALLEL_AUDIO`**):
- Install the VIBE FM host plugin using **zvenson's official installer** at [thefirmwarehub.com/vibe/](https://thefirmwarehub.com/vibe/), then drag [docs/firmware/vibe/s1vave.zip](docs/firmware/vibe/s1vave.zip) (or [release_bundles/s1vave.zip](release_bundles/s1vave.zip)) directly onto the VIBE FM window. *(S1Vave distributes only the `.zip` package for VIBE FM, not an installer for the host.)*
- **Windows / Ableton Live 12 tip**: If the VIBE FM window opens blank white, install/repair **Microsoft Edge WebView2 Runtime**, toggle **Auto-Scale Plugin Window**, or set `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS=--disable-gpu`. For rock-solid zero-crash sessions on Windows/FL Studio, use the **Native JUCE Plugin** above.

> Full step-by-step plugin guides: [release_bundles/INSTALL_GUIDE.md](release_bundles/INSTALL_GUIDE.md) (English) · [release_bundles/GUIA_INSTALACION.md](release_bundles/GUIA_INSTALACION.md) (Español).

### Browser Simulator & Web Calibration Editor
```bash
sh web/sim/build.sh
python3 -m http.server 8737 -d docs/sim
```
Open `http://localhost:8737/` for the self-hosted open-source WebAssembly hardware simulator (`docs/sim/`) and open `web/editor/` for the open-source WebMIDI Editor. Optional external hosted mirrors (not part of this open-source project) are also available at [andrewgg.one/s1vave/sim/](https://andrewgg.one/s1vave/sim/) and [andrewgg.one/s1vave/editor/](https://andrewgg.one/s1vave/editor/).

---

## Building Firmware from Source (Linux / WSL2)

```bash
# 1. Prerequisites
sudo apt update && sudo apt install -y python3 python3-pip git build-essential
pip3 install Pillow

# 2. JieLi AC791N toolchain & SDK
./tools/get_toolchain.sh
git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git ~/fw-AC79_AIoT_SDK

# 3. Compile FM-1 and SMK-37 V3.0 packages
./build.sh --release 3.0
BOARD=smk37 ./build.sh --release 3.0
BOARD=smk37 MODEL=elite ./build.sh --release 3.0
BOARD=smk37 MODEL=mke ./build.sh --release 3.0
```

Pass `--no-ble` to `tools/build.py` / `build.sh` if you want to build without Bluetooth LE MIDI (`FK_BLE=0`). All builds enforce strict JieLi AC791N rules (integer-only fixed-point DSP, no 64-bit software divisions, and ROM trap checks).

---

## Documentation Index

- **[docs/S1VAVE_V3_GUIDE.md](docs/S1VAVE_V3_GUIDE.md)** ([HTML](docs/S1VAVE_V3_GUIDE.html)) — Complete illustrated V3.0 owner's manual with 24 real OLED snapshots & UI captures
- **[docs/PANEL_GUIDE.md](docs/PANEL_GUIDE.md)** — Quick reference for all 25 pages, fast-pager order, and button gestures
- **[docs/MIDI_CC.md](docs/MIDI_CC.md)** — Complete 87-parameter MIDI CC & SysEx reference
- **[SMK37.md](SMK37.md)** — M-VAVE SMK-37 Pro, Elite, MKE-P37, and Donner Starrykey 37 Play guide
- **[banks/README.md](banks/README.md)** — Official V3.0 factory sound bank (`s1vave_factory_v3.fxb`) & bank management guide
- **[release_bundles/RELEASE_NOTES_v3.0.md](release_bundles/RELEASE_NOTES_v3.0.md)** — V3.0 release notes, upgrade instructions & checksums
- **[release_bundles/INSTALL_GUIDE.md](release_bundles/INSTALL_GUIDE.md)** / **[GUIA_INSTALACION.md](release_bundles/GUIA_INSTALACION.md)** — Bilingual plugin installation & sound bank guide
- **[docs/HANDOVER.md](docs/HANDOVER.md)** — DSP equations, acoustic calibration, and fixed-point architecture
- **[docs/RULES.md](docs/RULES.md)** — JieLi AC791N compiler & memory rules
- **[DEPLOYMENT_HANDOVER.md](DEPLOYMENT_HANDOVER.md)** — V3.0 release automation & deployment checklist
- **[LICENSING.md](LICENSING.md)** — Credits, contributors, third-party notices & licenses

---

## Credits & License

**S1Vave** is free software released under the **GNU General Public License v3.0** (`GPL-3.0-only`). See [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md).

- **S1Vave Sound Engine, Dual-Osc/FX Expansion, Native Plugin & Visual Branding**: [Andrew GG](https://github.com/AndrewGG88)
- **OberVave Ancestor, Dinghy Platform & VIBE FM**: [zvenson](https://github.com/zvenson/obervave)
- **Felucca Base Platform & HAL**: [Leo Kuroshita](https://github.com/hugelton/Felucca) (@kurogedelic), Hügelton Instruments
- **SMK-37 Port**: [M. Geisler](https://github.com/genkigenki/sloop-fm1/tree/smk37)
- **BLE MIDI Stack (`fm1-kit/firmware/fk_ble`) & SH-101 Filter**: [bk40-home](https://github.com/bk40-home/fm1-kit)
- **SLOOP Platform Contributions**: [isod89](https://github.com/isod89/sloop-fm1)

- **External Website (`andrewgg.one`)**: Separate, closed-source proprietary website (**All Rights Reserved**); **not** part of the S1Vave open-source project and **not** licensed under `GPL-3.0-only`. See [TRADEMARK.md](TRADEMARK.md) and [LICENSING.md](LICENSING.md).

*Roland, AIRA, AIRA Compact, S-1, and SH-101 are trademarks of Roland Corporation. M-VAVE, FM-1, and SMK-37 are trademarks of Shenzhen Sincoo Technology Co., Ltd. S1Vave is an independent community project and is not affiliated with or endorsed by Roland Corporation or Shenzhen Sincoo Technology Co., Ltd.*
