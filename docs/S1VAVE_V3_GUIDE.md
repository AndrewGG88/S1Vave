# S1Vave V3.0 — Complete Owner's Manual & Reference Guide

> **Open-source 8-voice Dual-Oscillator Virtual Analog Tweak Synth firmware for the M-VAVE FM-1 and M-VAVE SMK-37 series, plus Native VST3/AU/Standalone plugin, VIBE FM SDK 31 package, Web MIDI Editor, and WebAssembly Browser Simulator.**

![M-VAVE FM-1 S1Vave V3.0 Hardware Panel & Fast-Pager Map](snapshots/fm1-panel-map.svg)

---

## Table of Contents

1. [Introduction & What's New in V3.0](#1-introduction--whats-new-in-v30)
2. [M-VAVE FM-1 Hardware Panel & Fast Navigation](#2-m-vave-fm-1-hardware-panel--fast-navigation)
3. [Complete Synthesis & Menu Walkthrough](#3-complete-synthesis--menu-walkthrough)
   - [Performance & Filter (`HOME` 1/2 – 2/2)](#31-performance--filter-home-12--22)
   - [Oscillator Bank, OSC 2, Cross-Mod, DRAW & CHOP (`EDIT` 1/6 – 6/6)](#32-oscillator-bank-osc-2-cross-mod-draw--chop-edit-16--66)
   - [Envelope & PWM (`ENV` 1/2 – 2/2)](#33-envelope--pwm-env-12--22)
   - [Dual LFO Modulation (`LFO` 1/3 – 3/3)](#34-dual-lfo-modulation-lfo-13--33)
   - [Time & Space Effects (`FX` 1/3 – 3/3)](#35-time--space-effects-fx-13--33)
   - [Advanced Stereo, Drive/Reducer & Phaser (`SEL` 1/3 – 3/3)](#36-advanced-stereo-drivereducer--phaser-sel-13--33)
   - [Voice, Chord Memory, Global & System (`GLO` 1/4 – 4/4)](#37-voice-chord-memory-global--system-glo-14--44)
4. [Arpeggiator & Dual-Track 64-Step Sequencer](#4-arpeggiator--dual-track-64-step-sequencer)
5. [Managing Presets & Sound Banks (128 Slots, .fxp / .fxb & Hardware Sync)](#5-managing-presets--sound-banks-128-slots-fxp--fxb--hardware-sync)
6. [M-VAVE SMK-37 Series Hardware Guide](#6-m-vave-smk-37-series-hardware-guide)
7. [Software Ecosystem: Native Plugin, VIBE FM, Web Editor & Simulator](#7-software-ecosystem-native-plugin-vibe-fm-web-editor--simulator)
8. [Flashing, Backup, Rescue & Troubleshooting](#8-flashing-backup-rescue--troubleshooting)
9. [Complete V3.0 MIDI CC & SysEx Reference](#9-complete-v30-midi-cc--sysex-reference)

---

## 1. Introduction & What's New in V3.0

**S1Vave V3.0** unifies the classic **SH-101 / S-1** tweak-synth parity engine with the expanded dual-oscillator synthesis, modulation matrix, stereo effects, and studio ecosystem previously developed under S2Vave — while keeping **100% patch and bank compatibility** with S1Vave V1/V2 presets.

Every target runs the same fixed-point integer DSP core (44.1 kHz on hardware, dynamic sample rates up to 96+ kHz in DAW plugins), verified with zero-allocation audio rendering and full 8-voice polyphony.

### V2.0 → V3.0 Upgrade Comparison

| Feature Area | S1Vave V2.0 | S1Vave V3.0 |
| :--- | :--- | :--- |
| **Oscillator Engine** | OSC 1 (Saw, Pulse/PWM, Sub, Noise, DRAW, CHOP) | **Dual Oscillator**: adds **OSC 2** (`SAW`, `SQR`, `TRI`, `SINE`, **`MORPH`**), **Hard Sync**, **Linear Cross-FM**, **Ring Mod**, & continuous **`O2 SHP`** morph sweep |
| **Filter Models** | 2 modes (`S-1`, `WARM`) | **7 selectable models** (`S-1`, `WARM`, `V-DRV`, `V-SAT`, `BP 12`, `HP 12`, **`SH101`** IR3109 VCF) on dedicated `HOME 2/2` |
| **Modulation** | Single LFO 1 | **Dual LFO**: LFO 1 + **LFO 2** (`L2 RTE`, `L2 WAV`, **16 targets**, `L2 AMT`, **`BIP`/`UNI` polarity**) |
| **Effects Suite** | Stereo Chorus, Delay, Plate Reverb | Adds **Stereo Spread & Unison Detune**, **Adv FX Slot** (`REDUCE` / `DIST`), **8-Stage Phaser** (7 classic voicings + `CUST`), **Ping-Pong Delay**, and **Reverb Pre-Delay** |
| **Output Conditioning** | Standard clip/limiter | Adds **20 Hz DC-blocker** to remove sub-sonic beating & PWM thump without losing bass |
| **Presets & Flash** | 99 slots (64 factory), split patch/wave sectors | **128 unified presets** (8 banks × 16; `001–095` factory, `096–128` user `INIT`), **auto-naming**, **11 KB less RAM**, one-shot migration |
| **Hardware Navigation** | Button cycling only | **Left-to-right `SELECT` Fast-Pager** across all 25 pages, **`OCT + PRESETS` ±16 Bank Jump**, **`GLO + SELECT` BPM**, **`OCT + SELECT/ALGO` Transpose** |
| **Connectivity & System** | USB MIDI + USB Audio | Adds hardware **`BT MIDI`** toggle (`OFF` / `ADV...` / `LINKED`), **`POLY LIM` (4–8)**, live **`USB AUD`** & battery voltage readout |
| **Total Parameters** | 59 parameters | **87 parameters** (all packed in a backward-compatible **96-byte** patch + 42-byte DRAW/CHOP payload) |
| **DAW Plugins** | VIBE FM single-flow WASM | **Native JUCE VST3 / AU / Standalone** (Windows, macOS Universal, Linux) with **1x–4x Multi-Engine Unison** + **VIBE FM SDK 31 Two-Flow** (`VIBE_PARALLEL_AUDIO`) |

---

## 2. M-VAVE FM-1 Hardware Panel & Fast Navigation

The M-VAVE FM-1 provides 4 global top controls (`PRESETS`, `SELECT`, `ALGORITHM`, `VOL`), a 240×240 ST7789 color LCD, 4 contextual page encoders (`K1–K4`), 12 function/transport buttons, 2 octave buttons (`OCT-` / `OCT+`), and a 27-key chromatic keyboard (`F3..G5`) that doubles as 16 step-sequencer pads.

<p align="center">
  <img src="snapshots/ui-simulator-v3.png" width="760" alt="S1Vave V3.0 Browser Simulator showing the full M-VAVE FM-1 panel layout">
</p>

### Top Encoders & Modifier Shortcuts

| Control | Normal Turn / Press | With Modifier Held |
| :--- | :--- | :--- |
| **`PRESETS`** | Browse programs **`001–128`** (on Track B: sets B's own sound; in Seq views: selects Pattern `1–8`; when `SAVE` armed: selects target slot) | **`OCT-` or `OCT+` + `PRESETS`**: **±16 Bank Jump** across Banks `1–8` (works both browsing and while `SAVE` is armed!) |
| **`SELECT`** | **Fast Page Changer** — cycles all 25 pages in faceplate left-to-right reading order (in Seq views: cycles the 5 sequencer views) | **`GLO` + `SELECT`**: adjust **Tempo (BPM)** and auto-jump to `GLOBAL` 3/4<br>**`OCT-` or `OCT+` + `SELECT`**: **Key Transpose** (`-60..+60 st`) and jump to `VOICE` |
| **`ALGORITHM`** | Toggle **Track A** (emerald) / **Track B** (orange) | **`OCT-` or `OCT+` + `ALGORITHM`**: **Key Transpose** (`-60..+60 st`) |
| **`VOL`** | Analog hardware master output potentiometer | Always active |
| **`OCT-` / `OCT+`** | Tap: shift keyboard ±2 octaves. Hold (>250 ms): peek at `VOICE` page | **Tap both together**: reset keyboard octave to `0`<br>**`EDIT` + `OCT-`/`OCT+`**: **Undo / Redo** sequencer edit |

### `SELECT` Fast-Pager Order (Left-to-Right Faceplate Reading Order)

Turning the **`SELECT`** encoder walks smoothly through every synthesis and system page in physical button order — Row 1 left-to-right, then Row 2:

1. **Row 1 · `FX`**: `FX MIX` (1/3) → `DELAY` (2/3) → `REVERB` (3/3)
2. **Row 1 · `SEL`**: `STEREO` (1/3) → `ADV SLOT` (2/3) → `PHASER` (3/3)
3. **Row 1 · `ENV`**: `ENVELOPE` (1/2) → `ENV / PWM` (2/2)
4. **Row 1 · `LFO`**: `LFO` (1/3) → `LFO MOD` (2/3) → `LFO 2` (3/3)
5. **Row 1 · `EDIT`**: `OSC CORE` (1/6) → `OSC 2` (2/6) → `OSC MOD` (3/6) → `SUB/NOISE` (4/6) → `OSC DRAW` (5/6) → `OSC CHOP` (6/6)
6. **Row 1 · `GLO`**: `VOICE` (1/4) → `CHORD` (2/4) → `GLOBAL` (3/4) → `SYSTEM` (4/4)
7. **Row 2 · `HOME`**: `PERFORM` (1/2) → `FILTER` (2/2)
8. **Row 2 · `ARP`**: `ARPEGGIO` (1/2) → `ARP CONFIG` (2/2)

### Color-Coded OLED Frame & Header

Every page displays:
- **3-digit red 7-segment display** (`001`–`128`), **Patch Name** (`PTN 1-01`), dirty asterisk (`*`), active mode tags (`POLY`, `CHORD`, `FX`), and a **dynamic 4-bar battery indicator** (with blinking low-voltage warning).
- **Category-colored title bar**: **Orange** (`FLT` / `PERFORM`), **Emerald Teal** (`OSC`), **Sky Blue** (`MOD` / `ENV` / `LFO`), **Cobalt Blue** (`FX` / `SEL`), **Violet** (`ARP`), **Gold Amber** (`SYS` / `GLO`).
- **`X/Y` page counter** on the right side of every multi-page banner.
- **Live oscilloscope** and **8 voice activity LEDs** at the bottom.

### Button Layer Hold Combinations

| Hold / Gesture | Action |
| :--- | :--- |
| **Tap `SAVE` twice** | Commits live patch (including `OSC DRAW` and `OSC CHOP`) to flash. Turn `PRESETS` while armed to pick target slot `001–128`. |
| **Hold `SAVE` + white keys 1–8** | Select pattern slot `1–8` |
| **Hold `SAVE` + black keys 1–8** | Copy active pattern into target slot |
| **Hold `SAVE` + press `SEL`** | **Randomize** a brand-new patch |
| **Hold `SAVE` + press `REC`** | **Mutate** the current patch subtly |
| **Hold `ARP` (450 ms)** | Toggle **`HOLD` (latch)** mode for the active track |
| **Hold `REC` (2 s)** | Clear the active sequencer track (with 1-level undo via `EDIT + OCT-`) |
| **Hold `SEQ`** | White keys `1–16` toggle steps; `OCT-`/`OCT+` paginate; knobs adjust step note, division, swing, and length |
| **Hold `EDIT`** | Erase notes with keys; knobs shift, scale length, or transpose |
| **Hold `FX`** | Instant quick-mix knobs (`Chorus`, `Delay Level`, `Reverb Level`, `Delay Time`) from any page |
| **Hold `GLO`** | Key 1/2 mutes Track A/B; Key 5/6 solos Track A/B; **`G5`** tap tempo; **`D5`** dumps active preset SysEx + CCs over USB-MIDI |
| **Hold any layer + tap `HOME`** | **Lock layer open** so you can tweak hands-free; tap `HOME` (or another main button) to unlock |

---

## 3. Complete Synthesis & Menu Walkthrough

Every OLED screenshot below was captured directly from the **S1Vave V3.0** firmware engine (`FW VER 3.0`, 240×240 RGB565 upscaled 2×).

### 3.1 Performance & Filter (`HOME` 1/2 – 2/2)

| `HOME 1/2 · PERFORM` | `HOME 2/2 · FILTER` |
| :---: | :---: |
| ![PERFORM OLED snapshot](snapshots/oled-01-perform.png) | ![FILTER OLED snapshot](snapshots/oled-02-filter.png) |

**`HOME 1/2 · PERFORM`** gives immediate access to the four primary live tweaking controls:

| Knob | Parameter | CC | Range / Description |
| :---: | :--- | :---: | :--- |
| `K1` | `CUTOFF` | `74` | Master filter cutoff frequency (`8 Hz` – `20 kHz` calibrated curve) |
| `K2` | `RESO` | `71` | Filter resonance (`0–127`, reaches smooth self-oscillation) |
| `K3` | `ENV AMT` | `24` | Filter ADSR envelope modulation depth (`0–127`) |
| `K4` | `PORTA T` | `5` | Portamento glide time (`OFF` / `5 ms` – `5000 ms`) |

**`HOME 2/2 · FILTER`** puts the **7 selectable filter models** right under `HOME` instead of buried inside global settings:

| Knob | Parameter | CC | Range / Description |
| :---: | :--- | :---: | :--- |
| `K1` | `FLT COL` | `108` | Filter model selector (`0–6`, see table below) |
| `K2` | `FLT LFO` | `25` | LFO 1 modulation depth on cutoff (`0–127`) |
| `K3` | `KEY TRK` | `26` | 1V/oct chromatic keyboard tracking (`0–100%`) |
| `K4` | `ENV AMT` | `24` | Filter envelope depth (`0–127`, mirrored from `PERFORM`) |

#### The 7 Filter Models (`CC 108`)

| Value | Name | Character & Topology |
| :---: | :--- | :--- |
| `0` | **`S-1`** | Default clean 24 dB/oct cascaded SVF calibrated against the Roland S-1 hardware |
| `1` | **`WARM`** | Midnight Warm — soft-knee saturation and bass retention under high resonance |
| `2` | **`V-DRV`** | Driven resonant filter model with aggressive harmonic edge |
| `3` | **`V-SAT`** | Saturating analog stage model with thick midrange compression |
| `4` | **`BP 12`** | 12 dB/oct Band-Pass filter for nasal leads, vocal formants, and thin sweeps |
| `5` | **`HP 12`** | 12 dB/oct High-Pass filter for airy pads, risers, and bass thinning |
| `6` | **`SH101`** | Dedicated **IR3109-inspired SH-101 4-pole VCF** (`sh101_vcf.h`) with classic liquid resonance |

---

### 3.2 Oscillator Bank, OSC 2, Cross-Mod, DRAW & CHOP (`EDIT` 1/6 – 6/6)

| `EDIT 1/6 · OSC CORE` | `EDIT 2/6 · OSC 2` | `EDIT 3/6 · OSC MOD` |
| :---: | :---: | :---: |
| ![OSC CORE OLED](snapshots/oled-03-osc-core.png) | ![OSC 2 OLED](snapshots/oled-04-osc2.png) | ![OSC MOD OLED](snapshots/oled-05-osc-mod.png) |

| `EDIT 4/6 · SUB/NOISE` | `EDIT 5/6 · OSC DRAW` | `EDIT 6/6 · OSC CHOP` |
| :---: | :---: | :---: |
| ![SUB/NOISE OLED](snapshots/oled-06-sub-noise.png) | ![OSC DRAW OLED](snapshots/oled-07-osc-draw.png) | ![OSC CHOP OLED](snapshots/oled-08-osc-chop.png) |

**`EDIT 1/6 · OSC CORE`** — Classic SH-101 mixer & range:
- `K1` `RANGE` `[CC 14]`: `64'`, `32'`, `16'`, `8'`, `4'`, `2'`
- `K2` `SQR LVL` `[CC 19]`: Square / Pulse / OSC DRAW level (`0–127`)
- `K3` `SAW LVL` `[CC 20]`: PolyBLEP Sawtooth level (`0–127`)
- `K4` `SUB LVL` `[CC 21]`: Sub-oscillator level (`0–127`)

**`EDIT 2/6 · OSC 2`** — Second independent oscillator (default `O2 LVL = 0` for pure S-1 stock compatibility):
- `K1` `O2 WAVE` `[CC 33]`: `SAW`, `SQR`, `TRI`, `SINE`, **`MORPH`**
- `K2` `O2 SEMI` `[CC 34]`: Coarse tuning `-24st` to `+24st` (`24 = 0st`)
- `K3` `O2 DETN` `[CC 35]`: Fine detune `-50c` to `+50c` (`64 = 0c`)
- `K4` `O2 LVL` `[CC 36]`: OSC 2 mixer level (`0–127`)

**`EDIT 3/6 · OSC MOD`** — Dual-oscillator cross-modulation & **OSC 2 Morph Shape**:
- `K1` `SYNC` `[CC 37]`: Hard Sync (`OFF` / `ON`) — OSC 1 resets OSC 2 phase for ripping sync leads
- `K2` `FM DPTH` `[CC 39]`: Linear Cross-FM (`0–127`, OSC 1 modulates OSC 2 frequency; harsh analog clamp above `32`)
- `K3` `RINGMOD` `[CC 40]`: Ring Modulation (`0–127`, `OSC 1 × OSC 2` metallic sidebands)
- `K4` `O2 SHP` `[CC 109]`: **Continuous OSC 2 Morph Shape** (`0` = Sine → `32` = Triangle → `64` = Saw → `96` = Square → `127` = Narrow Pulse). Active when `O2 WAVE` is set to **`MORPH`** — and can also be automated or modulated by **LFO 2**!

> **Tip (Low-Frequency FM Beating):** When `FM DPTH` is high with slightly detuned oscillators, S1Vave's output **20 Hz DC-blocker** automatically strips sub-sonic rumble and DC thump while keeping audible bass (`> 30 Hz`) and the raw FM grit intact.

**`EDIT 4/6 · SUB/NOISE`**:
- `K1` `SUB TYP` `[CC 22]`: `-2o.A` (2-octaves down, 25% asymmetric growl), `-2oc` (2-octaves down, 50% square), `-1oc` (1-octave down, 50% square)
- `K2` `NOISE` `[CC 23]`: Noise generator level (`0–127`)
- `K3` `NOI MOD` `[CC 78]`: `PINK` (warm 12 dB/oct roll-off) or `WHITE` (flat spectrum)
- `K4` `FINE` `[CC 76]`: Master fine tune (`-64..+63`, `64 = center`)

**`EDIT 5/6 · OSC DRAW`** — 16-step custom wavetable generator (stored with every preset!):
- `K1` `DRAW SW` `[CC 107]`: `OFF`, `STEP` (raw stepped wave), `SLOPE` (linearly interpolated)
- `K2` `DRW MLT` `[CC 102]`: Frequency multiplier `1x` to `32x`
- `K3` `STEP`: Select step `1–16` (highlighted in orange on the live bar graph)
- `K4` `AMPL`: Step amplitude `-100%` to `+100%`

**`EDIT 6/6 · OSC CHOP`** — Harmonic comb slicing & per-oscillator 16-step mask (stored with every preset!):
- `K1` `OVRTONE` `[CC 103]`: `0–200` (`0` = dry, `100` = fundamental muted, `>100` = phase inverted harmonics)
- `K2` `COMB` `[CC 104]`: Comb repetition frequency `1x` to `32x`
- `K3` `TARGET`: Select waveform to chop (`SQUARE`, `SAW`, `SUB`, `NOISE`)
- `K4` `MASK`: Step through mask presets (`ALL ON`, `ODD`, `EVEN`, `0x1111`, `0x8888`, `OFF`); custom 16-bit bitmasks can be drawn per waveform in the Editor/VST.

---

### 3.3 Envelope & PWM (`ENV` 1/2 – 2/2)

| `ENV 1/2 · ENVELOPE` | `ENV 2/2 · ENV / PWM` |
| :---: | :---: |
| ![ENVELOPE OLED](snapshots/oled-09-env-adsr.png) | ![ENV / PWM OLED](snapshots/oled-10-env-pwm.png) |

**`ENV 1/2 · ENVELOPE`** — Hardware-calibrated exponential RC ADSR:
- `K1` `ATTACK` `[CC 73]`: `1.5 ms` – `2.78 s`
- `K2` `DECAY` `[CC 75]`: `20 ms` – `6.5 s`
- `K3` `SUSTAIN` `[CC 30]`: `0–127`
- `K4` `RELEASE` `[CC 72]`: `10 ms` – `5.75 s`

**`ENV 2/2 · ENV / PWM`**:
- `K1` `ENV TRG` `[CC 29]`: `LFO` (re-triggers cyclically from LFO 1), `GATE` (single trigger on first key), `G+TRG` (re-triggers on legato notes)
- `K2` `AMP MOD` `[CC 28]`: `GATE` (organ-style instant on/off) or `ENV` (shaped by ADSR)
- `K3` `PWM SRC` `[CC 16]`: `ENV`, `MAN` (manual pulse width), `LFO`
- `K4` `PW/DUTY` `[CC 15]`: Pulse width in `MAN` mode (~50% square down to ~5% needle pulse), or modulation depth in `ENV`/`LFO` mode

---

### 3.4 Dual LFO Modulation (`LFO` 1/3 – 3/3)

| `LFO 1/3 · LFO` | `LFO 2/3 · LFO MOD` | `LFO 3/3 · LFO 2` |
| :---: | :---: | :---: |
| ![LFO OLED](snapshots/oled-11-lfo.png) | ![LFO MOD OLED](snapshots/oled-12-lfo-mod.png) | ![LFO 2 OLED](snapshots/oled-13-lfo2.png) |

**`LFO 1/3 · LFO`** — Primary modulation generator:
- `K1` `RATE` `[CC 3]`: `0.30 Hz – 35.76 Hz` (Normal), `~2.75×` faster (audio-rate **`FAST`**), or **31 tempo-synced divisions** (`8_1` to `1/128`)
- `K2` `WAVE` `[CC 12]`: `SAW`, `IN.SAW`, `TRI`, `SQR`, `RND` (S&H), `NOISE`
- `K3` `SYNC` `[CC 106]`: `OFF` / `ON` (locks LFO 1 to internal/MIDI clock)
- `K4` `FAST/N` `[CC 79]`: `OFF` (Normal) / `ON` (Fast audio-rate mode)

**`LFO 2/3 · LFO MOD`** — LFO 1 routing & LFO 2 polarity:
- `K1` `PITCH` `[CC 13]`: Vibrato depth on oscillator pitch (`0–127`)
- `K2` `FLT LFO` `[CC 25]`: LFO 1 filter cutoff depth (`0–127`)
- `K3` `L2 POL` `[CC 56]`: **LFO 2 Polarity** — **`BIP`** (bipolar `-amt .. +amt`) or **`UNI`** (unipolar `0 .. +amt`)
- `K4` `KEY TRG` `[CC 105]`: `OFF` (free-running) / `ON` (resets LFO 1 phase on note-on)

**`LFO 3/3 · LFO 2`** — Dedicated secondary modulation LFO with 16 routable targets:
- `K1` `L2 RTE` `[CC 58]`: Free-running rate (`0.30 Hz – 35.76 Hz`)
- `K2` `L2 WAV` `[CC 57]`: `SAW`, `IN.SAW`, `TRI`, `SQR`, `RND` (S&H), `NOISE`
- `K3` `L2 TGT` `[CC 54]`: Target destination (`0` = `OFF`, `1–16` below)
- `K4` `L2 AMT` `[CC 55]`: Modulation depth (`0–100`)

#### All 16 LFO 2 Targets (`CC 54`)

| ID | OLED Label | Destination & Modulation Range |
| :---: | :--- | :--- |
| `0` | `OFF` | Disabled |
| `1` | `FX AMT` | Adv FX Slot amount (`REDUCE` / `DIST`) |
| `2` | `FX MIX` | Adv FX Slot dry/wet mix |
| `3` | `CUTOFF` | Filter cutoff (`±4 octaves` bipolar / `0..+4 oct` unipolar) |
| `4` | `RESO` | Filter resonance (`±127`) |
| `5` | `PHR MX` | Phaser dry/wet mix |
| `6` | `DLY LV` | Delay wet level |
| `7` | `REV LV` | Reverb wet level |
| `8` | `PITCH` | Master pitch (OSC 1 + OSC 2, `±2.34 st`) |
| `9` | `O2 PTC` | OSC 2 pitch only (`±12 st` / ±1 octave) |
| `10` | `O2 LVL` | OSC 2 mixer level |
| `11` | `OSC FM` | Cross-FM depth |
| `12` | `RING` | Ring modulation level |
| `13` | `PWM` | Pulse width modulation |
| `14` | `AMP` | Amplitude / tremolo |
| `15` | `PHR FQ` | Phaser sweep centre frequency |
| `16` | `O2 SHP` | **OSC 2 Morph Shape** (smoothly animates Sine ↔ Tri ↔ Saw ↔ Square ↔ Pulse!) |

---

### 3.5 Time & Space Effects (`FX` 1/3 – 3/3)

| `FX 2/3 · DELAY` | `FX 3/3 · REVERB` |
| :---: | :---: |
| ![DELAY OLED](snapshots/oled-14-fx-delay.png) | ![REVERB OLED](snapshots/oled-15-fx-reverb.png) |

**`FX 1/3 · FX MIX`** (Quick Overview): `K1` `CHORUS` `[CC 93]`, `K2` `DLY LVL` `[CC 92]`, `K3` `REV LVL` `[CC 91]`, `K4` `DLY TIM` `[CC 90]`.

**`FX 2/3 · DELAY`** — Stereo tape-slewing & ping-pong delay (up to `743 ms` per channel):
- `K1` `DLY LVL` `[CC 92]`: Wet mix (`0–127`)
- `K2` `DLY TIM` `[CC 90]`: Free delay time or **16 tempo-synced note divisions** (`1/128`, `64T`, `128D`, `1/64`, `32T`, `64D`, `1/32`, `16T`, `32D`, `1/16`, `8T`, `16D`, `1/8`, `4T`, `8D`, `1/4`)
- `K3` `DLY FB`: Feedback amount (`0–127`)
- `K4` `DLY MOD`: `FREE`, `SYNC`, `PP FRE` (ping-pong free), `PP SYN` (ping-pong synced)

**`FX 3/3 · REVERB`** — High-density Dattorro figure-of-8 plate reverberator:
- `K1` `REV LVL` `[CC 91]`: Wet mix (`0–127`)
- `K2` `REV TIM` `[CC 89]`: Decay time (`0–127`)
- `K3` `REV TYP`: `AMB`, `ROOM`, `HALL 1`, `HALL 2`, `PLATE`, `SPRING`, `MOD`
- `K4` `PRE-DLY`: `0–100 ms` free, or values `101–108` tempo-synced (`1/64`, `1/32`, `1/16T`, `1/16`, `1/8T`, `1/8`, `1/8D`, `1/4`)

**Stereo Chorus (`CC 93`)** — 4 Hermite-interpolated models: `OFF`, `TYPE 1` (~0.5 Hz gentle), `TYPE 2` (~1.2 Hz lush), `TYPE 3` (~4.0 Hz rotary/fast), `TYPE 4` (~0.3 Hz wide deep).

---

### 3.6 Advanced Stereo, Drive/Reducer & Phaser (`SEL` 1/3 – 3/3)

| `SEL 1/3 · STEREO` | `SEL 2/3 · ADV SLOT` | `SEL 3/3 · PHASER` |
| :---: | :---: | :---: |
| ![STEREO OLED](snapshots/oled-16-sel-stereo.png) | ![ADV SLOT OLED](snapshots/oled-17-sel-adv-slot.png) | ![PHASER OLED](snapshots/oled-18-sel-phaser.png) |

**`SEL 1/3 · STEREO`** — Stereo voice panning & extra unison spread:
- `K1` `SPREAD` `[CC 41]`: Stereo width (`0` = mono, `100` = wide voice spread across L/R)
- `K2` `DETUNE` `[CC 42]`: Extra analog unison detune (`0–50 cents` on top of stock S-1 unison)

**`SEL 2/3 · ADV SLOT`** — Shared lo-fi / drive effect slot:
- `K1` `FX MODE` `[CC 45]`: **`REDUCE`** (sample-rate / bit reducer) or **`DIST`** (waveshaping distortion)
- `K2` `FX AMT` `[CC 46]`: Effect intensity (`0` = bypass, `100` = max)
- `K3` `FX MIX` `[CC 47]`: Dry/wet blend (`0–100`)

**`SEL 3/3 · PHASER`** — 2/4/6/8-stage stereo all-pass phaser with classic voicings:
- `K1` `PHR TYP` `[CC 53]`: Preset voicing (`CUST`, `P-45`, `P-90`, `STONE`, `P-100`, `BI-PH`, `VIRS`, `DEEP`)
- `K2` `PHR MIX` `[CC 43]`: Wet mix (`0` = off, `100` = full sweep)
- `K3` `PHR SPD` `[CC 44]`: LFO sweep rate (`0–127`, ~`0.18 Hz – 6.1 Hz`)
- `K4` `PHR MOD` `[CC 48]`: Sweep width / depth (`0–100`)

#### All 8 Phaser Voicings (`CC 53`)

| ID | Name | Stages | Feedback | Spread | Centre Freq | Character |
| :---: | :--- | :---: | :---: | :---: | :---: | :--- |
| `0` | **`CUST`** | Raw | Raw | Raw | Raw | Uses live MIDI/VST params `PHR STG` (`CC 52`), `PHR FB` (`CC 49`), `PHR FRQ` (`CC 50`), `PHR SPR` (`CC 51`) |
| `1` | **`P-45`** | 2 | 15% | 12% | 52% | Gentle 2-stage swirl (Phase 45 style) |
| `2` | **`P-90`** | 4 | 35% | 22% | 50% | Classic 4-stage swoosh (Phase 90 style) |
| `3` | **`STONE`** | 6 | 25% | 35% | 55% | Wide 6-stage vocal sweep (Small Stone style) |
| `4` | **`P-100`** | 4 | 30% | 45% | 45% | Deep 4-stage vintage sweep |
| `5` | **`BI-PH`** | 8 | 20% | 65% | 42% | Spaced 8-stage stereo shimmer (Bi-Phase style) |
| `6` | **`VIRS`** | 8 | 60% | 40% | 50% | Resonant 8-stage lush synth phaser |
| `7` | **`DEEP`** | 8 | 85% | 22% | 38% | High-feedback jet flanger-style phaser |

---

### 3.7 Voice, Chord Memory, Global & System (`GLO` 1/4 – 4/4)

| `GLO 1/4 · VOICE` | `GLO 2/4 · CHORD` |
| :---: | :---: |
| ![VOICE OLED](snapshots/oled-19-glo-voice.png) | ![CHORD OLED](snapshots/oled-20-glo-chord.png) |

| `GLO 3/4 · GLOBAL` | `GLO 4/4 · SYSTEM` |
| :---: | :---: |
| ![GLOBAL OLED](snapshots/oled-21-glo-global.png) | ![SYSTEM OLED](snapshots/oled-22-glo-system.png) |

**`GLO 1/4 · VOICE`**:
- `K1` `VOICING` `[CC 80]`: `MONO`, `UNISON`, `POLY` (up to 8 voices), `CHORD`
- `K2` `PORTA M` `[CC 31]`: `OFF`, `ON` (always glide), `AUTO` (legato only)
- `K3` `TRANSP` `[CC 77]`: Key transpose `-60..+60 st` (`64 = 0`)
- `K4` `VOLUME` `[CC 7]`: Master digital patch volume (`0–127`)

**`GLO 2/4 · CHORD`** — Standalone 4-voice chord memory editing right on hardware:
- `K1` `VOICING` `[CC 80]`: Switch directly into `CHORD` mode
- `K2` `VOICE 2` `[CC 81 / 85]`: `OFF` or `-12..+12 ST`
- `K3` `VOICE 3` `[CC 82 / 86]`: `OFF` or `-12..+12 ST`
- `K4` `VOICE 4` `[CC 83 / 87]`: `OFF` or `-12..+12 ST`

**`GLO 3/4 · GLOBAL`** (displays live UI render time `CPU XXus` in banner):
- `K1` `TEMPO`: Internal clock `40–240 BPM` (also instant via **`GLO + SELECT`** from any page!)
- `K2` `CLICK`: Metronome mode (`OFF`, `REC`, `ON`, `COUNT`)
- `K3` `MIDI CH`: `OMNI` or channels `1–16`
- `K4` `HQ MODE`: **`HQ`** (full 44.1 kHz reverb & phaser) vs **`ECO`** (half-rate 22.05 kHz reverb & phaser for maximum headroom on heavy 8-voice patches)

**`GLO 4/4 · SYSTEM`** (displays live battery voltage & raw ADC reading in banner):
- `K1` `BT MIDI`: Toggle Bluetooth LE MIDI receiver (`OFF` / `ADV...` / `LINKED`)
- `K2` `POLY LIM`: Hard voice limit **`4–8`** voices (useful for keeping CPU ultra-cool on complex stacked patches)
- `K3` `USB AUD`: Read-only status card (`IN+OUT` / `IDLE`)
- `K4` `FW VER`: Read-only firmware version card (`3.0`)

---

## 4. Arpeggiator & Dual-Track 64-Step Sequencer

| `ARP 1/2 · ARPEGGIO` | `SEQ · DUAL-TRACK VIEW` |
| :---: | :---: |
| ![ARPEGGIO OLED](snapshots/oled-23-arp.png) | ![SEQ OLED](snapshots/oled-24-seq.png) |

### Arpeggiator (`ARP` 1/2 – 2/2)
- **`ARP 1/2`**: `K1` `ARP SW` (`ON`/`OFF`), `K2` `HOLD` (latch), `K3` `TYPE` (`UP`, `DOWN`, `UP.DW`, `UP.2`, `DW.2`, `U.D.2`, `RAND`, `RND.2`), `K4` `RATE` (`1/4`, `1/8`, `1/16`, `1/32`, `8T`, `16T`, `32T`).
- **`ARP 2/2 · ARP CONFIG`**: `K1` `NOTE PRI` (`LAST` / `LOW`).
- **Quick Latch**: Hold the **`ARP`** button for **450 ms** from any page to toggle `HOLD` latch mode.

### Dual-Track 64-Step Sequencer (`SEQ`)
- **2 Polyphonic Tracks (A & B)**: Switch instantly with the **`ALGORITHM`** encoder. Track B can share Track A's sound (`= A`) or load its own independent program slot (`001–128`) by turning `PRESETS` while Track B is selected.
- **5 Sequencer Views**: Turn **`SELECT`** inside `SEQ` to switch views (Tracks Overview, Step Grid, Notes/Velocity, Motion, Pattern Config).
- **Per-Step Parameters**: Up to 64 steps per track (4 bars × 16 steps), independent track length/division (`1/4`, `1/8`, `1/16`, `1/32`, `1/8T`, `1/16T`), swing, velocity, gate/tie, ratchet (`1–4`), and probability (`0–100%`).
- **8 Flash Pattern Slots**: Select with `PRESETS` inside `SEQ` or `Hold SAVE + white keys 1–8`.
- **Undo / Redo**: `Hold EDIT + OCT-` (Undo) / `OCT+` (Redo).
- **Pattern Sync & Export**: Pull/push patterns with **`GRAB SEQ` / `SEND SEQ`**, save/load `.s1seq` files, or export multi-track Standard MIDI Files (`.mid`) from the VIBE FM / Web Editor.

---

## 5. Managing Presets & Sound Banks (128 Slots, .fxp / .fxb & Hardware Sync)

S1Vave V3.0 expands storage from 99 to **128 unified presets** arranged as **8 Banks × 16 Slots** (`001–128`):

| Slots | Bank Range | Default Contents | Default Names |
| :---: | :---: | :--- | :--- |
| **`001 – 095`** | Bank `1-01` – `6-15` | Pre-loaded V3.0 Factory Bank (`s1vave_bank-25-12-2026.fxb`) | `PTN 1-01` .. `PTN 6-15` |
| **`096 – 128`** | Bank `6-16` – `8-16` | Empty User Slots ready for your patches | `INIT` (auto-becomes `PTN B-SS` on save!) |

### Hardware Bank Workflow (FM-1 & SMK-37)
- **Browse Presets**: Turn **`PRESETS`** to step through `001–128`. Hold **`OCT-` or `OCT+` while turning `PRESETS`** to jump **±16 slots (one full bank)**.
- **Track B Independent Sound**: Press `ALGORITHM` to switch to Track B, then turn **`PRESETS`** to assign a separate program slot to Track B.
- **Save & Overwrite**: **Tap `SAVE` twice** to commit the active patch (including `OSC DRAW` and `OSC CHOP` wave tables) to flash. While `SAVE` is armed, turn **`PRESETS`** (or `OCT± + PRESETS`) to select any destination slot `001–128`.
- **Auto-Naming**: Unsaved user slots display `INIT`. The moment you save a patch (or edit it without a custom name), S1Vave automatically stamps **`PTN B-SS`** (e.g. slot `096` → `PTN 6-16`, slot `128` → `PTN 8-16`). Custom names are always preserved!
- **Stale-Name Repair**: Migrated/cached factory slots (`065–095`) that previously held `"INIT"` or `"PTN 1-01"` automatically display their true `PTN 5-01..6-15` name.

> **Backup-first rule:** Before sending any full 128-slot bank to your hardware, always pull a backup first with **`GRAB 128`** (Native JUCE plugin) or **`GRAB ALL`** (VIBE FM editor) and save it as a dated `.fxb` file.

### Native JUCE Plugin (VST3 / AU / Standalone)
- **Single Patches (`.fxp`) & Full Banks (`.fxb`)**: Click **`LOAD`** or **`SAVE`** in the preset bar to import/export individual `.fxp` patches or full 128-slot `.fxb` banks. Both **V3.0 (128-slot)** and legacy **V2.0 (99-slot)** `.fxb` banks load automatically.
- **Single-Slot Hardware Sync**: Use **`GRAB`** to pull the active hardware preset into the plugin, or **`SEND`** to push the plugin patch to the active hardware slot over USB-MIDI SysEx.
- **Full-Bank Hardware Sync**: Use **`GRAB 128`** to back up all 128 slots from hardware into the plugin, or **`SEND 128`** to write all 128 slots back to hardware. **`SEND 128`** always displays a confirmation dialog defaulting to **Cancel** before overwriting your unit.

### VIBE FM Plugin (`s1vave.zip`)
- Stores patches, banks, and sequencer backups inside **`Music/VIBE FM/s1vave/`**.
- Supports **`.fxp`** (single patch), **`.fxb`** (99- or 128-slot bank), **`.s1seq`** (dual-track sequence backup), and **`.mid`** (multi-track Standard MIDI export).
- Use **`GRAB` / `SEND`** for single patches, **`SEND ALL`** for full 128-slot transfers (with a **`Cancel`-default overwrite warning modal**), and **`GRAB SEQ` / `SEND SEQ`** for Tracks A & B pattern sync.

### WebMIDI Patch Editor
- Self-host the open-source editor from `web/editor/`, or connect your FM-1 or SMK-37 in Chrome, Edge, or Brave using the optional external mirror at [andrewgg.one/s1vave/editor/](https://andrewgg.one/s1vave/editor/) *(separate closed-source website, not part of this open-source project or GPL-3.0 license)* to tweak all V3.0 parameters live.
- Unsaved edits use the **`0xFF` live-patch SysEx sentinel**, so auditioning sounds never overwrites slot **`#128`** (`index 127 / 0x7F`).
- On the FM-1 hardware, **hold `GLO` and press `D5`** to dump the active preset's SysEx and CC snapshot straight into the editor.

### Baking a Custom Factory Bank into Firmware
To compile your own 99- or 128-slot `.fxb` sound bank directly into a custom S1Vave firmware build:
```bash
python3 tools/gen_patches_from_fxb.py path/to/your_bank.fxb
```

### Flash Storage Architecture & V2.0 → V3.0 Migration
- **Unified Flash-on-Demand Banks**: Each bank of 16 unified presets (96-byte patch + 42-byte `OSC DRAW` & `OSC CHOP` wave payload = 2,184 bytes) lives in a single 4 KiB flash sector (`0x000A0000` on FM-1, `0x000B0000` on SMK-37). This eliminates split-sector desync and **frees 11,328 bytes of MCU RAM**!
- **One-Shot Safe Migration**: Upgrading from V2.0 (99-slot layout) automatically migrates your saved patches and DRAW/CHOP data on first boot.
- **Backward Compatibility**: Legacy `0x7F` live FXPs and `99`-slot `.fxb` banks remain 100% readable in both the Native JUCE plugin and VIBE FM editor.

---

## 6. M-VAVE SMK-37 Series Hardware Guide

S1Vave V3.0 runs natively on the **M-VAVE SMK-37 Pro**, **SMK-37 Elite**, **MKE-P37**, and **Donner Starrykey 37 Play**:

| Hardware Model | Package File | USB Identity |
| :--- | :--- | :--- |
| **SMK-37 Pro / Starrykey 37 Play** | `s1vave-smk37.fwsc` | `SMK-37 Pro_95XX` |
| **SMK-37 Elite** | `s1vave-smk37-elite.fwsc` | `SMK-37 Elite_95XX` |
| **MKE-P37** | `s1vave-smk37-mke.fwsc` | `MKE-P37_95XX` |

### SMK-37 Control Highlights
- **37 Velocity Keys**: Full velocity dynamics (`C3..C6`).
- **16 Velocity Pads**: Direct 16-step sequencer entry, hold-to-edit step parameters, live velocity pad recording.
- **4 Faders (Bank A / B)**: Bank A = Cutoff, Reso, Env Depth, Release; Bank B = Chorus, Delay, Reverb, Master Volume (with smooth soft-takeover).
- **Pitch & Mod Wheels**: ±2 st Pitch Bend and LFO Vibrato (`CC 1`).
- **Encoders**: `K1` Master Vol, `K2` Tempo, `K3` Track A/B, `K4` Presets; `K5–K8` map to on-screen page knobs 1–4.
- **`KNOB BANK` (Hold)**: Opens the live hardware diagnostics screen (ADC values, wheels, faders, battery, JEDEC flash ID, `TRIM OK`).
- **Factory Calibration Protection**: Sector `0xC1000` (unique unit velocity/wheel calibration) is **strictly read-only** — S1Vave never overwrites it, and you can restore stock firmware at any time with M-UPGRADE.

---

## 7. Software Ecosystem: Native Plugin, VIBE FM, Web Editor & Simulator

![S1Vave V3.0 Custom Editor UI showing Dual-Oscillator, 7 Filter Models, LFO 1 & 2, Phaser, Adv FX, and 128-Preset Controls](snapshots/ui-editor-v3.png)

### A. Native JUCE Plugin (Recommended for Windows, macOS & Linux)
Self-contained native **VST3 / AU / Standalone** plugin compiled directly from the S1Vave V3.0 C DSP engine — zero WebView2, zero Wasmtime overhead, full variable-buffer stability in FL Studio, Ableton Live, Logic Pro, Reaper, Cubase, and Bitwig.
- **Platforms**: Windows x64 (`VST3`, `Standalone`), **macOS Universal (`arm64 + x86_64`, macOS 11+)** (`VST3`, `AU`, `Standalone`), Linux x64 (`VST3`, `Standalone`).
- **Exclusive Top-Bar Multi-Engine Unison**: Stack **`1x` / `2x` / `3x` / `4x`** full independent S1Vave engines per voice with dedicated **Detune (`DET`)**, **Stereo Spread (`SPR`)**, and **Free-Phase** controls.
- **Full 128-Preset Manager**: Direct `.fxp`/`.fxb` import/export (accepting both 99- and 128-slot banks), **`GRAB` / `SEND`** single patch, and **`GRAB 128` / `SEND 128`** full-bank hardware sync (with overwrite warning).
- **Interactive Editors**: Live Filter/Env/LFO curve plots, drawable 16-step `OSC DRAW` canvas, `OSC CHOP` step mask toggles, dual-track sequencer panel, and virtual keyboard.

### B. VIBE FM Plugin (`s1vave.zip` / `s1vave.wasm`)
Built against **VIBE FM SDK 31** (`Protokoll 7`, **Two-Flow `VIBE_PARALLEL_AUDIO`**, passes `vibe-check.mjs` Stage 1 with `1.0%` mean CPU):
- Runs inside the VIBE FM desktop plugin and VIBE FM hardware.
- Includes the full V3.0 custom `.editor` webview with 128 presets, Phaser deep controls (`PHR STG`, `PHR FB`, `PHR FRQ`, `PHR SPR`), `.fxp`/`.fxb`/`.s1seq`/`.mid` import/export, and the `Cancel`-default **`SEND ALL`** overwrite warning modal.
- **Installation**: Drop `s1vave.zip` directly onto the VIBE FM window (macOS/Linux/Windows) or copy to `%APPDATA%\VIBE FM\Firmware\`.

> **Note for FL Studio Windows users:** If you see crashes after unloading/reloading `VIBE FM VST.vst3` (`BEX64 0xc0000005` in `VIBE FM VST.vst3_unloaded + 0x8f020`), that is a known host-side Wasmtime Vectored Exception Handler unload issue in `VIBE FM VST.vst3` (reported upstream). Use the **Native JUCE `S1Vave.vst3`** on Windows/macOS/Linux for rock-solid zero-crash sessions!

### C. Web MIDI Hardware Editor & WebAssembly Browser Simulator
- **Web MIDI Editor** (`/s1vave/editor/`): Control every parameter of a connected M-VAVE FM-1 or SMK-37 directly in Chrome, Edge, or Brave with real-time USB audio scope/spectrum monitoring and SysEx patch backup.
- **Browser Simulator** (`/s1vave/sim/`): Runs the exact firmware C code compiled to WebAssembly (`docs/sim/s1vave.wasm`) with Asyncify — every OLED pixel, LED, encoder, and sample matches physical hardware 1:1.

---

## 8. Flashing, Backup, Rescue & Troubleshooting

### Option 1: Browser WebMIDI Flasher (Easiest)
Open your S1Vave site flasher page in **Chrome**, **Edge**, or **Brave**, connect the FM-1 / SMK-37 via a USB data cable, select your MIDI ports, and click **Flash**.

### Option 2: Python CLI Installer
```bash
# M-VAVE FM-1:
python tools/fm1_install.py s1vave.fwsc --yes

# M-VAVE SMK-37 Pro / Elite / MKE-P37:
python tools/fm1_install.py s1vave-smk37.fwsc --yes
```

### USB Rescue Mode (Built Into S1Vave)
If a firmware update is interrupted or you want to force bootloader mode:
1. Power the unit **OFF**.
2. Hold **`OCT-`** while switching power **ON**.
3. The unit boots straight into the USB update loader without starting the audio engine. Re-run the installer cleanly.

### Soft-Bricked FM-1 (`WL82 UBOOT1.00`)
If your FM-1 screen stays black but enumerates as a USB disk named `WL82 UBOOT1.00` (`VID_4C4A PID_8057`), use **[MvaveFM1Unbricker](https://github.com/Quixotic7/MvaveFM1Unbricker)** (`fm1_unbrick.py`) to take a double-read full flash backup and restore safely.

> **Optional `m-bootloader 3.1` OTA Allow-List (FM-1 Only):** S1Vave V3.0's OTA updater (`ota.c`) includes a strict CRC16-pinned allow-list for `fm1-uboot-3.1.fwsc` (MIT by Julius Vitkauskas, supporting both Puya `0x856014` and UC25 `0xB36014` flash chips). It is completely optional and **FM-1 only** — the SMK-37 build rejects bootloader updates so factory SMK-37 boot sectors remain protected.

### Quick Troubleshooting
- **Unit won't enter normal mode / MIDI not detected**: Always use a verified USB **data** cable (not charge-only), plugged directly into the PC (no unpowered hub).
- **Bluetooth MIDI not pairing**: On `GLO 4/4 SYSTEM`, verify `BT MIDI` shows **`ADV...`**, then connect **inside your DAW/MIDI app** (e.g. Audio MIDI Setup on macOS or a BLE-MIDI host app on iOS/Android) rather than the OS Bluetooth audio pairing screen.
- **No sound / clipped output**: Check hardware `VOL` pot, `GLO 1/4` `VOLUME` (`CC 7`), and verify `CUTOFF` (`K1`) isn't fully closed on a low-envelope patch.

---

## 9. Complete V3.0 MIDI CC & SysEx Reference

All **87 parameters** in `obv_params.h`, verified directly against the V3.0 firmware source:

### Oscillators & Wave Shaping
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `14` | `P_RANGE` | `RANGE` | `0–5` | `0=64'`, `1=32'`, `2=16'`, `3=8'`, `4=4'`, `5=2'` |
| `15` | `P_PWM_DEPTH` | `PW/DUTY` | `0–127` | Manual pulse width or ENV/LFO PWM depth |
| `16` | `P_PWM_SRC` | `PWM SRC` | `0–2` | `0=ENV`, `1=MAN`, `2=LFO` |
| `19` | `P_PULSE_LVL` | `SQR LVL` | `0–127` | Square / Pulse / OSC DRAW level |
| `20` | `P_SAW_LVL` | `SAW LVL` | `0–127` | Sawtooth level |
| `21` | `P_SUB_LVL` | `SUB LVL` | `0–127` | Sub-oscillator level |
| `22` | `P_SUB_TYPE` | `SUB TYP` | `0–2` | `0=-2o.A`, `1=-2oc`, `2=-1oc` |
| `23` | `P_NOISE_LVL` | `NOISE` | `0–127` | Noise generator level |
| `76` | `P_FINE_TUNE` | `FINE` | `0–127` | Fine tune (`64 = center`) |
| `78` | `P_NOISE_MODE` | `NOI MOD` | `0–1` | `0=PINK`, `1=WHITE` |
| `102` | `P_DRAW_MULT` | `DRW MLT` | `0–31` | OSC DRAW multiplier (`1x–32x`) |
| `103` | `P_CHOP_OVTN` | `OVRTONE` | `0–200` | OSC CHOP overtone (`>100` phase inverted) |
| `104` | `P_CHOP_COMB` | `COMB` | `0–31` | OSC CHOP comb repetitions (`1x–32x`) |
| `107` | `P_DRAW_SW` | `DRAW SW` | `0–2` | `0=OFF`, `1=STEP`, `2=SLOPE` |

### Dual-Oscillator (OSC 2 & Cross-Modulation)
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `33` | `P_OSC2_WAVE` | `O2 WAVE` | `0–4` | `0=SAW`, `1=SQR`, `2=TRI`, `3=SINE`, `4=MORPH` |
| `34` | `P_OSC2_SEMI` | `O2 SEMI` | `0–48` | `-24..+24 st` (`24 = 0`) |
| `35` | `P_OSC2_DETUNE` | `O2 DETN` | `0–127` | `-50..+50 cents` (`64 = 0`) |
| `36` | `P_OSC2_LVL` | `O2 LVL` | `0–127` | OSC 2 mixer level (`0 = OFF`) |
| `37` | `P_OSC_SYNC` | `SYNC` | `0–1` | Hard Sync OSC 1 → OSC 2 |
| `39` | `P_OSC_FM` | `FM DPTH` | `0–127` | Linear Cross-FM depth |
| `40` | `P_RING_LVL` | `RINGMOD` | `0–127` | Ring Modulation level |
| `109` | `P_OSC2_SHAPE` | `O2 SHP` | `0–127` | Continuous Morph shape (`0=Sin, 32=Tri, 64=Saw, 96=Sqr, 127=Pulse`) |

### Filter & Envelope
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `24` | `P_FENV_AMT` | `ENV AMT` | `0–127` | Filter envelope depth |
| `25` | `P_FLFO_AMT` | `FLT LFO` | `0–127` | LFO 1 filter cutoff depth |
| `26` | `P_KEYTRK` | `KEY TRK` | `0–127` | Filter 1V/oct keyboard tracking |
| `27` | `P_FLT_BEND` | `FLT BND` | `0–24` | Filter pitch-bend sensitivity (semitones) |
| `28` | `P_AMP_MODE` | `AMP MOD` | `0–1` | `0=GATE`, `1=ENV` |
| `29` | `P_ENV_TRG` | `ENV TRG` | `0–2` | `0=LFO`, `1=GATE`, `2=G+TRG` |
| `30` | `P_SUSTAIN` | `SUSTAIN` | `0–127` | Envelope sustain level |
| `71` | `P_RESO` | `RESO` | `0–127` | Filter resonance |
| `72` | `P_RELEASE` | `RELEASE` | `0–127` | Envelope release time |
| `73` | `P_ATTACK` | `ATTACK` | `0–127` | Envelope attack time |
| `74` | `P_CUTOFF` | `CUTOFF` | `0–127` | Filter cutoff frequency |
| `75` | `P_DECAY` | `DECAY` | `0–127` | Envelope decay time |
| `108` | `P_FLT_COLOR` | `FLT COL` | `0–6` | `0=S-1, 1=WARM, 2=V-DRV, 3=V-SAT, 4=BP 12, 5=HP 12, 6=SH101` |
| `110` | `P_WARMTH` | `WARMTH` | `0–127` | Reserved analog warmth / bass retention slot |

### LFO 1 & LFO 2
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `1` | Mod Wheel | — | `0–127` | Live vibrato depth |
| `3` | `P_LFO_RATE` | `RATE` | `0–127` | LFO 1 speed or 31 synced divisions |
| `12` | `P_LFO_WAVE` | `WAVE` | `0–5` | `0=SAW, 1=IN.SAW, 2=TRI, 3=SQR, 4=RND, 5=NOISE` |
| `13` | `P_LFO_PITCH` | `PITCH` | `0–127` | LFO 1 pitch vibrato depth |
| `17` | `P_MOD_DEPTH` | `MOD DPT` | `0–127` | General LFO mod depth |
| `18` | `P_OSC_BEND` | `OSC BND` | `0–24` | Pitch bend range (semitones) |
| `54` | `P_MOD2_TGT` | `L2 TGT` | `0–16` | LFO 2 target (see [16-target table](#all-16-lfo-2-targets-cc-54)) |
| `55` | `P_MOD2_AMT` | `L2 AMT` | `0–100` | LFO 2 modulation depth |
| `56` | `P_MOD2_POL` | `L2 POL` | `0–1` | `0=BIP` (`±amt`), `1=UNI` (`0..+amt`) |
| `57` | `P_MOD2_WAVE` | `L2 WAV` | `0–5` | `0=SAW, 1=IN.SAW, 2=TRI, 3=SQR, 4=RND, 5=NOISE` |
| `58` | `P_MOD2_RATE` | `L2 RTE` | `0–127` | LFO 2 rate |
| `79` | `P_LFO_MODE` | `FAST/N` | `0–1` | `0=NORMAL`, `1=FAST` (audio-rate) |
| `105` | `P_LFO_TRIG` | `KEY TRG` | `0–1` | `0=OFF`, `1=ON` (phase reset on note-on) |
| `106` | `P_LFO_SYNC` | `SYNC` | `0–1` | `0=OFF`, `1=ON` (tempo sync) |

### Stereo, Advanced FX, Phaser, Delay, Reverb & Chorus
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `41` | `P_SPREAD` | `SPREAD` | `0–100` | Stereo voice width |
| `42` | `P_DETUNE` | `DETUNE` | `0–50` | Extra stereo unison detune (cents) |
| `43` | `P_PHASER_MIX` | `PHR MIX` | `0–100` | Phaser dry/wet mix |
| `44` | `P_PHASER_RATE` | `PHR SPD` | `0–127` | Phaser LFO rate (`~0.18–6.1 Hz`) |
| `45` | `P_FX_MODE` | `FX MODE` | `0–1` | `0=REDUCE`, `1=DIST` |
| `46` | `P_FX_AMT` | `FX AMT` | `0–100` | Shared FX slot amount |
| `47` | `P_FX_MIX` | `FX MIX` | `0–100` | Shared FX slot dry/wet |
| `48` | `P_PHASER_MOD` | `PHR MOD` | `0–100` | Phaser sweep depth |
| `49` | `P_PHASER_FB` | `PHR FB` | `0–100` | Phaser feedback (`CUST` mode) |
| `50` | `P_PHASER_FREQ` | `PHR FRQ` | `0–100` | Phaser centre frequency (`CUST` mode) |
| `51` | `P_PHASER_SPREAD` | `PHR SPR` | `0–100` | Phaser notch spacing (`CUST` mode) |
| `52` | `P_PHASER_STAGE` | `PHR STG` | `0–3` | `0=2`, `1=4`, `2=6`, `3=8` stages (`CUST` mode) |
| `53` | `P_PHASER_TYPE` | `PHR TYP` | `0–7` | `0=CUST, 1=P-45, 2=P-90, 3=STONE, 4=P-100, 5=BI-PH, 6=VIRS, 7=DEEP` |
| `89` | `P_REV_TIME` | `REV TIM` | `0–127` | Reverb decay length |
| `90` | `P_DLY_TIME` | `DLY TIM` | `0–127` | Delay time / 16 synced divisions |
| `91` | `P_REV_LVL` | `REV LVL` | `0–127` | Reverb wet level |
| `92` | `P_DLY_LVL` | `DLY LVL` | `0–127` | Delay wet level |
| `93` | `P_CHO_MODE` | `CHORUS` | `0–4` | `0=OFF, 1=TYPE 1, 2=TYPE 2, 3=TYPE 3, 4=TYPE 4` |

### Voice, Controller & Chord Memory
| CC | Param | Label | Range | Description |
| :---: | :--- | :--- | :---: | :--- |
| `5` | `P_PORTA_TIME` | `PORTA T` | `0–127` | Glide time |
| `7` | `P_VOLUME` | `VOLUME` | `0–127` | Master digital patch volume |
| `31` | `P_PORTA_MODE` | `PORTA M` | `0–2` | `0=OFF, 1=ON, 2=AUTO` |
| `64` | Damper Pedal | — | `0–127` | `>= 64` holds notes |
| `65` | `P_PORTA_SW` | `PORTA` | `0–1` | Portamento switch |
| `77` | `P_TRANSPOSE` | `TRANSP` | `4–124` | `-60..+60 st` (`64 = 0`) |
| `80` | `P_POLY_MODE` | `VOICING` | `0–3` | `0=MONO, 1=UNISON, 2=POLY, 3=CHORD` |
| `81–83` | `P_CHORD_SW2..4` | `V2..4 SW` | `0–1` | Chord voice 2–4 enable |
| `85–87` | `P_CHORD_KS2..4` | `V2..4 ST` | `0–24` | Chord voice 2–4 shift (`-12..+12 st`, `12 = 0`) |
| `120` | All Sound Off | — | `0` | Immediately silences all voices |
| `123` | All Notes Off | — | `0` | Releases all held notes |

> **Parameters without fixed CC** (editable via hardware menu, SysEx, or VST/Editor): `P_DLY_FB`, `P_DLY_SYNC` (`FREE`/`SYNC`/`PP FRE`/`PP SYN`), `P_REV_TYPE`, `P_REV_PRE` (`0–100 ms` / synced `1/64..1/4`), and `P_RISER_*` (legacy reserved slots kept for patch compatibility).

---

*S1Vave is open-source software licensed under **`GPL-3.0-only`**. Not affiliated with or endorsed by any commercial hardware manufacturer.*
