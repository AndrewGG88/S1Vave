/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Patrick F. Kellogg
 *
 * FM-1 Big Screen's panel: Big Knobs, Key Lights and the remote presses, beside the screen mirror (screen_mirror.c),
 * by aikellogg.com/#/make-big-screen. It needs from the firmware: fm1_ms, fm1_in / fm1__lock / FM1_NENC (the knobs),
 * fm1_led / FM1_KEYMAP / FM1_NCOL (the lights), FM1BS_SEND(m, n) (one SysEx message out, 0 = sent, never waiting),
 * FM1BS_LISTENING (an app is asking), and, for the presses, fm1bs_held_raw[] ORed into the key scan (fm1__keys).
 *
 * Big Knobs (host -> FM-1): F0 7D 'F' 'S' 04 e n F7 turns encoder e (0 SELECT, 1 ALGORITHM, 2..5 KNOB 1..4, 6 PRESETS)
 *   n clicks (7-bit signed), as if turned by hand; F0 7D 'F' 'S' 06 lo hi F7 sets MASTER (0..1023) until the real knob moves.
 * Remote panel (host -> FM-1): F0 7D 'F' 'S' 07 id down F7 presses or lets go of button or key id (FM1_KEYMAP's ids),
 *   into the scan before its debounce; everything let go when the app stops asking.
 * Key Lights (FM-1 -> host): F0 7D 'F' 'S' 05 k0 k1 k2 k3 b0 b1 [g0 g1 g2 g3 h0 h1] F7: the lit keys and buttons,
 *   then the glowing ones (FM1BS_GLOW), when they change (at most every 20 ms) and once a second.
 * Screen brightness (FM1BS_PIC, or the older FM1BS_DIM, both ways): F0 7D 'F' 'S' 0B v F7 from the app sets it (v 1..16
 *   sixteenths of the light; 0 only asks), and the FM-1 answers F0 7D 'F' 'S' 0B level F7. A firmware without it
 *   never answers: the app offers none.
 * Volume Clamping (FM1BS_VOLCLAMP: SLOOP Big Screen's kid-safe volume cap, volcap.c), both ways: F0 7D 'F' 'S' 0F v F7
 *   from the app sets it (v 10..99 %; 0 or 100..127 OFF; 1..9 the lowest, 10), F0 7D 'F' 'S' 0F F7 only asks; the FM-1
 *   answers F0 7D 'F' 'S' 0F v F7 (v 0 OFF, 10..99 clamping on), and says it again whenever it changes (the ENV + LFO
 *   combination on the FM-1 too) while an app is listening. A firmware without it never answers: the app offers none.
 */
#ifndef FM1BS_DIM
#define FM1BS_DIM 0
#endif
#ifndef FM1BS_PIC
#define FM1BS_PIC 0
#endif
#if FM1BS_PIC
/* The screen's brightness by its PICTURE (FM1BS_PIC): every pixel drawn darker on its way to the LCD (the patch's lcd
 * wrappers: fm1bs_pic_c, fm1bs_pic_row), the backlight left full. Any level, no flicker, nothing to latch: blinking the
 * backlight can't (the FM-1's driver holds it lit through short gaps and latches off on long ones: measured
 * 2026-12-10, "25%" gave ~70% of the light). fm1bs_pic 1..16 = that many 16ths of the light: the RGB values scaled
 * by its 1/2.2 power (the LCD's gamma). FM-1 Big Screen still gets the picture as drawn. */
static volatile uint8_t fm1bs_pic = 16u;
static uint8_t fm1bs_pic_made;                    /* the level the tables were made for */
static uint8_t fm1bs_lut5[32], fm1bs_lut6[64];
static uint16_t fm1bs_pic_buf[2][240];            /* two rows: one may still go out by DMA while the next is made */
static uint8_t fm1bs_pic_half;
static const uint16_t fm1bs_pic_scale[17] = {    /* 4096 * (n/16)^(1/2.2) */
    0, 1167, 1594, 1916, 2176, 2397, 2593, 2770, 2933, 3083, 3224, 3357, 3482, 3601, 3714, 3823, 4096};
static void fm1bs_pic_tables(void)
{
    uint32_t i, k = fm1bs_pic_scale[fm1bs_pic];
    for (i = 0; i < 32u; i++)
        fm1bs_lut5[i] = (uint8_t)((i * k + 2048u) >> 12);
    for (i = 0; i < 64u; i++)
        fm1bs_lut6[i] = (uint8_t)((i * k + 2048u) >> 12);
    fm1bs_pic_made = fm1bs_pic;
}
static uint16_t fm1bs_pic_c(uint16_t c)          /* a colour in RGB565 order */
{
    if (fm1bs_pic >= 16u)
        return c;
    if (fm1bs_pic_made != fm1bs_pic)
        fm1bs_pic_tables();
    return (uint16_t)(fm1bs_lut5[c >> 11] << 11 | fm1bs_lut6[(c >> 5) & 63u] << 5 | fm1bs_lut5[c & 31u]);
}
#ifndef FM1BS_FX
#define FM1BS_FX 0
#endif
#if FM1BS_FX
/* TEST / DEMO (FM1BS_FX): "Aurora", the picture's other use: F0 7D 'F' 'S' 0E mode F7 (0 off, 1 aurora + stars).
 * Every pixel on its way to the LCD (the same wrappers as the brightness) gets the brighter of itself and the sky:
 * curtains of light (green at their foot, violet higher up) swaying along a curve, and twinkling stars where it's dark.
 * The screen is drawn again about 8 times a second while it runs (fm1bs_redraw). */
static volatile uint8_t fm1bs_fx;
static uint8_t fm1bs_fx_t, fm1bs_fx_curve[240], fm1bs_fx_amp[240];
static uint32_t fm1bs_fx_at;
static const int8_t fm1bs_sin[64] = {          /* a quarter wave is enough: sin(i * 2pi / 256) * 127, i 0..63 */
    0, 3, 6, 9, 12, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46, 49, 51, 54, 57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83,
    85, 88, 90, 92, 94, 96, 98, 100, 102, 104, 106, 107, 109, 111, 112, 113, 115, 116, 117, 118, 120, 121, 122, 122,
    123, 124, 125, 125, 126, 126, 126, 127, 127, 127};
static int32_t fm1bs_sinv(uint32_t i)
{
    i &= 255u;
    if (i < 64u) return fm1bs_sin[i];
    if (i < 128u) return fm1bs_sin[127u - i];
    if (i < 192u) return -fm1bs_sin[i - 128u];
    return -fm1bs_sin[255u - i];
}
static void fm1bs_fx_frame(void)               /* this frame's curtains: their foot (y) and strength, per column */
{
    uint32_t x, t = fm1bs_fx_t;
    for (x = 0; x < 240u; x++) {
        int32_t y = 150 + (fm1bs_sinv(x + t * 2u) * 28 >> 7) + (fm1bs_sinv(x * 3u - t * 3u) * 12 >> 7);
        int32_t a = 150 + (fm1bs_sinv(x * 2u + t * 5u) * 70 >> 7) + (fm1bs_sinv(x * 7u - t) * 35 >> 7);
        fm1bs_fx_curve[x] = (uint8_t)(y < 0 ? 0 : y > 239 ? 239 : y);
        fm1bs_fx_amp[x] = (uint8_t)(a < 0 ? 0 : a > 255 ? 255 : a);
    }
}
static uint32_t fm1bs_fx_px(uint32_t v, uint32_t x, uint32_t y)   /* v: RGB565; the sky's colour added under it */
{
    uint32_t r = v >> 11, g = (v >> 5) & 63u, b = v & 31u, sr = 0, sg = 0, sb = 0, h;
    int32_t d = (int32_t)fm1bs_fx_curve[x] - (int32_t)y;        /* how far above the curtain's foot */
    if (d > -6 && d < 90) {
        uint32_t a = fm1bs_fx_amp[x], k = d < 0 ? (uint32_t)(6 + d) * 40u : d < 8 ? 255u : 255u - (uint32_t)(d - 8) * 3u;
        k = k * a >> 8;                                          /* 0..255 */
        sg = (d < 50 ? 50u - (uint32_t)(d < 0 ? 0 : d) / 2u + 13u : 14u) * k >> 8;   /* green at the foot */
        sr = (d > 30 ? (uint32_t)(d - 30) / 3u : 0u) * k >> 8;                       /* violet higher up */
        sb = (d > 20 ? 8u + (uint32_t)(d - 20) / 4u : 6u) * k >> 8;
    }
    h = (x * 73856093u) ^ (y * 19349663u);
    h ^= h >> 13;
    if ((h & 1023u) < 3u) {                                      /* a star: twinkles on its own beat */
        int32_t s = 14 + (fm1bs_sinv((h >> 10) + fm1bs_fx_t * (4u + ((h >> 20) & 3u))) * 14 >> 7);
        uint32_t w = (uint32_t)(s < 0 ? 0 : s);
        sr = sr > w ? sr : w, sg = sg > w * 2u ? sg : w * 2u, sb = sb > w ? sb : w;
    }
    if (sr > 31u) sr = 31u;
    if (sg > 63u) sg = 63u;
    if (sb > 31u) sb = 31u;
    r = r > sr ? r : sr, g = g > sg ? g : sg, b = b > sb ? b : sb;
    return r << 11 | g << 5 | b;
}
#endif

/* one row, byte-swapped as the LCD takes it (px: the same; NULL: the colour c, RGB565), at x, y: the sky under it
 * (FM1BS_FX), then darker (the brightness) */
static const uint16_t *fm1bs_pic_px(const uint16_t *px, uint16_t c, uint32_t w, uint32_t x, uint32_t y)
{
    uint16_t *b = fm1bs_pic_buf[fm1bs_pic_half ^= 1u];
    uint32_t i;
    if (fm1bs_pic_made != fm1bs_pic)
        fm1bs_pic_tables();
    for (i = 0; i < w; i++) {
        uint32_t v = px ? (uint16_t)((px[i] >> 8) | (px[i] << 8)) : c;
#if FM1BS_FX
        if (fm1bs_fx)
            v = fm1bs_fx_px(v, x + i, y);
#endif
        v = (uint32_t)fm1bs_lut5[v >> 11] << 11 | (uint32_t)fm1bs_lut6[(v >> 5) & 63u] << 5 | fm1bs_lut5[v & 31u];
        b[i] = (uint16_t)((v >> 8) | (v << 8));
    }
    (void)x, (void)y;
    return b;
}
static const uint16_t *fm1bs_pic_row(const uint16_t *px, uint32_t w, uint32_t x, uint32_t y)
{
    return fm1bs_pic_px(px, 0, w, x, y);
}
#if FM1BS_FX
static const uint16_t *fm1bs_fx_fill(uint16_t c, uint32_t x, uint32_t y, uint32_t w)
{
    return fm1bs_pic_px(0, c, w, x, y);
}
#endif
#endif
#if FM1BS_DIM || FM1BS_PIC
static volatile uint8_t fm1bs_bl_answer;          /* 1: the app asked for the brightness, the answer is due */
#endif
#if FM1BS_DIM
/* The backlight (PA2, active low) lit on `level` of every 16 ticks of the firmware's 10 kHz TIMER5 scan
 * (fm1bs_bl_tick, called first in its IRQ), the ticks taken in bit-reversed order so the lit ones are spread evenly:
 * dark at most 3 ticks (0.3 ms) running at level 4. The FM-1's backlight driver latches off when dark for over
 * ~0.5 ms, until a power-off, so: no level under 4, and wherever the tick stops it is lit first (the patch puts
 * fm1bs_bl_on in fm1_irq_off and the flash's irq_save). The same scheme as fm1-base's plat_backlight (Charles
 * Vestal). Full (16) at every start; kept when the app stops asking. */
/* fm1bs_bl_on / fm1bs_bl_dark: fm1bs_bl.h (hal/, added by the patch: the register lives there) */
static volatile uint8_t fm1bs_bl = 16u;
static uint8_t fm1bs_bl_t, fm1bs_bl_full;
#ifdef FM1BS_DIM_TEST
/* TEST ONLY (FM1BS_DIM_TEST): F0 7D 'F' 'S' 0C a b F7: lit a ticks, dark b ticks (b 1..4: never over 0.4 ms
 * dark); a = 0: back to the level. F0 7D 'F' 'S' 0D n us F7: from full, n short dark pulses of us microseconds
 * (1..100) 60 us apart, then lit (does the driver step down per pulse?). Answers F0 7D 'F' 'S' 0C mode a b F7. */
static volatile uint8_t fm1bs_bt_mode, fm1bs_bt_on, fm1bs_bt_off, fm1bs_bt_n, fm1bs_bt_us, fm1bs_bt_answer;
#endif
static void fm1bs_bl_tick(void)
{
#ifdef FM1BS_DIM_TEST
    if (fm1bs_bt_mode == 1) {
        fm1bs_bl_full = 0;
        fm1bs_bl_t = (uint8_t)(fm1bs_bl_t + 1u >= (uint32_t)fm1bs_bt_on + fm1bs_bt_off ? 0u : fm1bs_bl_t + 1u);
        if (fm1bs_bl_t < fm1bs_bt_on)
            fm1bs_bl_on();
        else
            fm1bs_bl_dark();
        return;
    }
    if (fm1bs_bt_mode == 2)
        return;                                   /* the main loop sends the pulses (fm1bs_panel_service) */
#endif
    static const uint8_t rev[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
    uint32_t lv = fm1bs_bl;
    if (lv >= 16u) {
        if (!fm1bs_bl_full) {
            fm1bs_bl_on();
            fm1bs_bl_full = 1;
        }
        return;
    }
    fm1bs_bl_full = 0;
    fm1bs_bl_t = (uint8_t)((fm1bs_bl_t + 1u) & 15u);
    if (rev[fm1bs_bl_t] < lv)
        fm1bs_bl_on();
    else
        fm1bs_bl_dark();
}
#endif
#if defined(FM1BS_HELD)
#ifndef FM1BS_MIN_PRESS_MS
#define FM1BS_MIN_PRESS_MS 50u
#endif
static uint16_t fm1bs_down_at[16];               /* when each column's last app press came in (ms, low 16 bits) */
static uint8_t fm1bs_up_due[16];                 /* app releases waiting for FM1BS_MIN_PRESS_MS */
#endif
#ifndef FM1BS_LISTENING
#define FM1BS_LISTENING sm_on()
#endif
#ifdef FM1BS_VOLCLAMP
/* FM1BS_VOLCLAMP_GET(): the cap now (0 OFF, 10..99); FM1BS_VOLCLAMP_SET(v): the app's v, in the main loop */
static volatile uint8_t fm1bs_vc_set;            /* 0x80 | v: the app set it, to be taken in the main loop */
static volatile uint8_t fm1bs_vc_answer;         /* 1: the app asked (or set): the answer is due */
static uint8_t fm1bs_vc_said = 0xFFu;            /* the value last sent (0xFF: none yet) */
#endif
#ifndef FM1BS_MASTER
#define FM1BS_MASTER 0
#endif

/* ---- Big Knobs: clicks from the app, added to the encoders' own count in the main loop (as the scan would) */
static volatile int8_t fm1bs_turns[8];
/* 1 when it was a Big Knobs / remote press message (taken); 0 for anything else */
static int fm1bs_panel_sysex(const uint8_t *m, unsigned n)
{
#ifdef FM1BS_DIM_TEST
    if (n == 8u && (m[4] == 0x0Cu || m[4] == 0x0Du) && m[7] == 0xF7u) {
        uint32_t mode = m[4] == 0x0Cu ? 1u : 2u, a = m[5], b = m[6];
        if (mode == 1u && a >= 1u && a <= 15u && b >= 1u && b <= 4u) {
            fm1bs_bt_on = (uint8_t)a, fm1bs_bt_off = (uint8_t)b, fm1bs_bl_t = 0, fm1bs_bt_mode = 1;
        } else if (mode == 2u && a >= 1u && a <= 32u && b >= 1u && b <= 100u) {
            fm1bs_bt_mode = 2;
            fm1bs_bl_on();
            fm1bs_bt_n = (uint8_t)a, fm1bs_bt_us = (uint8_t)b;
        } else {
            fm1bs_bt_mode = 0, fm1bs_bl_full = 0;
        }
        fm1bs_bt_answer = 1;
        return 1;
    }
#endif
#if FM1BS_PIC && FM1BS_FX
    if (n == 7u && m[4] == 0x0Eu && m[6] == 0xF7u) {   /* the sky: 0 off, 1 aurora + stars (TEST / DEMO) */
        fm1bs_fx = (uint8_t)(m[5] ? 1u : 0u);
        fm1bs_fx_frame();
        fm1bs_redraw();
        return 1;
    }
#endif
#if FM1BS_DIM || FM1BS_PIC
    if (n == 7u && m[4] == 0x0Bu && m[6] == 0xF7u) {
        uint32_t v = m[5] & 127u;
#if FM1BS_PIC
        if (v && v != fm1bs_pic) {
            fm1bs_pic = (uint8_t)(v > 16u ? 16u : v);
            fm1bs_redraw();                       /* the whole screen again, at the new level */
        }
#else
        if (v)
            fm1bs_bl = (uint8_t)(v > 16u ? 16u : v < 4u ? 4u : v);
#endif
        fm1bs_bl_answer = 1;
        return 1;
    }
#endif
#ifdef FM1BS_VOLCLAMP
    if (m[4] == 0x0Fu && ((n == 6u && m[5] == 0xF7u) || (n == 7u && m[6] == 0xF7u))) {
        if (n == 7u)
            fm1bs_vc_set = (uint8_t)(0x80u | (m[5] & 127u));   /* (the main loop takes it: the screen, the settings) */
        fm1bs_vc_answer = 1;
        return 1;
    }
#endif
    if (n == 8u && m[4] == 4u && m[7] == 0xF7u) {
        int32_t d = m[6] & 127u;
        if (d >= 64)
            d -= 128;
        if (m[5] < 8u)
            fm1bs_turns[m[5]] = (int8_t)(fm1bs_turns[m[5]] + d);
        return 1;
    }
#if FM1BS_MASTER
    if (n == 8u && m[4] == 6u && m[7] == 0xF7u) {
        fm1bs_master = (int32_t)(m[5] & 127u) | (int32_t)(m[6] & 127u) << 7;
        if (fm1bs_master > 1023)
            fm1bs_master = 1023;
        fm1bs_master_pot = -1;                       /* the real knob's place now: moving it takes over again */
        return 1;
    }
#endif
#if defined(FM1BS_HELD) && defined(FM1_NKEY)
    if (n == 8u && m[4] == 7u && m[7] == 0xF7u) {
        uint32_t c, r;
        for (c = 0; c < FM1_NCOL; c++)
            for (r = 1; r < 5u; r++)
                if (m[5] < 41u && FM1_KEYMAP[r][c] == (int8_t)m[5]) {
                    if (m[6]) {
                        fm1bs_held_raw[c] = (uint8_t)(fm1bs_held_raw[c] | 1u << r);
                        fm1bs_down_at[c] = (uint16_t)fm1_ms;
                        fm1bs_up_due[c] = (uint8_t)(fm1bs_up_due[c] & ~(1u << r));
                    } else if ((uint16_t)((uint16_t)fm1_ms - fm1bs_down_at[c]) < FM1BS_MIN_PRESS_MS) {
                        fm1bs_up_due[c] = (uint8_t)(fm1bs_up_due[c] | 1u << r);   /* released too soon: let go later */
                    } else {
                        fm1bs_held_raw[c] = (uint8_t)(fm1bs_held_raw[c] & ~(1u << r));
                    }
                }
        return 1;
    }
#endif
    return 0;
}

static void fm1bs_knobs(void)
{
#if defined(FM1_NENC) && !defined(FM1BS_NO_KNOBS)
    uint32_t e;
    for (e = 0; e < FM1_NENC && e < 8u; e++)
        if (fm1bs_turns[e]) {
            uint32_t k = fm1__lock();
            int32_t d = fm1bs_turns[e];
            fm1bs_turns[e] = 0;
            fm1_in.enc_steps[e] = (int16_t)(fm1_in.enc_steps[e] + d);
            fm1__unlock(k);
        }
#endif
}

/* ---- Key Lights: the lit LEDs to the app (fm1_led: a packed row byte per column; FM1_KEYMAP: ids) */
static void fm1bs_lights(void)
{
#if defined(FM1_NCOL) && defined(FM1_NKEY) && !defined(FM1BS_NO_LIGHTS)
    static uint32_t sent_at, last_k = 0xFFFFFFFFu, last_b = 0xFFFFFFFFu, last_gk, last_gb;
    uint32_t c, r, keys = 0, btns = 0, gk = 0, gb = 0, n = 12u;
    uint8_t m[18];
    if (!FM1BS_LISTENING || fm1_ms - sent_at < 20u)
        return;
    for (c = 0; c < FM1_NCOL; c++)
        for (r = 1; r < 5u; r++) {
            int32_t id = FM1_KEYMAP[r][c];
            uint32_t lit = (fm1_led[c] >> r) & 1u, glow = 0;
#ifdef FM1BS_GLOW
            glow = !lit && ((FM1BS_GLOW(c)) >> r & 1u);
#endif
            if (id < 0 || !(lit | glow))
                continue;
            if (id < 14) {
                if (lit) btns |= 1u << id; else gb |= 1u << id;
            } else if (id < 41) {
                if (lit) keys |= 1u << (id - 14); else gk |= 1u << (id - 14);
            }
        }
    if (keys == last_k && btns == last_b && gk == last_gk && gb == last_gb && fm1_ms - sent_at < 1000u)
        return;
    m[0] = 0xF0; m[1] = 0x7D; m[2] = 'F'; m[3] = 'S'; m[4] = 5;
    m[5] = keys & 127u; m[6] = keys >> 7 & 127u; m[7] = keys >> 14 & 127u; m[8] = keys >> 21 & 127u;
    m[9] = btns & 127u; m[10] = btns >> 7 & 127u; m[11] = 0xF7;
#ifdef FM1BS_GLOW
    m[11] = gk & 127u; m[12] = gk >> 7 & 127u; m[13] = gk >> 14 & 127u; m[14] = gk >> 21 & 127u;
    m[15] = gb & 127u; m[16] = gb >> 7 & 127u; m[17] = 0xF7;
    n = 18u;
#endif
    if (FM1BS_SEND(m, n) == 0) {
        last_k = keys;
        last_b = btns;
        last_gk = gk;
        last_gb = gb;
        sent_at = fm1_ms;
    }
#endif
}


/* every main-loop pass: the knobs' clicks in, the lights out, the presses let go when the app has gone */
static void fm1bs_panel_service(void)
{
    fm1bs_knobs();
    fm1bs_lights();
#if FM1BS_PIC && FM1BS_FX
    if (fm1bs_fx && fm1_ms - fm1bs_fx_at >= 125u) {   /* the sky moves: about 8 frames a second */
        fm1bs_fx_at = fm1_ms;
        fm1bs_fx_t++;
        fm1bs_fx_frame();
        fm1bs_redraw();
    }
#endif
#ifdef FM1BS_DIM_TEST
    if (fm1bs_bt_mode == 2 && fm1bs_bt_n) {
        uint32_t k;
        fm1_delay_us(200u);
        for (k = 0; k < fm1bs_bt_n; k++) {
            fm1bs_bl_dark();
            fm1_delay_us(fm1bs_bt_us);
            fm1bs_bl_on();
            fm1_delay_us(60u);
        }
        fm1bs_bt_n = 0;
    }
    if (fm1bs_bt_answer) {
        uint8_t m[9] = {0xF0, 0x7D, 'F', 'S', 0x0C, fm1bs_bt_mode, fm1bs_bt_on, fm1bs_bt_off, 0xF7};
        if (FM1BS_SEND(m, 9u) == 0)
            fm1bs_bt_answer = 0;
    }
#endif
#ifdef FM1BS_VOLCLAMP
    {   /* Volume Clamping: the app's setting taken; the answer, and the cap again whenever it changes */
        uint32_t v = fm1bs_vc_set, now;
        if (v) {
            fm1bs_vc_set = 0;
            FM1BS_VOLCLAMP_SET(v & 127u);
        }
        now = FM1BS_VOLCLAMP_GET();
        if (fm1bs_vc_answer || (now != fm1bs_vc_said && (FM1BS_LISTENING))) {
            uint8_t m[7] = {0xF0, 0x7D, 'F', 'S', 0x0F, (uint8_t)now, 0xF7};
            if (FM1BS_SEND(m, 7u) == 0) {
                fm1bs_vc_answer = 0;
                fm1bs_vc_said = (uint8_t)now;
            }
        }
    }
#endif
#if FM1BS_DIM || FM1BS_PIC
    if (fm1bs_bl_answer) {
#if FM1BS_PIC
        uint8_t m[7] = {0xF0, 0x7D, 'F', 'S', 0x0B, fm1bs_pic, 0xF7};
#else
        uint8_t m[7] = {0xF0, 0x7D, 'F', 'S', 0x0B, fm1bs_bl, 0xF7};
#endif
        if (FM1BS_SEND(m, 7u) == 0)
            fm1bs_bl_answer = 0;
    }
#endif
#ifdef FM1BS_HELD
    {   /* a press read and released at once (the main loop was busy, e.g. sending the whole screen): kept down
         * FM1BS_MIN_PRESS_MS, so the key scan and its debounce always see it */
        uint32_t c;
        for (c = 0; c < FM1_NCOL; c++)
            if (fm1bs_up_due[c] && (uint16_t)((uint16_t)fm1_ms - fm1bs_down_at[c]) >= FM1BS_MIN_PRESS_MS) {
                fm1bs_held_raw[c] = (uint8_t)(fm1bs_held_raw[c] & ~fm1bs_up_due[c]);
                fm1bs_up_due[c] = 0;
            }
    }
    if (!(FM1BS_LISTENING)) {
        uint32_t c;
        for (c = 0; c < FM1_NCOL; c++)
            fm1bs_held_raw[c] = 0, fm1bs_up_due[c] = 0;
    }
#endif
}
