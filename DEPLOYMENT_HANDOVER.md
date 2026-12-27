# S1Vave V3.0 — Deployment & Release Checklist

> **Repository**: [https://github.com/AndrewGG88/S1Vave.git](https://github.com/AndrewGG88/S1Vave.git) (Branch: `master`)  
> **Release Version**: `3.0` (`VERSION`)  
> **Target Devices**: M-VAVE FM-1 (`s1vave-3.0.fwsc`), M-VAVE SMK-37 Pro / Elite / MKE-P37 (`s1vave-3.0-smk37*.fwsc`)  
> **Software Targets**: Native JUCE VST3/AU/Standalone (`vst3/`), VIBE FM SDK 31 Two-Flow (`docs/firmware/vibe/`), WebMIDI Editor (`web/editor/`), Browser Simulator (`docs/sim/`)  
> **Author & Brand**: Andrew GG (`BY ANDREW GG`)  
> **License**: GNU General Public License v3.0 (`GPL-3.0-only`)

---

## 1. Pre-Release Build Pipeline

Run the unified build pipeline from the workspace root to rebuild and verify all hardware and WebAssembly targets:

```powershell
python build_all.py
```

This updates:
1. **Hardware firmware (`.fwsc`)** via WSL JieLi toolchain (`s1vave-3.0.fwsc`, `s1vave-3.0-smk37.fwsc`, `s1vave-3.0-smk37-elite.fwsc`, `s1vave-3.0-smk37-mke.fwsc`).
2. **Browser simulator WASM** (`docs/sim/s1vave.wasm` + copy to `web/sim/s1vave.wasm`).
3. **VIBE FM SDK 31 Two-Flow package** (`docs/firmware/vibe/s1vave.wasm`, `docs/firmware/vibe/s1vave.zip`, and `release_bundles/s1vave.zip`).

Update checksum manifests and regenerate the offline HTML owner's manual if docs changed:

```bash
python3 tools/build_guide_html.py
```

Verify checksum files:
- [docs/firmware/SHA256SUMS](docs/firmware/SHA256SUMS) (FM-1, SMK-37, and VIBE FM artifacts)
- [docs/firmware/smk37/SHA256SUMS](docs/firmware/smk37/SHA256SUMS) (SMK-37 variants)

### Repository Hygiene Checks
- Ensure `third_party/fm1-kit/.git` is **not** present (it must be vendored cleanly as regular files so GitHub Actions `release.yml` builds BLE MIDI cleanly without broken gitlinks).
- Ensure historical release binaries (e.g., `docs/firmware/s1vave-2.0.1.fwsc` and `smk37/s1vave-2.0.1-*.fwsc`) are untouched.
- Ensure `vst3/build/` and `vst3/JUCE/` remain ignored by `vst3/.gitignore`.

---

## 2. GitHub Release & Automated CI Workflows

Both GitHub Actions workflows trigger automatically when a `v*` tag is pushed:

1. **Firmware Release Workflow** ([.github/workflows/release.yml](.github/workflows/release.yml)):
   - Runs `zvenson/fm1-build/.github/workflows/build.yml@v1`
   - Builds `BOARD=smk37`, `BOARD=smk37 MODEL=elite`, `BOARD=smk37 MODEL=mke`, and FM-1 `.fwsc` packages
   - Signs/attests and attaches `build/*.fwsc` to the GitHub Release.
2. **Native JUCE Plugin & Release Bundles Workflow** ([.github/workflows/plugin.yml](.github/workflows/plugin.yml)):
   - **Windows (`windows-latest`)**: `S1Vave-Windows-Setup.exe` (Inno Setup: Native VST3 + Standalone + Factory Bank) & `S1Vave-Windows-x64.zip`
   - **macOS (`macos-latest`)**: `S1Vave-macOS-Universal.pkg` (VST3 + AU + Standalone `arm64 + x86_64`) & `S1Vave-macOS-Universal.zip`
   - **Linux (`ubuntu-latest`)**: `S1Vave-Linux-x64.deb` (Debian/Ubuntu) & `S1Vave-Linux-x64.tar.gz` (with `install.sh`)
   - **Platform-Independent Bundles (`bundles` job)**: `S1Vave-Hardware-Firmware.zip`, `s1vave.zip` (VIBE FM drag-and-drop), `S1Vave-Sound-Banks.zip`, and `S1Vave-Manual-Offline.zip`
   - Uploads all artifacts and attaches all 10 bundles to the GitHub Release using stable, version-independent names for `https://github.com/AndrewGG88/S1Vave/releases/latest/download/<asset>`.

### Stable Direct Download URLs (GitHub Releases)
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-Setup.exe`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Windows-x64.zip`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.pkg`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-macOS-Universal.zip`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.deb`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Linux-x64.tar.gz`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Hardware-Firmware.zip`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/s1vave.zip`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Sound-Banks.zip`
- `https://github.com/AndrewGG88/S1Vave/releases/latest/download/S1Vave-Manual-Offline.zip`

### Publishing `v3.0`
```bash
git status
git add -A
git commit -m "release: S1Vave V3.0 — Dual-Osc, 7 Filters, LFO 2, Stereo FX, 128 Presets & Native Plugin"
git tag v3.0
git push origin master --tags
```

After the workflows finish, paste the contents of [release_bundles/RELEASE_NOTES_v3.0.md](release_bundles/RELEASE_NOTES_v3.0.md) into the GitHub Release body (all 10 bundles + individual `.fwsc` files are attached automatically by `release.yml` and `plugin.yml`).

---

## 3. VIBE FM Hub Auto-Ingest

The VIBE FM Hub (`thefirmwarehub.com`) reads:
- [fmhub.json](fmhub.json) (synth description, author, kinds, hosted simulator & editor URLs)
- [docs/firmware/vibe/s1vave.wasm](docs/firmware/vibe/s1vave.wasm) (SDK 31 Two-Flow, `VIBE_PARALLEL_AUDIO`, `vibe_wasm_flows = 2`)
- [docs/firmware/vibe/s1vave.zip](docs/firmware/vibe/s1vave.zip) (complete package with custom `.editor` webview)

Verify `s1vave.wasm` passes `vibe-check.mjs` before tagging any release.

---

## 4. Self-Hosting & External Mirrors

All open-source web tools live directly in this repository and can be self-hosted independently:
- **Browser Simulator**: `docs/sim/` (`index.html`, `s1vave.wasm`, `sim.js`, `worklet.js`, `logo.svg`) — built with `sh web/sim/build.sh`.
- **WebMIDI Patch Editor**: `web/editor/` (V3.0 128-preset editor, `0xFF` live sentinel, `CC 33–58`, `CC 108`, `CC 109`).
- **Firmware Packages**: `docs/firmware/` (`s1vave-3.0.fwsc`, `smk37/s1vave-3.0-smk37*.fwsc`).

> **Note:** External websites that mirror or host these tools (including **`andrewgg.one`**) are separate, closed-source proprietary sites (**All Rights Reserved**). They are **not** part of this repository, **not** associated with S1Vave's open-source license, and **not** covered by `GPL-3.0-only` (see [TRADEMARK.md](TRADEMARK.md)).

---

## 5. Legal & Trademark Compliance Checklist
- Keep the nominative fair-use disclaimer intact on all release pages and web pages.
- Keep GPL-3.0 attribution in [LICENSING.md](LICENSING.md) crediting Andrew GG alongside upstream contributors (zvenson, Leo Kuroshita, isod89, M. Geisler, bk40-home).
- Keep the `m-bootloader 3.1` MIT attribution note wherever the optional FM-1 bootloader checkbox is exposed.
