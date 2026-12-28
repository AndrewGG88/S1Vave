# FM-1 Big Screen in S1VAVE

FM-1 builds of S1VAVE can send their screen over USB to the free FM-1 Big Screen app (Mac, Windows, Linux,
Android, iOS), formerly known as FM-1 Mirror. The FM-1 sends nothing until a viewer asks (about once a second),
and stops when it goes away. SMK-37 builds are unchanged.

## What this branch adds

1. **Big Screen version 2** (David Konsumer's `bigscreen.h`, MIT): the screen goes out as packed RECT messages
   with a small colour cache, plus a SYNC when a frame is done. Older viewers that say version 1 still get
   version 1. Code: `firmware/src/screen_mirror.c` (the same file SLOOP's Big Screen build uses).
2. **Skip unchanged rows**: S1VAVE redraws about five whole screens a second while it plays, but under 2% of
   those pixels change. Each screen row remembers its last 4 pieces sent (x, width, a checksum); a piece the
   viewer already has is skipped, a piece sent forgets the ones it overlaps, and a full redraw (a new viewer,
   or rows dropped) forgets them all, so the viewer never keeps an old picture. 7.5 KB of RAM.
   Code: `firmware/src/fm1bs_mirror.c` (`FM1BS_SKIP`, 1 by default; 0 turns it off).

## Measured on an FM-1 (same sound, same bassline)

| | sitting still | bassline playing |
|---|---|---|
| version 1 (PR #21) | 6.9 KB/s | 94 KB/s |
| version 2 | 5.8 KB/s | 69 KB/s |
| version 2 + skip | nothing (1.3 KB/s incl. the first full screen) | 6.0 KB/s |

About 16 times less while playing. Checked: the screen rebuilt from what the FM-1 sent matches the real screen,
and knob changes show up in the app at once.

Videos: S1VAVE on FM-1 Big Screen (https://youtu.be/o8x_vMJop6w, en español https://youtu.be/ybm3ld7YCD4) and
the side-by-side comparison, Big Screen: 16 times less (https://youtu.be/de2LiwWndVs, en español
https://youtu.be/kLDjJTrZ-9c).

## S1VAVE V3.0

V3.0 leaves less free RAM (the CPU1 stacks), so the Big Screen queue is 3 KB (was 6) and the USB SysEx queue 256
entries (was 512). The numbers above were measured on V2.0.1; V3.0 is built but not yet measured on an FM-1.

## Build

`sh build.sh` from the repository root (FM-1 target). Big Screen code: `firmware/src/fm1bs_mirror.c`,
`fm1bs_panel.c` (Big Knobs, Key Lights, the app's button presses), `screen_mirror.c`, and the hook in `lcd.c`.
