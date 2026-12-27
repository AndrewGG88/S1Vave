# S1Vave V3.0 Installation Guide (DAW Plugins, Bundles & Sound Banks)

S1Vave V3.0 runs in your DAW as a **self-contained Native JUCE Plugin** (recommended) or inside the free **VIBE FM** host plugin. All installers and bundles are published on [GitHub Releases](https://github.com/AndrewGG88/S1Vave/releases/latest).

---

## Option 1 (Recommended): Native JUCE Plugin (VST3 / AU / Standalone)

No WebView2, no Wasmtime overhead, full variable-buffer stability across FL Studio, Ableton Live, Logic Pro, Reaper, Cubase, and Bitwig — plus exclusive **1x–4x Multi-Engine Unison** (`DET`, `SPR`, `Free-Phase`).

### Windows x64
- **Installer (Recommended)**: Download and run **`S1Vave-Windows-Setup.exe`**. Select any combination of:
  - Native 64-bit VST3 Plugin (`C:\Program Files\Common Files\VST3\S1Vave.vst3`)
  - Standalone Application (`S1Vave.exe` + Start Menu shortcut)
  - Official V3.0 Factory Sound Bank (`Documents\S1Vave\s1vave_factory_v3.fxb`)
- **Portable Archive**: Unzip **`S1Vave-Windows-x64.zip`** and run `install_vst3.ps1` with PowerShell (or copy `S1Vave.vst3` manually to `C:\Program Files\Common Files\VST3\`).

### macOS Universal (Apple Silicon & Intel, macOS 11+)
- **Installer (Recommended)**: Download and run **`S1Vave-macOS-Universal.pkg`**. Choose any combination of VST3 (`/Library/Audio/Plug-Ins/VST3/`), AU (`/Library/Audio/Plug-Ins/Components/`), and Standalone (`/Applications/S1Vave.app`).
  - *Unsigned build note*: If macOS Gatekeeper warns on first launch, right-click the installer/app → **Open**, or run:
    ```bash
    xattr -cr /Library/Audio/Plug-Ins/VST3/S1Vave.vst3 /Library/Audio/Plug-Ins/Components/S1Vave.component /Applications/S1Vave.app
    ```
- **Portable Archive**: Unzip **`S1Vave-macOS-Universal.zip`** and copy `S1Vave.vst3`, `S1Vave.component`, and `S1Vave.app` into the folders above.

### Linux x64
- **Debian / Ubuntu Package (Recommended)**: Download **`S1Vave-Linux-x64.deb`** and install:
  ```bash
  sudo dpkg -i S1Vave-Linux-x64.deb
  ```
  Installs `/usr/lib/vst3/S1Vave.vst3`, `/usr/bin/s1vave`, desktop shortcut, and `/usr/share/s1vave/s1vave_factory_v3.fxb`.
- **Portable Tarball**: Extract **`S1Vave-Linux-x64.tar.gz`** and run `./install.sh` (installs VST3 to `~/.vst3/`, Standalone to `~/.local/bin/s1vave`, and factory bank to `~/Documents/S1Vave/`).

---

## Option 2: VIBE FM Host Plugin (`s1vave.zip`)

S1Vave V3.0's VIBE package is built against **VIBE FM SDK 31** (`Protokoll 7`, **Two-Flow `VIBE_PARALLEL_AUDIO`**).

1. Install the free **VIBE FM** host plugin using **zvenson's official installer** for your OS from [https://thefirmwarehub.com/vibe/](https://thefirmwarehub.com/vibe/). *(S1Vave distributes only the `s1vave.zip` package for VIBE FM, not an installer for VIBE FM.)*
2. Drag **`s1vave.zip`** directly onto the VIBE FM plugin window (do not unzip it), **or** extract it manually to:
   - **Windows**: `%APPDATA%\VIBE FM\Firmware`
   - **macOS**: `~/Library/Application Support/VIBE FM/Firmware`
   - **Linux**: `~/.local/share/VIBE FM/Firmware`
3. Select **S1VAVE** from the top firmware dropdown.

### Troubleshooting (Blank White Screen or Crashes on Windows)
- If VIBE FM opens as a blank white window in **Ableton Live 12 / Windows**, install or repair **Microsoft Edge WebView2 Runtime**, toggle **Auto-Scale Plugin Window**, or set `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS=--disable-gpu`.
- If FL Studio on Windows reports crashes when unloading/reloading `VIBE FM VST.vst3`, switch to the **Native JUCE `S1Vave.vst3`** (Option 1 above).

---

## Additional Bundles

- **`S1Vave-Hardware-Firmware.zip`**: All `.fwsc` packages (FM-1 + SMK-37 Pro/Elite/MKE-P37), `fm1_install.py`, `SHA256SUMS`, and hardware guides.
- **`S1Vave-Sound-Banks.zip`**: Official V3.0 Factory Sound Bank (`s1vave_factory_v3.fxb`) + bank guide.
- **`S1Vave-Manual-Offline.zip`**: Complete offline HTML Owner's Manual (`S1VAVE_V3_GUIDE.html`) with all 27 snapshots.

---

## Quick Sound Bank Management (`.fxp` / `.fxb` / Hardware Sync)

S1Vave V3.0 stores **128 unified presets** (8 banks × 16: `001–095` factory, `096–128` user `INIT`).

- **Load / Save Files**: Use **`LOAD` / `SAVE`** (Native JUCE) or the `.fxp`/`.fxb` buttons (VIBE FM, folder `Music/VIBE FM/s1vave/`). Both **V3.0 (128-slot)** and legacy **V2.0 (99-slot)** `.fxb` banks are supported.
- **Single-Patch Sync**: Use **`GRAB` / `SEND`** to pull or push the currently selected slot over USB-MIDI SysEx.
- **Full-Bank Backup & Sync**: Always run **`GRAB 128`** (Native JUCE) or **`GRAB ALL`** (VIBE FM) to save a `.fxb` backup **before** sending a new bank. **`SEND 128`** / **`SEND ALL`** displays a confirmation dialog defaulting to **Cancel** to prevent accidental overwrites.
- **Sequencer Sync (VIBE FM)**: Pull/push dual-track patterns with **`GRAB SEQ` / `SEND SEQ`**, back up as `.s1seq`, or export Standard MIDI Files (`.mid`).

---

## Credits & Licenses

- **S1Vave V3.0 Synthesizer & Native Plugin**: Andrew GG (`GPL-3.0-only`)
- **VIBE FM Plugin & OberVave**: Sven Trogus (zvenson, [thefirmwarehub.com/vibe](https://thefirmwarehub.com/vibe/))
