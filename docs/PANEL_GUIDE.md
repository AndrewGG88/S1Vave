# S1Vave V3.0 — Hardware Panel & Navigation Guide

> For the full illustrated manual with 24 real OLED snapshots, desktop UI captures, and complete synthesis documentation, see **[S1VAVE_V3_GUIDE.md](S1VAVE_V3_GUIDE.md)**.

![M-VAVE FM-1 S1Vave V3.0 Hardware Panel & Fast-Pager Map](snapshots/fm1-panel-map.svg)

---

## 1. Top Encoders & Modifier Shortcuts

| Control | Normal Turn / Press | With Modifier Held |
| :--- | :--- | :--- |
| **`PRESETS`** | Browse programs **`001–128`** (8 banks × 16). In `SEQ`: selects pattern `1–8`. On Track B: assigns B's independent sound. When `SAVE` armed: selects target slot. | **`OCT-` / `OCT+` + `PRESETS`**: **±16 Bank Jump** (works in browsing & armed `SAVE`) |
| **`SELECT`** | **Fast Page Changer** — walks all 25 pages in faceplate left-to-right reading order. In `SEQ`: cycles the 5 sequencer views. | **`GLO` + `SELECT`**: adjust **Tempo (BPM)** and jump to `GLOBAL` 3/4<br>**`OCT-` / `OCT+` + `SELECT`**: **Key Transpose** (`-60..+60 st`) |
| **`ALGORITHM`** | Switches **Track A** (emerald) / **Track B** (orange) | **`OCT-` / `OCT+` + `ALGORITHM`**: **Key Transpose** (`-60..+60 st`) |
| **`OCT-` / `OCT+`** | Tap: shift octave `±2`. Hold (>250 ms): peek at `VOICE` page. | **Both together**: reset octave to `0`. **`EDIT` + `OCT-`/`OCT+`**: Undo / Redo. |
| **`VOL`** | Physical analog master output potentiometer | Always active |

---

## 2. Page Map & Knob Assignments (All 25 Pages)

| Button | Page | Title | `K1` | `K2` | `K3` | `K4` |
| :--- | :---: | :--- | :--- | :--- | :--- | :--- |
| **`HOME`** | 1/2 | `PERFORM` | `CUTOFF` `[CC 74]` | `RESO` `[CC 71]` | `ENV AMT` `[CC 24]` | `PORTA T` `[CC 5]` |
| **`HOME`** | 2/2 | `FILTER` | `FLT COL` (`S-1`..`SH101`) `[CC 108]` | `FLT LFO` `[CC 25]` | `KEY TRK` `[CC 26]` | `ENV AMT` `[CC 24]` |
| **`EDIT`** | 1/6 | `OSC CORE` | `RANGE` (`64'`..`2'`) `[CC 14]` | `SQR LVL` `[CC 19]` | `SAW LVL` `[CC 20]` | `SUB LVL` `[CC 21]` |
| **`EDIT`** | 2/6 | `OSC 2` | `O2 WAVE` (`SAW`..`MORPH`) `[CC 33]` | `O2 SEMI` (`-24..+24`) `[CC 34]` | `O2 DETN` (`-50..+50c`) `[CC 35]` | `O2 LVL` `[CC 36]` |
| **`EDIT`** | 3/6 | `OSC MOD` | `SYNC` `[CC 37]` | `FM DPTH` `[CC 39]` | `RINGMOD` `[CC 40]` | `O2 SHP` (Morph) `[CC 109]` |
| **`EDIT`** | 4/6 | `SUB/NOISE` | `SUB TYP` (`-2o.A`/`-2oc`/`-1oc`) `[CC 22]` | `NOISE` `[CC 23]` | `NOI MOD` (`PINK`/`WHITE`) `[CC 78]` | `FINE` `[CC 76]` |
| **`EDIT`** | 5/6 | `OSC DRAW` | `DRAW SW` (`OFF`/`STEP`/`SLOPE`) `[CC 107]` | `DRW MLT` (`1x–32x`) `[CC 102]` | `STEP` (`1–16`) | `AMPL` (`-100..+100%`) |
| **`EDIT`** | 6/6 | `OSC CHOP` | `OVRTONE` (`0–200`) `[CC 103]` | `COMB` (`1x–32x`) `[CC 104]` | `TARGET` (`SQR`/`SAW`/`SUB`/`NOI`) | `MASK` (presets) |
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

### `SELECT` Fast-Pager Reading Order
Row 1 (`FX → SEL → ENV → LFO → EDIT → GLO`) → Row 2 (`HOME → ARP`).

---

## 3. Layer Hold & Gesture Combinations

| Hold / Gesture | Action |
| :--- | :--- |
| **Tap `SAVE` twice** | Saves live patch (including `OSC DRAW` and `OSC CHOP`) to flash. Auto-names `INIT` → `PTN B-SS`. |
| **Hold `SAVE` + white keys 1–8** | Selects pattern slot `1–8` |
| **Hold `SAVE` + black keys 1–8** | Copies active pattern to slot |
| **Hold `SAVE` + press `SEL`** | Randomizes a new patch |
| **Hold `SAVE` + press `REC`** | Mutates the active patch |
| **Hold `ARP` (450 ms)** | Toggles `HOLD` latch mode |
| **Hold `REC` (2 s)** | Clears active track |
| **Hold `SEQ`** | Keys 1–16 toggle steps; `OCT-`/`OCT+` paginate; knobs adjust Note, Div, Swing, Length |
| **Hold `EDIT`** | Key presses erase notes; knobs shift, scale length, transpose |
| **Hold `FX`** | Quick-adjust Chorus, Delay Level, Reverb Level, Delay Time |
| **Hold `GLO`** | Key 1/2 mute A/B; Key 5/6 solo A/B; `G5` tap tempo; `D5` dump active preset SysEx + CCs |
| **Hold layer + tap `HOME`** | Locks layer open hands-free (tap `HOME` or main button to exit) |
