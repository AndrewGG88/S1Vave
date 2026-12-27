# S1Vave V3.0 on the M-VAVE SMK-37 Series

S1Vave V3.0 runs natively on the **M-VAVE SMK-37** keyboards: the **SMK-37 Pro**, the **SMK-37 Elite**, and the **MKE-P37** (and the **Donner Starrykey 37 Play**, using the Pro package).

They share the same JieLi AC791N MCU as the FM-1, running the exact same **S1Vave V3.0 Dual-Oscillator sound engine** — including **OSC 2 (`MORPH` / Sync / Cross-FM / Ring Mod)**, **7 Filter Models (`S-1`..`SH101`)**, **LFO 2 (16 targets, `BIP`/`UNI`)**, **Stereo Spread & Detune**, **8-Stage Phaser**, **Adv FX Slot (`REDUCE`/`DIST`)**, **Ping-Pong Delay**, **Reverb Pre-Delay**, **20 Hz DC-blocker**, and **128 unified flash presets** — paired with the SMK-37's full hardware interface: **37 velocity keys**, **16 velocity pads**, **4 faders (2 banks)**, and **pitch/mod wheels**.

---

## Packages and Models (V3.0)

| Your Keyboard | Firmware Package | USB Identity |
| :--- | :--- | :--- |
| **SMK-37 Pro**, **Starrykey 37 Play** | `docs/firmware/smk37/s1vave-3.0-smk37.fwsc` | `SMK-37 Pro_95XX` |
| **SMK-37 Elite** | `docs/firmware/smk37/s1vave-3.0-smk37-elite.fwsc` | `SMK-37 Elite_95XX` |
| **MKE-P37** | `docs/firmware/smk37/s1vave-3.0-smk37-mke.fwsc` | `MKE-P37_95XX` |

Verified SHA-256 digests are listed in [docs/firmware/smk37/SHA256SUMS](docs/firmware/smk37/SHA256SUMS). Each package reports its own model identity, so M-VAVE's factory updater continues to accept that model's stock firmware afterwards.

---

## Safety, Calibration Protection & Bootloader Warning

The SMK-37 stores factory key, pad, and wheel calibration data unique to your individual unit at flash offset `0xC1000`.

- **S1Vave never writes to `0xC1000`.** The flash driver strictly enforces a protected range allow-list and **reads** your factory calibration table to apply the exact manufacturer velocity curves across all 37 keys and 16 pads.
- **Unified V3.0 Preset Storage**: Each bank of 16 presets (96-byte patch + 42-byte `OSC DRAW` / `OSC CHOP` wave payload) occupies a single 4 KiB flash sector starting at `0x000B0000` (separate from the FM-1's `0x000A0000`). Upgrading from V2.0 (99 slots) automatically migrates your saved presets on first boot.
- **⚠️ Do NOT install `m-bootloader` on SMK-37**: `m-bootloader 3.1` is **strictly for the M-VAVE FM-1**. The SMK-37 build rejects bootloader updates in `ota.c` to keep your factory SMK-37 boot sectors completely safe.
- **Return to Stock**: Install your model's factory `.fwsc` package using M-VAVE's M-UPGRADE utility at any time. Because `0xC1000` is untouched, factory playability is preserved.

---

## Installation

### Method 1: WebMIDI Browser Flasher (Recommended)
1. Open an external WebMIDI flasher such as [https://andrewgg.one/s1vave/](https://andrewgg.one/s1vave/) *(optional external closed-source site, not part of this open-source project)* in **Google Chrome**, **Microsoft Edge**, **Brave**, or **Opera** (WebMIDI + SysEx required).
2. Connect your SMK-37 (Pro, Elite, MKE-P37, or Starrykey 37) via a USB-C **data** cable.
3. Select your MIDI Input/Output ports and click **Connect Hardware Device**. The flasher auto-detects your SMK-37 model from the SysEx handshake and selects the matching V3.0 `.fwsc` package.
4. Click **Flash S1Vave to Device** and keep the cable connected until progress reaches 100% and verification completes.

### Method 2: Python CLI
```bash
# SMK-37 Pro (or Donner Starrykey 37 Play):
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37.fwsc --yes

# SMK-37 Elite:
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37-elite.fwsc --yes

# MKE-P37:
python3 tools/fm1_install.py docs/firmware/smk37/s1vave-3.0-smk37-mke.fwsc --yes
```

- **USB Rescue Mode**: Hold **OCTAVE-** while switching power **ON** to boot directly into the update loader without starting the audio engine.
- **Check Status**: `python3 tools/fm1_install.py --info` prints the active firmware identity and version.

---

## Hardware Controls (V3.0)

| SMK-37 Control | S1Vave V3.0 Function | Notes |
| :--- | :--- | :--- |
| **Keys `F3 .. G5`** | Core 27 Keys | Play notes; with `SEQ` held, white keys select steps |
| **Outer Keys** | Extended Range | `C3 .. E3` (lower) and `G#5 .. C6` (higher) with full velocity |
| **16 Velocity Pads** | 16-Step Sequencer | Step entry, hold-to-edit parameter locks, ratchets, gates |
| **`< / >` Buttons** | Step Pages (1–8) | Navigate 16-step pages across the 64-step pattern |
| **Faders 1–4** | Dual Fader Banks | Soft-takeover filter, envelope & FX controls (Bank A / B) |
| **`FADER BANK`** | Bank Toggle | Switches between Bank A and Bank B (LED lit on Bank B) |
| **Pitch Wheel** | Pitch Bend | Smooth pitch bend (configurable range `CC 18` / `CC 27`) |
| **Mod Wheel** | LFO Vibrato (`CC 1`) | Live LFO modulation depth |
| **`K1`** | Master Volume | Endless encoder; adjusts master digital output level |
| **`K2`** | Tempo (BPM) | Internal clock `40–240 BPM` |
| **`K3`** | Track Select | Toggle Track A (emerald) / Track B (orange) |
| **`K4`** | Presets & Patterns | Browse presets **`001–128`** (8 banks × 16); in `SEQ`, selects pattern `1–8` |
| **`K5 · K6 · K7 · K8`** | Page Knobs `1–4` | Four contextual encoders matching the on-screen display |
| **`PATCH`** | `HOME` (1/2 – 2/2) | `PERFORM` (Cutoff, Reso, Env, Porta) & **`FILTER` (7 Models `CC 108`)** |
| **`PARA`** | `EDIT` (1/6 – 6/6) | `OSC CORE`, `OSC 2`, `OSC MOD` (`O2 SHP`), `SUB/NOISE`, `OSC DRAW`, `OSC CHOP` |
| **`CHORD`** | `ENV` (1/2 – 2/2) | `ENVELOPE` (ADSR) & `ENV / PWM` |
| **`NOTE REPEAT`** | `LFO` (1/3 – 3/3) | `LFO`, `LFO MOD` (`L2 POL`), & **`LFO 2` (16 targets)** |
| **`SCALE`** | `SEL` (1/3 – 3/3) | `STEREO` (Spread/Detune), `ADV SLOT` (`REDUCE`/`DIST`), **`PHASER`** (7 voicings + `CUST`) |
| **`GLOBE`** | `GLO` (1/4 – 4/4) | `VOICE`, `CHORD` (4-voice memory), `GLOBAL` (`HQ`/`ECO`), `SYSTEM` (`POLY LIM`, `USB AUD`, `FW VER`) |
| **`BT`** | `SAVE` | Tap twice to save patch / DRAW / CHOP to flash (auto-names `INIT` → `PTN B-SS`) |
| **`ARP` / `FX` / `SEQ`** | Arp, FX, Sequencer | `ARP` (1/2–2/2), `FX` (`FX MIX`, `DELAY` incl. Ping-Pong, `REVERB` incl. Pre-Delay), `SEQ` (5 views) |
| **`SEQ PLAY` / `REC`** | Play / Record | Start/stop sequencer; record step notes live |
| **`OCTAVE-` / `OCTAVE+`** | Octave Shift | Transpose keyboard octaves |
| **`KNOB BANK`** | Panel Check | **Hold to open hardware diagnostics** (Flash ID, `TRIM OK`, ADCs, battery) |

> **Sound bank management**: All 128 presets use the exact same `.fxp`/`.fxb` format and SysEx protocol as the FM-1. Use the **Native JUCE Plugin** (`GRAB 128` / `SEND 128`), **VIBE FM Plugin** (`SEND ALL`), or **WebMIDI Editor** to back up and manage banks. See [docs/S1VAVE_V3_GUIDE.md](docs/S1VAVE_V3_GUIDE.md#5-managing-presets--sound-banks-128-slots-fxp--fxb--hardware-sync).

---

### The 16 Velocity Pads (Step Sequencer)
- **Set a Step**: Tap an empty pad to enter the last-played note/chord at the pad's velocity.
- **Clear a Step**: Tap a lit pad to remove it.
- **Edit Step Details**: Hold a pad and turn **`K5–K8`** for **NOTE**, **LEVEL**, **RATCHET**, and **GATE**.
- **Tied / Legato Notes**: Hold the starting pad and tap a later pad.
- **Live Pad Recording (`REC` on)**: Strike pads to record velocity-sensitive notes live.

### The 4 Faders (Soft Takeover)
| Fader | Bank A (Performance) | Bank B (Effects & Master) |
| :---: | :--- | :--- |
| **1** | Filter Cutoff (`CC 74`) | Chorus Mode (`CC 93`) |
| **2** | Filter Resonance (`CC 71`) | Delay Level (`CC 92`) |
| **3** | Filter Envelope Depth (`CC 24`) | Reverb Level (`CC 91`) |
| **4** | Envelope Release (`CC 72`) | Master Volume (`CC 7`) |

---

## Documentation & Web Tools

- **Complete V3.0 Owner's Manual**: [docs/S1VAVE_V3_GUIDE.md](docs/S1VAVE_V3_GUIDE.md)
- **Source Code**: [https://github.com/AndrewGG88/S1Vave](https://github.com/AndrewGG88/S1Vave)
- **Local Open-Source Web Tools**: `web/editor/` and `docs/sim/` inside this repository (optional external hosted mirrors — not part of this open-source project or `GPL-3.0` license — are available at [andrewgg.one/s1vave/](https://andrewgg.one/s1vave/), [editor](https://andrewgg.one/s1vave/editor/), and [simulator](https://andrewgg.one/s1vave/sim/)).
