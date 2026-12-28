# Guía de Instalación de S1Vave V3.0 (Plugins DAW, Paquetes y Bancos)

S1Vave V3.0 funciona en tu DAW como **Plugin Nativo JUCE independiente** (recomendado) o dentro del plugin anfitrión gratuito **VIBE FM**. Todos los instaladores y paquetes se publican en [GitHub Releases](https://github.com/AndrewGG88/S1Vave/releases/latest).

---

## Opción 1 (Recomendada): Plugin Nativo JUCE (VST3 / AU / Standalone)

Sin WebView2 ni Wasmtime, estabilidad total con tamaños de buffer variables en FL Studio, Ableton Live, Logic Pro, Reaper, Cubase y Bitwig — además de **Unison Multi-Motor exclusivo `1x–4x`** (`DET`, `SPR`, `Free-Phase`).

### Windows x64
- **Instalador (Recomendado)**: Descarga y ejecuta **`S1Vave-Windows-Setup.exe`**. Puedes elegir instalar:
  - Plugin VST3 nativo de 64 bits (`C:\Program Files\Common Files\VST3\S1Vave.vst3`)
  - Aplicación Standalone (`S1Vave.exe` + acceso directo en Menú Inicio)
  - Banco de sonidos oficial V3.0 (`Documents\S1Vave\s1vave_factory_v3.fxb`)
- **Archivo Portable**: Descomprime **`S1Vave-Windows-x64.zip`** y ejecuta `install_vst3.ps1` con PowerShell (o copia `S1Vave.vst3` manualmente a `C:\Program Files\Common Files\VST3\`).

### macOS Universal (Apple Silicon e Intel, macOS 11+)
- **Instalador (Recomendado)**: Descarga y ejecuta **`S1Vave-macOS-Universal.pkg`**. Permite elegir VST3 (`/Library/Audio/Plug-Ins/VST3/`), AU (`/Library/Audio/Plug-Ins/Components/`) y Standalone (`/Applications/S1Vave.app`).
  - *Nota para compilación sin firma*: Si Gatekeeper muestra una advertencia la primera vez, haz clic derecho → **Abrir**, o ejecuta:
    ```bash
    xattr -cr /Library/Audio/Plug-Ins/VST3/S1Vave.vst3 /Library/Audio/Plug-Ins/Components/S1Vave.component /Applications/S1Vave.app
    ```
- **Archivo Portable**: Descomprime **`S1Vave-macOS-Universal.zip`** y copia `S1Vave.vst3`, `S1Vave.component` y `S1Vave.app` en las carpetas anteriores.

### Linux x64
- **Paquete Debian / Ubuntu (Recomendado)**: Descarga **`S1Vave-Linux-x64.deb`** e instala con:
  ```bash
  sudo dpkg -i S1Vave-Linux-x64.deb
  ```
  Instala `/usr/lib/vst3/S1Vave.vst3`, `/usr/bin/s1vave`, acceso directo de escritorio y `/usr/share/s1vave/s1vave_factory_v3.fxb`.
- **Archivo Portable**: Extrae **`S1Vave-Linux-x64.tar.gz`** y ejecuta `./install.sh` (instala VST3 en `~/.vst3/`, Standalone en `~/.local/bin/s1vave` y el banco de fábrica en `~/Documents/S1Vave/`).

---

## Opción 2: Plugin Anfitrión VIBE FM (`s1vave.zip`)

El paquete VIBE de S1Vave V3.0 está compilado con **VIBE FM SDK 31** (`Protokoll 7`, **Two-Flow `VIBE_PARALLEL_AUDIO`**).

1. Instala el plugin gratuito **VIBE FM** usando el **instalador oficial de zvenson** para tu sistema operativo desde [https://thefirmwarehub.com/vibe/](https://thefirmwarehub.com/vibe/). *(S1Vave solo distribuye el paquete `s1vave.zip` para VIBE FM, no un instalador del host.)*
2. Arrastra **`s1vave.zip`** directamente sobre la ventana de VIBE FM (sin descomprimir), **o** extráelo manualmente en:
   - **Windows**: `%APPDATA%\VIBE FM\Firmware`
   - **macOS**: `~/Library/Application Support/VIBE FM/Firmware`
   - **Linux**: `~/.local/share/VIBE FM/Firmware`
3. Selecciona **S1VAVE** en el menú desplegable superior del plugin.

### Solución de Problemas (Pantalla en Blanco o Cierres en Windows)
- Si VIBE FM abre en blanco en **Ableton Live 12 / Windows**, instala o repara **Microsoft Edge WebView2 Runtime**, alterna **Auto-Scale Plugin Window**, o define `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS=--disable-gpu`.
- Si FL Studio en Windows presenta cierres al descargar/recargar `VIBE FM VST.vst3`, usa el **Plugin Nativo JUCE `S1Vave.vst3`** (Opción 1 arriba).

---

## Paquetes Adicionales

- **`S1Vave-Hardware-Firmware.zip`**: Todos los archivos `.fwsc` (FM-1 + SMK-37 Pro/Elite/MKE-P37), `fm1_install.py`, `SHA256SUMS` y guías de hardware.
- **`S1Vave-Sound-Banks.zip`**: Banco de fábrica oficial V3.0 (`s1vave_factory_v3.fxb`) + guía de bancos.
- **`S1Vave-Manual-Offline.zip`**: Manual completo offline en HTML (`S1VAVE_V3_GUIDE.html`) con las 27 capturas.

---

## Gestión Rápida de Bancos de Sonidos (`.fxp` / `.fxb` / Sincronización Hardware)

S1Vave V3.0 almacena **128 presets unificados** (8 bancos × 16: `001–095` fábrica, `096–128` usuario `INIT`).

- **Cargar / Guardar Archivos**: Usa **`LOAD` / `SAVE`** (JUCE Nativo) o los botones `.fxp`/`.fxb` (VIBE FM, carpeta `Music/VIBE FM/s1vave/`). Compatible con bancos **V3.0 (128 slots)** y **V2.0 (99 slots)**.
- **Sincronizar un Solo Preset**: Usa **`GRAB` / `SEND`** para recibir o enviar el preset activo por USB-MIDI SysEx.
- **Respaldo y Banco Completo**: Haz siempre **`GRAB 128`** (JUCE Nativo) o **`GRAB ALL`** (VIBE FM) y guarda un `.fxb` de respaldo **antes** de enviar un banco nuevo. **`SEND 128`** / **`SEND ALL`** muestra un aviso con **Cancel** por defecto para evitar sobrescrituras accidentales.
- **Secuenciador (VIBE FM)**: Sincroniza las pistas A y B con **`GRAB SEQ` / `SEND SEQ`**, guarda copias `.s1seq` o exporta archivos MIDI estándar (`.mid`).

---

## Créditos y Licencias

- **Sintetizador S1Vave V3.0 y Plugin Nativo**: Andrew GG (`GPL-3.0-only`)
- **Plugin VIBE FM y OberVave**: Sven Trogus (zvenson, [thefirmwarehub.com/vibe](https://thefirmwarehub.com/vibe/))
