# S1Vave V3.0 Release Notes

**S1Vave V3.0** unifies the classic **SH-101 / S-1** tweak-synth parity engine with a **Dual-Oscillator** architecture, **7 selectable Filter Models**, **LFO 2 (16 targets, Bipolar/Unipolar)**, **Stereo Spread & Detune**, **8-Stage Phaser**, **Adv FX Slot (`REDUCE`/`DIST`)**, **128 unified flash presets**, **Bluetooth LE MIDI**, a **Native JUCE VST3/AU/Standalone plugin** (Windows x64, macOS Universal, Linux x64), and **VIBE FM SDK 31 Two-Flow** support — while keeping **100% compatibility with V1/V2 patches and 99-slot `.fxb` banks**.

> **Complete illustrated owner's manual:** [docs/S1VAVE_V3_GUIDE.md](../docs/S1VAVE_V3_GUIDE.md)

---

## Release Downloads & Complete Bundles

All links below point to the **latest release** using stable, version-independent filenames for trusted browser downloads:

| Release Bundle | Platform / Type | Direct Download |
| :--- | :--- | :--- |
| **`S1Vave-Windows-Setup.exe`** | Windows x64 Installer (Native VST3 + Standalone + Factory Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-Setup.exe) |
| **`S1Vave-Windows-x64.zip`** | Windows x64 Portable (`VST3`, `Standalone`, `install_vst3.ps1`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-x64.zip) |
| **`S1Vave-macOS-Universal.pkg`** | macOS Universal Installer (`arm64 + x86_64`, VST3 + AU + Standalone) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.pkg) |
| **`S1Vave-macOS-Universal.zip`** | macOS Universal Portable (`VST3`, `AU`, `Standalone`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.zip) |
| **`S1Vave-Linux-x64.deb`** | Debian / Ubuntu x64 Package (`VST3`, `/usr/bin/s1vave`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.deb) |
| **`S1Vave-Linux-x64.tar.gz`** | Linux x64 Portable (`VST3`, `Standalone`, `install.sh`, Bank) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.tar.gz) |
| **`S1Vave-Hardware-Firmware.zip`** | All `.fwsc` packages (FM-1 + SMK-37 Pro/Elite/MKE) + `fm1_install.py` + SHA256 | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Hardware-Firmware.zip) |
| **`s1vave.zip`** | VIBE FM Host Plugin Package (SDK 31 Two-Flow, drag-and-drop) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/s1vave.zip) |
| **`S1Vave-Sound-Banks.zip`** | Official V3.0 Factory Sound Bank (`s1vave_factory_v3.fxb` + guide) | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Sound-Banks.zip) |
| **`S1Vave-Manual-Offline.zip`** | Complete Offline HTML Owner's Manual + 27 Snapshots & Reference Docs | [Download](https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Manual-Offline.zip) |

Individual `.fwsc` hardware packages (`s1vave-3.0.fwsc`, `s1vave-3.0-smk37.fwsc`, `s1vave-3.0-smk37-elite.fwsc`, `s1vave-3.0-smk37-mke.fwsc`) are also attached separately by the firmware release workflow.

See [INSTALL_GUIDE.md](INSTALL_GUIDE.md) (English) or [GUIA_INSTALACION.md](GUIA_INSTALACION.md) (Español) for installation instructions.

---

## What's New in V3.0

### Synthesis & Effects Engine
- **OSC 2 & Cross-Modulation (`EDIT 2/6 – 3/6`)**: Independent second oscillator (`SAW`, `SQR`, `TRI`, `SINE`, **`MORPH`**), ±24 semitones (`CC 34`), ±50 cents (`CC 35`), level (`CC 36`), **Hard Sync** (`CC 37`), **Linear Cross-FM** (`CC 39`), **Ring Mod** (`CC 40`), and continuous **`O2 SHP`** morph sweep (`CC 109`).
- **7 Filter Models (`HOME 2/2 · FILTER`, `CC 108`)**: `S-1` (clean 24 dB/oct SVF), `WARM`, `V-DRV`, `V-SAT`, `BP 12`, `HP 12`, and **`SH101`** (IR3109-inspired 4-pole VCF).
- **Dual LFO (`LFO 1/3 – 3/3`)**: Adds **LFO 2** (`CC 54–58`) with **16 modulation targets** (including `O2 SHP`, `CUTOFF`, `OSC FM`, `RING`, `PWM`, `PHR FRQ`, `AMP`) and **`BIP` / `UNI` polarity** (`CC 56`).
- **Stereo, Adv FX & 8-Stage Phaser (`SEL 1/3 – 3/3`)**: Stereo Spread (`CC 41`), Unison Detune (`CC 42`), shared **`REDUCE` / `DIST`** FX slot (`CC 45–47`), and 2/4/6/8-stage Phaser with 7 classic voicings + `CUST` (`CC 43–44`, `48–53`).
- **Delay, Reverb & Output Conditioning**: Ping-Pong Delay modes (`PP FRE` / `PP SYN`), Reverb Pre-Delay (`0–100 ms` / synced), toggleable `HQ` / `ECO` mode, and a **20 Hz DC-blocker** to eliminate sub-sonic beating & PWM thump without losing bass.

### Hardware UX & Connectivity
- **25-Page `SELECT` Fast-Pager**: Turn `SELECT` to walk every page in faceplate left-to-right reading order (`FX → SEL → ENV → LFO → EDIT → GLO → HOME → ARP`).
- **Modifier Shortcuts**: `OCT± + PRESETS` (**±16 bank jump**), `GLO + SELECT` (**BPM**), `OCT± + SELECT/ALGORITHM` (**Transpose**).
- **Bluetooth LE MIDI (FM-1)**: Toggle `OFF` / `ADV...` / `LINKED` on `GLO 4/4 · SYSTEM` (powered by vendored `fm1-kit/firmware/fk_ble`), plus configurable **`POLY LIM` (`4–8`)**, live `USB AUD` status, and improved battery monitor.
- **Optional `m-bootloader 3.1` OTA Allow-List (FM-1 Only)**: Strict CRC16-pinned allow-list in `ota.c` for optional `fm1-uboot-3.1.fwsc` updates (rejected on SMK-37 builds).

### Native JUCE Plugin & VIBE FM SDK 31
- **Native JUCE Plugin (Recommended)**: Zero WebView2/Wasmtime overhead, full variable-buffer stability across DAWs, **1x–4x Multi-Engine Unison** (`DET`, `SPR`, `Free-Phase`), Windows x64 (`VST3`, `Standalone`), **macOS Universal (`arm64 + x86_64`, `VST3`, `AU`, `Standalone`)**, Linux x64 (`VST3`, `Standalone`).
- **VIBE FM Package (`s1vave.zip`)**: Upgraded to **SDK 31 Two-Flow (`VIBE_PARALLEL_AUDIO`)** with V3.0 custom editor, Phaser deep controls, `.fxp`/`.fxb`/`.s1seq`/`.mid` import/export, and `Cancel`-default **`SEND ALL`** overwrite protection.

---

## Managing Sound Banks (128 Presets & Upgrade Notes)

- **Expanded 128-Slot Layout (8 Banks × 16)**: Slots `001–095` contain the pre-loaded V3.0 factory bank (`banks/s1vave_factory_v3.fxb`, `PTN 1-01` .. `PTN 6-15`); slots `096–128` are empty user `INIT` slots that automatically rename to `PTN B-SS` when saved.
- **Unified Flash Storage**: Each bank of 16 presets + `OSC DRAW` / `OSC CHOP` wave tables lives in one 4 KiB flash sector — freeing **11,328 bytes of MCU RAM**.
- **Automatic V2.0 → V3.0 Migration**: Existing 99-slot V2.0 patches migrate automatically on first boot.
- **Backup Before Overwriting**: Always use **`GRAB 128`** (Native JUCE) or **`GRAB ALL`** (VIBE FM) to save a `.fxb` backup before pushing a new full bank with **`SEND 128`** / **`SEND ALL`**.
- **Legacy Compatibility**: Both the Native JUCE plugin and VIBE FM editor read **99-slot V2.0** and **128-slot V3.0** `.fxb` banks seamlessly, and use `0xFF` for unsaved live edits so slot `#128` is never overwritten.

---

## SHA-256 Checksums (Pre-built Repo Artifacts)

```text
ed507a3aaca114ec536d98f94ab4829de71686ee9dfdb014b31ccc4e51294f96  s1vave-3.0.fwsc
f1967b6fdcfcc961f7f4add1f75785084707678b5f0b238e0ccd454b768707bb  smk37/s1vave-3.0-smk37.fwsc
b7c64a596195b6b164708fd72a523aac1e9773c1603b575cc656aeea21a20d09  smk37/s1vave-3.0-smk37-elite.fwsc
396ee0a80d0971238281ae402772e7d949f0be851071eb2d77762bcc3ebd67e9  smk37/s1vave-3.0-smk37-mke.fwsc
5ef432e6f51a442c4ae2b4304f6c974026813c1df5da60a9b04b9e2fc5524bd6  vibe/s1vave.wasm
ffa2f8bcb0c00934caef71813bcf40c843f2c4fc465f07d090718d1f3a98c6e7  vibe/s1vave.zip
```
