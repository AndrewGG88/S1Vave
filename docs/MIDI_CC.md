# S1Vave V3.0 — Complete MIDI CC Implementation Chart

This document lists every supported MIDI Control Change (CC) for **S1Vave V3.0** (`87` parameters, 100% verified against `firmware/src/obv_params.h`).

---

## 1. Controller & Performance

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **1** | Modulation Wheel | `0–127` | LFO pitch modulation depth (vibrato) |
| **5** | Portamento Time | `0–127` | Glide speed between notes (`0` = fastest / off, `127` = 5000 ms) |
| **7** | Master Volume | `0–127` | Digital patch master output level |
| **17** | LFO Mod Depth | `0–127` | LFO pitch modulation sensitivity |
| **18** | Pitch Bend Sensitivity | `0–24` | Pitch bend wheel range in semitones |
| **31** | Portamento Mode | `0–2` | `0 = OFF`, `1 = ON`, `2 = AUTO` (legato glide) |
| **64** | Sustain / Damper Pedal | `0–127` | `>= 64` holds notes |
| **65** | Portamento Switch | `0–127` | `>= 64` enables portamento |
| **76** | Fine Tune | `0–127` | Master fine tune (`-64..+63`, center = `64`) |
| **77** | Key Transpose | `4–124` | Transpose (`-60..+60` semitones, center = `64`) |
| **80** | Polyphony Mode | `0–3` | `0 = MONO`, `1 = UNISON`, `2 = POLY` (8-voice), `3 = CHORD` |
| **120** | All Sound Off | `0` | Immediately mutes all voices |
| **123** | All Notes Off | `0` | Releases all held notes |

---

## 2. Oscillator Core, DRAW & CHOP

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **14** | Range (Octave) | `0–5` | `0=64'`, `1=32'`, `2=16'`, `3=8'`, `4=4'`, `5=2'` |
| **15** | Pulse Width / PWM Depth | `0–127` | Manual pulse width or ENV/LFO modulation depth |
| **16** | PWM Modulation Source | `0–2` | `0 = ENV`, `1 = MAN`, `2 = LFO` |
| **19** | Square / Pulse Level | `0–127` | Square / Pulse / OSC DRAW level |
| **20** | Sawtooth Level | `0–127` | PolyBLEP sawtooth level |
| **21** | Sub-Oscillator Level | `0–127` | Sub-oscillator level |
| **22** | Sub-Oscillator Type | `0–2` | `0 = -2o.A` (25% asym), `1 = -2oc` (sq), `2 = -1oc` (sq) |
| **23** | Noise Level | `0–127` | Noise generator level |
| **78** | Noise Mode | `0–1` | `0 = PINK`, `1 = WHITE` |
| **102** | OSC DRAW Multiply | `0–31` | Wavetable frequency multiplier (`1x–32x`) |
| **103** | OSC CHOP Overtone | `0–200` | `0` = dry, `100` = fundamental muted, `>100` = phase inverted |
| **104** | OSC CHOP Comb | `0–31` | Comb repetition multiplier (`1x–32x`) |
| **107** | OSC DRAW Switch | `0–2` | `0 = OFF`, `1 = STEP`, `2 = SLOPE` |

---

## 3. Dual-Oscillator (`OSC 2` & Cross-Modulation — New in V3.0)

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **33** | OSC 2 Waveform | `0–4` | `0=SAW`, `1=SQR`, `2=TRI`, `3=SINE`, `4=MORPH` |
| **34** | OSC 2 Semitone | `0–48` | `-24..+24 st` (`24 = 0st`) |
| **35** | OSC 2 Fine Detune | `0–127` | `-50..+50 cents` (`64 = 0c`) |
| **36** | OSC 2 Level | `0–127` | Mixer level (`0 = OFF` for S-1 stock parity) |
| **37** | Hard Sync | `0–1` | OSC 1 resets OSC 2 phase |
| **39** | Linear Cross-FM Depth | `0–127` | OSC 1 modulates OSC 2 frequency (harsh analog clamp > `32`) |
| **40** | Ring Modulation Level | `0–127` | `OSC 1 × OSC 2` level |
| **109** | OSC 2 Morph Shape | `0–127` | Continuous morph (`0=Sine, 32=Tri, 64=Saw, 96=Sqr, 127=Pulse`) |

---

## 4. Filter & Envelope

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **24** | Filter Env Depth | `0–127` | Envelope sweep depth on cutoff |
| **25** | Filter LFO Depth | `0–127` | LFO 1 modulation depth on cutoff |
| **26** | Keyboard Follow | `0–127` | 1V/oct chromatic tracking (`0–100%`) |
| **27** | Filter Bend Sensitivity | `0–24` | Pitch bend wheel modulation on cutoff (semitones) |
| **28** | Amp Envelope Switch | `0–1` | `0 = GATE`, `1 = ENV` |
| **29** | Envelope Trigger Mode | `0–2` | `0 = LFO`, `1 = GATE`, `2 = G+TRG` |
| **30** | Envelope Sustain | `0–127` | Sustain level |
| **71** | Filter Resonance | `0–127` | Resonance with smooth self-oscillation |
| **72** | Envelope Release | `0–127` | Release time (`10 ms – 5.75 s`) |
| **73** | Envelope Attack | `0–127` | Attack time (`1.5 ms – 2.78 s`) |
| **74** | Filter Cutoff | `0–127` | Cutoff frequency (`8 Hz – 20 kHz`) |
| **75** | Envelope Decay | `0–127` | Decay time (`20 ms – 6.5 s`) |
| **108** | Filter Model (`FLT COL`) | `0–6` | `0=S-1`, `1=WARM`, `2=V-DRV`, `3=V-SAT`, `4=BP 12`, `5=HP 12`, `6=SH101` |
| **110** | Analog Warmth | `0–127` | Reserved analog warmth / bass retention slot |

---

## 5. LFO 1 & LFO 2

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **3** | LFO 1 Rate | `0–127` | `0.30–35.76 Hz` or 31 synced note divisions |
| **12** | LFO 1 Waveform | `0–5` | `0=SAW`, `1=IN.SAW`, `2=TRI`, `3=SQR`, `4=RND`, `5=NOISE` |
| **13** | OSC Pitch LFO Depth | `0–127` | Vibrato depth on pitch |
| **54** | LFO 2 Target (`L2 TGT`) | `0–16` | `0=OFF`, `1=FX AMT`, `2=FX MIX`, `3=CUTOFF`, `4=RESO`, `5=PHR MX`, `6=DLY LV`, `7=REV LV`, `8=PITCH`, `9=O2 PTC`, `10=O2 LVL`, `11=OSC FM`, `12=RING`, `13=PWM`, `14=AMP`, `15=PHR FQ`, `16=O2 SHP` |
| **55** | LFO 2 Amount (`L2 AMT`) | `0–100` | Modulation depth |
| **56** | LFO 2 Polarity (`L2 POL`) | `0–1` | `0 = BIP` (`±amt`), `1 = UNI` (`0..+amt`) |
| **57** | LFO 2 Waveform (`L2 WAV`) | `0–5` | `0=SAW`, `1=IN.SAW`, `2=TRI`, `3=SQR`, `4=RND`, `5=NOISE` |
| **58** | LFO 2 Rate (`L2 RTE`) | `0–127` | Free-running LFO 2 rate |
| **79** | LFO 1 Speed Mode | `0–1` | `0 = NORMAL`, `1 = FAST` (audio-rate) |
| **105** | LFO 1 Key Trigger | `0–1` | `0 = OFF`, `1 = ON` (reset phase on note-on) |
| **106** | LFO 1 Tempo Sync | `0–1` | `0 = OFF`, `1 = ON` (31 musical note divisions) |

---

## 6. Stereo, Adv FX Slot, Phaser, Delay, Reverb & Chorus

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **41** | Stereo Spread | `0–100` | Stereo voice width (`0` = mono) |
| **42** | Stereo Detune | `0–50` | Extra unison detune (cents) |
| **43** | Phaser Mix | `0–100` | Wet mix (`0` = off) |
| **44** | Phaser Rate | `0–127` | LFO sweep speed (`~0.18–6.1 Hz`) |
| **45** | Adv FX Mode | `0–1` | `0 = REDUCE` (sample-rate reducer), `1 = DIST` (distortion) |
| **46** | Adv FX Amount | `0–100` | Shared slot intensity (`0` = bypass) |
| **47** | Adv FX Mix | `0–100` | Shared slot dry/wet blend |
| **48** | Phaser Mod Depth | `0–100` | Sweep width |
| **49** | Phaser Feedback | `0–100` | Notch resonance (`CUST` mode) |
| **50** | Phaser Centre Freq | `0–100` | Sweep centre (`CUST` mode) |
| **51** | Phaser Spread | `0–100` | Notch spacing (`CUST` mode) |
| **52** | Phaser Stages | `0–3` | `0=2`, `1=4`, `2=6`, `3=8` stages (`CUST` mode) |
| **53** | Phaser Type Preset | `0–7` | `0=CUST`, `1=P-45`, `2=P-90`, `3=STONE`, `4=P-100`, `5=BI-PH`, `6=VIRS`, `7=DEEP` |
| **89** | Reverb Time | `0–127` | Dattorro tank decay length |
| **90** | Delay Time | `0–127` | Free delay or 16 synced note divisions |
| **91** | Reverb Level | `0–127` | Reverb wet mix |
| **92** | Delay Level | `0–127` | Delay wet mix |
| **93** | Chorus Mode | `0–4` | `0=OFF`, `1=TYPE 1`, `2=TYPE 2`, `3=TYPE 3`, `4=TYPE 4` |

---

## 7. Chord Memory

| CC # | Parameter | Range | Values / Description |
| :---: | :--- | :---: | :--- |
| **81** | Chord Voice 2 Switch | `0–1` | `0 = OFF`, `1 = ON` |
| **82** | Chord Voice 3 Switch | `0–1` | `0 = OFF`, `1 = ON` |
| **83** | Chord Voice 4 Switch | `0–1` | `0 = OFF`, `1 = ON` |
| **85** | Chord Voice 2 Key Shift | `0–24` | `-12..+12 st` (`12 = 0`) |
| **86** | Chord Voice 3 Key Shift | `0–24` | `-12..+12 st` (`12 = 0`) |
| **87** | Chord Voice 4 Key Shift | `0–24` | `-12..+12 st` (`12 = 0`) |
