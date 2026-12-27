// SPDX-License-Identifier: GPL-3.0-only
// Captures pixel-accurate 480x480 (2x nearest-neighbor) PNG snapshots of every
// S1Vave V3.0 hardware OLED page directly from docs/sim/s1vave.wasm.
// Pure Node.js (fs, path, zlib) — zero external dependencies.

import fs from 'fs';
import path from 'path';
import zlib from 'zlib';
import { fileURLToPath } from 'url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');
const WASM_PATH = path.join(ROOT, 'docs', 'sim', 's1vave.wasm');
const OUT_DIR = path.join(ROOT, 'docs', 'snapshots');

fs.mkdirSync(OUT_DIR, { recursive: true });

// ---- Minimal PNG encoder (RGBA 8-bit, non-interlaced) ----
const CRC_TABLE = new Uint32Array(256);
for (let n = 0; n < 256; n++) {
  let c = n;
  for (let k = 0; k < 8; k++) c = (c & 1) ? (0xEDB88320 ^ (c >>> 1)) : (c >>> 1);
  CRC_TABLE[n] = c >>> 0;
}
function crc32(buf) {
  let c = 0xFFFFFFFF;
  for (let i = 0; i < buf.length; i++) c = CRC_TABLE[(c ^ buf[i]) & 0xFF] ^ (c >>> 8);
  return (c ^ 0xFFFFFFFF) >>> 0;
}
function chunk(type, data) {
  const len = Buffer.alloc(4);
  len.writeUInt32BE(data.length, 0);
  const t = Buffer.from(type, 'ascii');
  const crc = Buffer.alloc(4);
  crc.writeUInt32BE(crc32(Buffer.concat([t, data])), 0);
  return Buffer.concat([len, t, data, crc]);
}
function encodePng(w, h, rgba) {
  const sig = Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]);
  const ihdr = Buffer.alloc(13);
  ihdr.writeUInt32BE(w, 0);
  ihdr.writeUInt32BE(h, 4);
  ihdr[8] = 8; // bit depth
  ihdr[9] = 6; // RGBA
  const rowBytes = w * 4;
  const raw = Buffer.alloc((rowBytes + 1) * h);
  for (let y = 0; y < h; y++) {
    raw[y * (rowBytes + 1)] = 0; // filter: None
    rgba.copy(raw, y * (rowBytes + 1) + 1, y * rowBytes, (y + 1) * rowBytes);
  }
  const idat = zlib.deflateSync(raw, { level: 9 });
  return Buffer.concat([sig, chunk('IHDR', ihdr), chunk('IDAT', idat), chunk('IEND', Buffer.alloc(0))]);
}

// ---- Boot WASM simulator ----
const wasmBytes = fs.readFileSync(WASM_PATH);
const mod = new WebAssembly.Module(wasmBytes);
const inst = new WebAssembly.Instance(mod, {});
const ex = inst.exports;

if (ex.sim_init(44100) !== 0) {
  throw new Error('sim_init(44100) failed');
}
ex.sim_master(900);

const BTN = {
  octm: 0, octp: 1, fx: 2, sel: 3, env: 4, lfo: 5, edit: 6, glo: 7,
  home: 8, save: 9, arp: 10, seq: 11, play: 12, rec: 13,
};
const ENC = {
  select: 0, algo: 1, k1: 2, k2: 3, k3: 4, k4: 5, presets: 6,
};

function stepMs(ms) {
  // 512 frames @ 44100 Hz ≈ 11.61 ms
  const n = Math.max(1, Math.ceil((ms * 44.1) / 512));
  for (let i = 0; i < n; i++) ex.sim_render(512);
}

function tap(btn) {
  ex.sim_button(btn, 1);
  stepMs(60);
  ex.sim_button(btn, 0);
  stepMs(140);
}

function enc(e, steps) {
  ex.sim_enc(e, steps);
  stepMs(140);
}

function cc(num, val) {
  ex.sim_midi(0xB0, num & 0x7F, val & 0x7F);
  stepMs(35);
}

function noteOn(note, vel = 100) {
  ex.sim_midi(0x90, note & 0x7F, vel & 0x7F);
}

function noteOff(note) {
  ex.sim_midi(0x80, note & 0x7F, 0);
}

const R5 = new Uint8Array(32).map((_, i) => Math.round((i * 255) / 31));
const G6 = new Uint8Array(64).map((_, i) => Math.round((i * 255) / 63));

function saveFb(filename) {
  const src = new Uint16Array(ex.memory.buffer, ex.sim_fb(), 240 * 240);
  const scale = 2;
  const W = 240 * scale, H = 240 * scale;
  const rgba = Buffer.alloc(W * H * 4);
  for (let y = 0; y < 240; y++) {
    for (let x = 0; x < 240; x++) {
      const v = src[y * 240 + x];
      const r = R5[(v >> 11) & 31];
      const g = G6[(v >> 5) & 63];
      const b = R5[v & 31];
      for (let dy = 0; dy < scale; dy++) {
        for (let dx = 0; dx < scale; dx++) {
          const o = ((y * scale + dy) * W + (x * scale + dx)) * 4;
          rgba[o] = r;
          rgba[o + 1] = g;
          rgba[o + 2] = b;
          rgba[o + 3] = 255;
        }
      }
    }
  }
  const png = encodePng(W, H, rgba);
  const outPath = path.join(OUT_DIR, filename);
  fs.writeFileSync(outPath, png);
  console.log(`saved ${filename} (${png.length} B)`);
}

// Advance past splash screen (~2.8s)
stepMs(2800);

// Hold a C-minor 7 chord so oscilloscope & voice LEDs are alive in snapshots
const chord = [48, 55, 63, 70];
for (const n of chord) noteOn(n, 100);
stepMs(260);

// 1. HOME 1/2: PERFORM
saveFb('oled-01-perform.png');

// 2. HOME 2/2: FILTER
tap(BTN.home);
cc(108, 6);  // SH101
cc(25, 36);  // Filter LFO
cc(26, 70);  // Key Track
cc(24, 68);  // Env Amt
stepMs(160);
saveFb('oled-02-filter.png');

// 3. EDIT 1/6: OSC CORE
cc(108, 0);
tap(BTN.edit);
stepMs(140);
saveFb('oled-03-osc-core.png');

// 4. EDIT 2/6: OSC 2
tap(BTN.edit);
cc(33, 4);   // MORPH
cc(34, 31);  // +7st
cc(35, 72);  // detune
cc(36, 92);  // OSC 2 level
stepMs(160);
saveFb('oled-04-osc2.png');

// 5. EDIT 3/6: OSC MOD
tap(BTN.edit);
cc(37, 1);   // Hard Sync ON
cc(39, 42);  // FM depth
cc(40, 28);  // Ring mod
cc(109, 84); // OSC 2 Morph Shape
stepMs(160);
saveFb('oled-05-osc-mod.png');

// 6. EDIT 4/6: SUB/NOISE
cc(37, 0); cc(39, 0); cc(40, 0); cc(36, 0);
tap(BTN.edit);
stepMs(140);
saveFb('oled-06-sub-noise.png');

// 7. EDIT 5/6: OSC DRAW
tap(BTN.edit);
cc(107, 1);  // STEP
cc(102, 3);  // 4x
// Adjust a few steps using K3 (step) & K4 (amplitude)
enc(ENC.k3, 2);
enc(ENC.k4, 14);
enc(ENC.k3, 3);
enc(ENC.k4, -12);
enc(ENC.k3, 3);
enc(ENC.k4, 10);
enc(ENC.k3, -5);
stepMs(160);
saveFb('oled-07-osc-draw.png');

// 8. EDIT 6/6: OSC CHOP
cc(107, 0);
tap(BTN.edit);
cc(103, 90); // Overtone
cc(104, 5);  // Comb
stepMs(160);
saveFb('oled-08-osc-chop.png');

// 9. ENV 1/2: ENVELOPE
cc(103, 0);
tap(BTN.env);
stepMs(140);
saveFb('oled-09-env-adsr.png');

// 10. ENV 2/2: ENV / PWM
tap(BTN.env);
stepMs(140);
saveFb('oled-10-env-pwm.png');

// 11. LFO 1/3: LFO
tap(BTN.lfo);
stepMs(140);
saveFb('oled-11-lfo.png');

// 12. LFO 2/3: LFO MOD
tap(BTN.lfo);
stepMs(140);
saveFb('oled-12-lfo-mod.png');

// 13. LFO 3/3: LFO 2
tap(BTN.lfo);
cc(54, 3);   // Target: CUTOFF
cc(55, 65);  // Amt
cc(57, 2);   // Wave: TRI
cc(58, 54);  // Rate
stepMs(160);
saveFb('oled-13-lfo2.png');

// 14. FX 2/3: DELAY (FX 1/3 is FX MIX)
cc(55, 0);
tap(BTN.fx); // 1/3 FX MIX
tap(BTN.fx); // 2/3 DELAY
cc(92, 58);  // Delay Level
cc(90, 12);  // Delay Time (1/8)
stepMs(160);
saveFb('oled-14-fx-delay.png');

// 15. FX 3/3: REVERB
tap(BTN.fx); // 3/3 REVERB
cc(91, 52);  // Reverb Level
cc(89, 96);  // Reverb Time
stepMs(160);
saveFb('oled-15-fx-reverb.png');

// 16. SEL 1/3: STEREO
tap(BTN.sel);
cc(41, 68);  // Spread
cc(42, 18);  // Detune
stepMs(160);
saveFb('oled-16-sel-stereo.png');

// 17. SEL 2/3: ADV SLOT
tap(BTN.sel);
cc(45, 1);   // DIST
cc(46, 45);  // FX Amt
cc(47, 60);  // FX Mix
stepMs(160);
saveFb('oled-17-sel-adv-slot.png');

// 18. SEL 3/3: PHASER
cc(46, 0);
tap(BTN.sel);
cc(53, 6);   // VIRS
cc(43, 65);  // Mix
cc(44, 42);  // Rate
cc(48, 75);  // Mod
stepMs(160);
saveFb('oled-18-sel-phaser.png');

// 19. GLO 1/4: VOICE
cc(43, 0);
tap(BTN.glo);
stepMs(140);
saveFb('oled-19-glo-voice.png');

// 20. GLO 2/4: CHORD
tap(BTN.glo);
cc(80, 3);   // CHORD
cc(85, 15);  // +3 st
cc(86, 19);  // +7 st
cc(87, 22);  // +10 st
stepMs(160);
saveFb('oled-20-glo-chord.png');

// 21. GLO 3/4: GLOBAL
cc(80, 2);
tap(BTN.glo);
stepMs(140);
saveFb('oled-21-glo-global.png');

// 22. GLO 4/4: SYSTEM
tap(BTN.glo);
stepMs(140);
saveFb('oled-22-glo-system.png');

// 23. ARP 1/2: ARPEGGIO
tap(BTN.arp);
enc(ENC.k1, 1); // ARP SW ON
stepMs(200);
saveFb('oled-23-arp.png');
enc(ENC.k1, -1); // ARP SW OFF

// 24. SEQ view
for (const n of chord) noteOff(n);
stepMs(100);
tap(BTN.seq);
stepMs(200);
saveFb('oled-24-seq.png');

console.log('Done: captured 24 OLED snapshots into', OUT_DIR);
