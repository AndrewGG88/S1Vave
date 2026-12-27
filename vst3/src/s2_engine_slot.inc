/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Andrew GG — S2Vave Native JUCE VST3 */
/* Instantiates one fully isolated S2Vave fixed-point DSP engine slot.
 * Wraps the untouched S2Vave obv_*.h headers verbatim under MSVC C11. */

#ifndef S2_SLOT_ID
#error "S2_SLOT_ID must be defined before including s2_engine_slot.inc"
#endif

#define S2_CAT2(a, b) a##b
#define S2_CAT(a, b)  S2_CAT2(a, b)

#ifdef _MSC_VER
#include <intrin.h>
#ifndef __attribute__
#define __attribute__(x)
#endif
#define RING_PUBLISH() _ReadWriteBarrier()
#pragma warning(disable: 4244 4267 4305 4018 4146 4100 4189 4505)
#endif
#ifndef RING_PUBLISH
#define RING_PUBLISH() __atomic_thread_fence(__ATOMIC_RELEASE)
#endif

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#include "s2_vtable.h"

static uint32_t obv_fs = 48000u, fx_fs = 48000u;
#define FS obv_fs
#define HALF_FRAMES 256u
#define NBLOB 8u

/* engine_ready is the single non-static symbol inside obv_engine.h; give each slot its own copy. */
#define engine_ready S2_CAT(s2_engine_ready_, S2_SLOT_ID)

#include "obv_tables.h"
#include "obv_dsp.h"
#include "obv_params.h"
#include "obv_patches.h"
#include "obv_fx.h"
#include "obv_engine.h"
#include "obv_seq.h"

/* ---- 99-slot bank & 8 pattern slots ---- */
static patch_t  g_bank[NPROG];
static uint8_t  g_bank_used[NPROG];
static int16_t  g_bank_draw[NPROG][16];
static uint16_t g_bank_chop[NPROG][4];
static uint8_t  g_bank_wave_used[NPROG];
static pattern_t g_pat_slots[NPAT];
static int g_prog = 0;
static int g_pat_idx = 0;
static int g_inited = 0;
static int g_desync_on = 0;
static int g_desync_copy = 0;
static uint8_t g_cc_map[128];

/* ---- Exact 64-sample FIFO matching vibe-fm-sdk-main/firmwares/s2vave/main.c ---- */
#define S2_ENG_BLOCK 64u
static int32_t  g_eng_tmp[2u * S2_ENG_BLOCK];
static float    g_eng_l[S2_ENG_BLOCK];
static float    g_eng_r[S2_ENG_BLOCK];
static uint32_t g_eng_pos = 0, g_eng_end = 0;

/* ---- Exact 80-parameter table matching vibe-fm-sdk-main/firmwares/s2vave/s1_daw.h ---- */
#define DAW_MAX (NPARAM + 16)
#define P_PRESET_PARAM   (NPARAM)
#define P_ARP_ON_PARAM   (NPARAM + 1)
#define P_ARP_HOLD_PARAM (NPARAM + 2)
#define P_ARP_TYPE_PARAM (NPARAM + 3)
#define P_ARP_RATE_PARAM (NPARAM + 4)
#define P_SEQ_PLAY_PARAM (NPARAM + 5)

static const char *const ONOFF[2] = {"OFF", "ON"};
static const char *const O2_CHOICES[6] = {"SAW", "SQR", "TRI", "SINE", "MORPH", 0};
static const char *g_prog_names[NPROG + 1];
static char g_prog_name_buf[NPROG][24];

typedef struct {
    s2_param_info_t info;
    uint8_t pi;
} daw_entry_t;

static daw_entry_t g_daw[DAW_MAX];
static int g_daw_n = 0;

static void slot_load_prog(int slot);
static void slot_get_prog_name(int slot, char out[10]);

static float daw_param_offset(uint32_t p)
{
    if (p == P_TRANSPOSE) return 64.0f;
    if (PDEF[p].kind == K_SEMI2) return 24.0f;
    if (PDEF[p].kind == K_CENT) return 64.0f;
    if (PDEF[p].kind == K_SEMI) return 12.0f;
    if (p == P_FINE_TUNE || PDEF[p].kind == K_BIP) return 64.0f;
    return 0.0f;
}

static float daw_param_scale(uint32_t p)
{
    return PDEF[p].kind == K_CENT ? (50.0f / 64.0f) : 1.0f;
}

static const char *param_id(uint32_t p)
{
    switch (p) {
    case P_RANGE: return "range";
    case P_PULSE_LVL: return "pulse_lvl";
    case P_SAW_LVL: return "saw_lvl";
    case P_SUB_LVL: return "sub_lvl";
    case P_SUB_TYPE: return "sub_type";
    case P_NOISE_LVL: return "noise_lvl";
    case P_NOISE_MODE: return "noise_mode";
    case P_FINE_TUNE: return "fine_tune";
    case P_PWM_SRC: return "pwm_src";
    case P_PWM_DEPTH: return "pwm_depth";
    case P_DRAW_SW: return "draw_sw";
    case P_DRAW_MULT: return "draw_mult";
    case P_CHOP_OVTN: return "chop_ovtn";
    case P_CHOP_COMB: return "chop_comb";
    case P_CUTOFF: return "cutoff";
    case P_RESO: return "reso";
    case P_FENV_AMT: return "fenv_amt";
    case P_FLFO_AMT: return "flfo_amt";
    case P_KEYTRK: return "key_follow";
    case P_FLT_BEND: return "filter_bend";
    case P_FLT_COLOR: return "flt_color";
    case P_OSC2_SHAPE: return "osc2_shape";
    case P_WARMTH: return "warmth";
    case P_ATTACK: return "attack";
    case P_DECAY: return "decay";
    case P_SUSTAIN: return "sustain";
    case P_RELEASE: return "release";
    case P_AMP_MODE: return "amp_mode";
    case P_ENV_TRG: return "env_trg";
    case P_LFO_RATE: return "lfo_rate";
    case P_LFO_WAVE: return "lfo_wave";
    case P_LFO_SYNC: return "lfo_sync";
    case P_LFO_TRIG: return "lfo_trig";
    case P_LFO_MODE: return "lfo_mode";
    case P_LFO_PITCH: return "lfo_pitch";
    case P_MOD_DEPTH: return "mod_depth";
    case P_OSC_BEND: return "osc_bend";
    case P_RISER_MODE: return "riser_mode";
    case P_RISER_RESO: return "riser_reso";
    case P_RISER_SHAPE: return "riser_shape";
    case P_RISER_LVL: return "riser_lvl";
    case P_DLY_LVL: return "dly_lvl";
    case P_DLY_TIME: return "dly_time";
    case P_DLY_FB: return "dly_fb";
    case P_DLY_SYNC: return "dly_sync";
    case P_REV_LVL: return "rev_lvl";
    case P_REV_TIME: return "rev_time";
    case P_REV_TYPE: return "rev_type";
    case P_REV_PRE: return "rev_pre";
    case P_CHO_MODE: return "cho_mode";
    case P_POLY_MODE: return "poly_mode";
    case P_PORTA_MODE: return "porta_mode";
    case P_PORTA_TIME: return "porta_time";
    case P_PORTA_SW: return "porta_sw";
    case P_TRANSPOSE: return "transpose";
    case P_VOLUME: return "volume";
    case P_SPREAD: return "spread";
    case P_DETUNE: return "detune";
    case P_PHASER_MIX: return "phaser_mix";
    case P_FX_MODE: return "fx_mode";
    case P_FX_AMT: return "fx_amt";
    case P_FX_MIX: return "fx_mix";
    case P_CHORD_SW2: return "chord_sw2";
    case P_CHORD_SW3: return "chord_sw3";
    case P_CHORD_SW4: return "chord_sw4";
    case P_CHORD_KS2: return "chord_ks2";
    case P_CHORD_KS3: return "chord_ks3";
    case P_CHORD_KS4: return "chord_ks4";
    case P_OSC2_WAVE: return "osc2_wave";
    case P_OSC2_SEMI: return "osc2_semi";
    case P_OSC2_DETUNE: return "osc2_detune";
    case P_OSC2_LVL: return "osc2_lvl";
    case P_OSC_SYNC: return "osc_sync";
    case P_OSC_FM: return "osc_fm";
    case P_RING_LVL: return "ring_lvl";
    case P_PHASER_RATE: return "phaser_rate";
    case P_PHASER_MOD: return "phaser_mod";
    case P_PHASER_FB: return "phaser_fb";
    case P_PHASER_FREQ: return "phaser_freq";
    case P_PHASER_SPREAD: return "phaser_spread";
    case P_PHASER_STAGE: return "phaser_stage";
    case P_PHASER_TYPE: return "phaser_type";
    case P_MOD2_TGT: return "mod2_tgt";
    case P_MOD2_AMT: return "mod2_amt";
    case P_MOD2_POL: return "mod2_pol";
    case P_MOD2_WAVE: return "mod2_wave";
    case P_MOD2_RATE: return "mod2_rate";
    default: return "param";
    }
}

static const char *const *param_choices(uint32_t p)
{
    switch (p) {
    case P_RANGE: return RANGE_NAME;
    case P_SUB_TYPE: return SUB_NAME;
    case P_PWM_SRC: return PWMS_NAME;
    case P_DRAW_SW: return DRAWSW_NAME;
    case P_NOISE_MODE: return NOISEM_NAME;
    case P_ENV_TRG: return ENVTRG_NAME;
    case P_AMP_MODE: return AMP_NAME;
    case P_LFO_WAVE: return LFOWAVE_NAME;
    case P_MOD2_WAVE: return LFOWAVE_NAME;
    case P_LFO_SYNC:
    case P_LFO_TRIG:
    case P_LFO_MODE:
    case P_PORTA_SW:
    case P_CHORD_SW2:
    case P_CHORD_SW3:
    case P_CHORD_SW4: return ONOFF;
    case P_DLY_SYNC: return DLYM_NAME;
    case P_RISER_MODE: return RISER_NAME;
    case P_CHO_MODE: return CHORUS_NAME;
    case P_REV_TYPE: return REVERB_NAME;
    case P_POLY_MODE: return POLY_NAME;
    case P_PORTA_MODE: return PORTA_NAME;
    case P_OSC2_WAVE: return O2_CHOICES;
    case P_PHASER_TYPE: return PHRTYPE_NAME;
    case P_PHASER_STAGE: return STAGEN_NAME;
    case P_MOD2_TGT: return MOD2TGT_NAME;
    case P_MOD2_POL: return MOD2POL_NAME;
    case P_FLT_COLOR: return FLTCOL_NAME;
    case P_FX_MODE: return FXMODE_NAME;
    default: return 0;
    }
}

static const char *param_group(uint32_t p)
{
    if (p >= P_RANGE && p <= P_FINE_TUNE) return "OSC 1 & SUB";
    if (p == P_PWM_SRC || p == P_PWM_DEPTH) return "OSC MOD";
    if (p == P_DRAW_SW || p == P_DRAW_MULT) return "OSC DRAW";
    if (p == P_CHOP_OVTN || p == P_CHOP_COMB) return "OSC CHOP";
    if (p == P_OSC2_SHAPE) return "OSC 2";
    if (p >= P_CUTOFF && p <= P_WARMTH) return "FILTER";
    if (p >= P_ATTACK && p <= P_ENV_TRG) return "ENVELOPE";
    if (p >= P_LFO_RATE && p <= P_OSC_BEND) return "LFO";
    if (p >= P_MOD2_TGT && p <= P_MOD2_RATE) return "LFO 2";
    if (p >= P_DLY_LVL && p <= P_DLY_SYNC) return "DELAY";
    if (p >= P_REV_LVL && p <= P_CHO_MODE) return "REVERB & CHORUS";
    if (p >= P_OSC2_WAVE && p <= P_OSC2_LVL) return "OSC 2";
    if (p >= P_OSC_SYNC && p <= P_RING_LVL) return "OSC MOD";
    if (p >= P_SPREAD && p <= P_PHASER_TYPE) return "ADV FX";
    if (p >= P_POLY_MODE && p <= P_TRANSPOSE) return "VOICING";
    if (p == P_VOLUME) return "SYSTEM";
    if (p >= P_CHORD_SW2 && p <= P_CHORD_KS4) return "CHORD";
    return "OSC 1 & SUB";
}

static void prog_get_internal(uint32_t n, patch_t *p)
{
    n %= NPROG;
    if (g_bank_used[n]) {
        patch_t ref;
        *p = g_bank[n];
        if (p->v[P_TRANSPOSE] == 60) p->v[P_TRANSPOSE] = 64;
        patch_from_factory(&ref, n < NFACT ? &FACTORY[n] : &FACT_INIT);
        patch_fix_stale_name(p, n, &ref, n < NFACT);
    } else {
        patch_from_factory(p, n < NFACT ? &FACTORY[n] : &FACT_INIT);
    }
}

static void prog_wave_get_internal(uint32_t n, int16_t draw[16], uint16_t chop[4])
{
    n %= NPROG;
    if (g_bank_wave_used[n]) {
        memcpy(draw, g_bank_draw[n], 32);
        memcpy(chop, g_bank_chop[n], 8);
    } else if (n < NFACT) {
        memcpy(draw, FACT_WAVE[n].draw, 32);
        memcpy(chop, FACT_WAVE[n].chop, 8);
    } else {
        memcpy(draw, FACT_WAVE[1].draw, 32);
        for (int i = 0; i < 4; i++) chop[i] = 0xFFFFu;
    }
}

static void refresh_prog_names(void)
{
    for (uint32_t i = 0; i < NPROG; i++) {
        char nm[PATCH_NAME + 1];
        slot_get_prog_name((int)i, nm);
        if (!nm[0]) {
            const char *fb = i < NFACT ? FACTORY[i].name : "INIT";
            uint32_t k = 0;
            for (; fb[k] && k < PATCH_NAME; k++) nm[k] = fb[k];
            nm[k] = 0;
        }
        snprintf(g_prog_name_buf[i], sizeof g_prog_name_buf[i], "%03u: %s", (unsigned)(i + 1u), nm);
        g_prog_names[i] = g_prog_name_buf[i];
    }
    g_prog_names[NPROG] = 0;
}

static void build_daw_table(void)
{
    g_daw_n = 0;
    refresh_prog_names();

    {
        daw_entry_t *e = &g_daw[g_daw_n++];
        e->pi = P_PRESET_PARAM;
        e->info.id = "preset";
        e->info.name = "Preset";
        e->info.group = "PRESET";
        e->info.unit = "";
        e->info.min_v = 0.0f;
        e->info.max_v = (float)(NPROG - 1);
        e->info.def_v = 0.0f;
        e->info.steps = (int)NPROG;
        e->info.n_choices = (int)NPROG;
        e->info.choices = g_prog_names;
        e->info.is_bipolar = 0;
    }

    for (uint32_t p = 0; p < NPARAM; p++) {
        if (p == P_WARMTH || p == P_PORTA_SW) continue;
        if (p >= P_RISER_MODE && p <= P_RISER_LVL) continue;
        if (g_daw_n >= DAW_MAX) break;

        daw_entry_t *e = &g_daw[g_daw_n++];
        float off = daw_param_offset(p);
        float sc = daw_param_scale(p);
        const char *const *ch = param_choices(p);
        int steps = PDEF[p].max + 1;

        e->pi = (uint8_t)p;
        e->info.id = param_id(p);
        e->info.name = PDEF[p].name;
        e->info.group = param_group(p);
        e->info.min_v = (PDEF[p].kind == K_CENT) ? -50.0f : (0.0f - off) * sc;
        e->info.max_v = (PDEF[p].kind == K_CENT) ? 49.0f : ((float)PDEF[p].max - off) * sc;
        e->info.def_v = ((float)PDEF[p].def - off) * sc;
        e->info.unit = (p == P_TRANSPOSE || PDEF[p].kind == K_BIP || PDEF[p].kind == K_SEMI || PDEF[p].kind == K_SEMI2) ? "st" :
                       (PDEF[p].kind == K_CENT) ? "cents" :
                       (PDEF[p].kind == K_PCT) ? "%" : (PDEF[p].kind == K_MS) ? "ms" : (PDEF[p].kind == K_HZ) ? "Hz" : "";
        e->info.steps = steps;
        e->info.choices = ch;
        e->info.n_choices = ch ? steps : 0;
        e->info.is_bipolar = (e->info.min_v < 0.0f && e->info.max_v > 0.0f) ? 1 : 0;
    }

    struct { uint8_t pi; const char *id; const char *name; float max_v; const char *const *ch; const char *grp; } extra[] = {
        { P_ARP_ON_PARAM,   "arp_on",   "Arp On",   1.0f,                  ONOFF,         "ARP" },
        { P_ARP_HOLD_PARAM, "arp_hold", "Arp Hold", 1.0f,                  ONOFF,         "ARP" },
        { P_ARP_TYPE_PARAM, "arp_mode", "Arp Mode", (float)(NARP_TYPE - 1), ARP_TYPE_NAME, "ARP" },
        { P_ARP_RATE_PARAM, "arp_rate", "Arp Rate", (float)(NARP_RATE - 1), ARP_RATE_NAME, "ARP" },
        { P_SEQ_PLAY_PARAM, "seq_play", "Seq Play", 1.0f,                  ONOFF,         "SEQ" },
    };
    for (int k = 0; k < 5 && g_daw_n < DAW_MAX; k++) {
        daw_entry_t *e = &g_daw[g_daw_n++];
        e->pi = extra[k].pi;
        e->info.id = extra[k].id;
        e->info.name = extra[k].name;
        e->info.group = extra[k].grp;
        e->info.unit = "";
        e->info.min_v = 0.0f;
        e->info.max_v = extra[k].max_v;
        e->info.def_v = 0.0f;
        e->info.steps = (int)(extra[k].max_v + 1.0f);
        e->info.choices = extra[k].ch;
        e->info.n_choices = e->info.steps;
        e->info.is_bipolar = 0;
    }
}

static void init_cc_map(void)
{
    memset(g_cc_map, 0, sizeof g_cc_map);
    for (uint32_t i = 0; i < NPARAM; i++) {
        if (PDEF[i].cc && PDEF[i].cc < 128) g_cc_map[PDEF[i].cc] = (uint8_t)(i + 1u);
    }
}

static void slot_reset_runtime(void)
{
    memset(vc, 0, sizeof vc);
    vseq = 0;
    rr = 0;
    nq_r = 0;
    nq_w = 0;
    nheld[0] = 0;
    nheld[1] = 0;
    ctl_bend = 0;
    ctl_sustain = 0;
    ctl_hold = 0;
    ctl_cc7 = 127;
    ctl_vib = 0;
    ctl_tune8 = 0;
    ctl_panic = 0;
    ctl_arp_restart = 0;
    ctl_seq_run = 0;
    ctl_seq_restart = 0;
    g_eng_pos = 0;
    g_eng_end = 0;
    chop_cache_ovtn = 0xFFFFFFFFu;
    for (int i = 0; i < 4; i++) chop_cache_mask[i] = 0xFFFFu;
    memset(ph_x1, 0, sizeof ph_x1);
    memset(ph_y1, 0, sizeof ph_y1);
    memset(ph_x2, 0, sizeof ph_x2);
    memset(ph_y2, 0, sizeof ph_y2);
    ph_fbl = 0; ph_fbr = 0;
    rr_acc = 0; rr_hold_l = 0; rr_hold_r = 0;
}

static void slot_init(float sample_rate)
{
    if (sample_rate < 8000.0f) sample_rate = 48000.0f;
    obv_fs = (uint32_t)(sample_rate + 0.5f);
    fx_fs = obv_fs > 48000u ? 48000u : obv_fs;

    memset(g_bank_used, 0, sizeof g_bank_used);
    memset(g_bank_wave_used, 0, sizeof g_bank_wave_used);
    for (int i = 0; i < NPAT; i++) pat_factory((uint32_t)i, &g_pat_slots[i]);
    g_pat_idx = 0;
    pat = g_pat_slots[0];

    slot_reset_runtime();
    obv_tables_init(sample_rate);
    engine_init();
    init_cc_map();
    build_daw_table();
    slot_load_prog(0);
    ctl_tempo = 120;
    g_inited = 1;
}

static void slot_set_sample_rate(float sample_rate)
{
    if (!g_inited) { slot_init(sample_rate); return; }
    if (sample_rate < 8000.0f) sample_rate = 48000.0f;
    uint32_t nfs = (uint32_t)(sample_rate + 0.5f);
    if (nfs == obv_fs) return;

    patch_t saved_live = live;
    int16_t saved_draw[16];
    uint16_t saved_chop[4];
    memcpy(saved_draw, live_draw[0], 32);
    memcpy(saved_chop, live_chop[0], 8);
    uint32_t saved_tempo = ctl_tempo;
    uint32_t saved_seq = ctl_seq_run;
    uint32_t saved_arp = ctl_arp_on;
    uint32_t saved_hold = ctl_hold;
    uint32_t saved_arp_t = ctl_arp_type;
    uint32_t saved_arp_r = ctl_arp_rate;
    uint32_t saved_eco = ctl_rev_eco;

    obv_fs = nfs;
    fx_fs = obv_fs > 48000u ? 48000u : obv_fs;
    slot_reset_runtime();
    obv_tables_init(sample_rate);
    engine_init();

    live = saved_live;
    memcpy(live_draw[0], saved_draw, 32);
    memcpy(live_chop[0], saved_chop, 8);
    ctl_tempo = saved_tempo;
    ctl_seq_run = saved_seq;
    ctl_arp_on = saved_arp;
    ctl_hold = saved_hold;
    ctl_arp_type = saved_arp_t;
    ctl_arp_rate = saved_arp_r;
    ctl_rev_eco = saved_eco;
    hq_mode = saved_eco ? 0u : 1u;
    pt[0].cut_sm = (int32_t)CUTOFF_TAPER_WARM[live.v[P_CUTOFF] & 127u];
    pt[0].reso_sm = live.v[P_RESO] << 8;
}

static void slot_render_block(void)
{
    memset(g_eng_tmp, 0, sizeof g_eng_tmp);
    engine_audio(g_eng_tmp, S2_ENG_BLOCK);
    for (uint32_t i = 0; i < S2_ENG_BLOCK; i++) {
        float a = (float)g_eng_tmp[2u * i] * (1.0f / 32768.0f);
        float b = (float)g_eng_tmp[2u * i + 1u] * (1.0f / 32768.0f);
        float ma = fabsf(a), mb = fabsf(b);
        if (ma > 0.85f) a = (a < 0.0f ? -1.0f : 1.0f) * (0.85f + 0.15f * tanhf((ma - 0.85f) / 0.15f));
        if (mb > 0.85f) b = (b < 0.0f ? -1.0f : 1.0f) * (0.85f + 0.15f * tanhf((mb - 0.85f) / 0.15f));
        g_eng_l[i] = a;
        g_eng_r[i] = b;
    }
    g_eng_pos = 0;
    g_eng_end = S2_ENG_BLOCK;
}

static void slot_render(float *out_l, float *out_r, int frames)
{
    int done = 0;
    while (done < frames) {
        int avail = (int)(g_eng_end - g_eng_pos);
        if (avail <= 0) {
            slot_render_block();
            avail = (int)S2_ENG_BLOCK;
        }
        int take = frames - done;
        if (take > avail) take = avail;
        for (int i = 0; i < take; i++) {
            out_l[done + i] = g_eng_l[g_eng_pos + (uint32_t)i];
            out_r[done + i] = g_eng_r[g_eng_pos + (uint32_t)i];
        }
        g_eng_pos += (uint32_t)take;
        done += take;
    }
}

static void slot_note(int on, int note, int vel)
{
    if (vel < 0) vel = 0;
    if (vel > 127) vel = 127;
    note_event(on ? 1u : 0u, (uint32_t)(note & 127), (uint32_t)vel);
    if (on && g_desync_on && g_desync_copy > 0) {
        if (live.v[P_LFO_TRIG]) {
            pt[0].lfo_ph += (uint32_t)g_desync_copy * 0x40000000u;
            pt[0].lfo_val = lfo_shape(&pt[0], pt[0].lfo_ph, live.v[P_LFO_WAVE]);
        }
        uint32_t n7 = (uint32_t)(note & 127);
        for (uint32_t i = 0; i < NV; i++) {
            if (vc[i].gate && vc[i].note == n7)
                vc[i].o_osc2.ph += xorshift(&vc[i].noise);
        }
    }
}

static void slot_pitch_bend(int val14)
{
    if (val14 < 0) val14 = 0;
    if (val14 > 16383) val14 = 16383;
    ctl_bend = val14 - 8192;
}

static void slot_set_eco(int eco);

static void slot_cc(int cc, int val)
{
    cc &= 127;
    val &= 127;
    if (cc == 64) { ctl_sustain = val >= 64 ? 1u : 0u; return; }
    if (cc == 7)  { ctl_cc7 = (uint32_t)val; return; }
    if (cc == 120 || cc == 123) { ctl_panic = 1; return; }
    if (cc == 48) { slot_set_eco(val >= 64 ? 1 : 0); return; }
    if (g_cc_map[cc]) {
        uint32_t p = (uint32_t)(g_cc_map[cc] - 1u);
        int32_t iv = (PDEF[p].max == 127 || val <= PDEF[p].max) ? val : (val * PDEF[p].max + 63) / 127;
        live.v[p] = (uint8_t)clampi(iv, 0, PDEF[p].max);
    }
}

static void slot_panic(void) { ctl_panic = 1; }

static void slot_set_transport(int playing, float bpm)
{
    (void)playing;
    if (bpm >= 40.0f && bpm <= 240.0f) ctl_tempo = (uint32_t)(bpm + 0.5f);
}

static int slot_get_seq_running(void) { return ctl_seq_run ? 1 : 0; }
static void slot_set_seq_running(int run)
{
    ctl_seq_run = run ? 1u : 0u;
    if (ctl_seq_run) ctl_seq_restart = 1u;
}
static float slot_get_tempo(void) { return (float)ctl_tempo; }
static void slot_set_tempo(float bpm)
{
    if (bpm < 40.0f) bpm = 40.0f;
    if (bpm > 240.0f) bpm = 240.0f;
    ctl_tempo = (uint32_t)(bpm + 0.5f);
    pat.tempo = (uint8_t)ctl_tempo;
}

static int slot_param_count(void) { return g_daw_n; }

static int slot_param_meta(int index, s2_param_info_t *out)
{
    if (!out || index < 0 || index >= g_daw_n) return 0;
    *out = g_daw[index].info;
    return 1;
}

static int slot_param_by_id(const char *id)
{
    if (!id) return -1;
    for (int i = 0; i < g_daw_n; i++) {
        if (strcmp(g_daw[i].info.id, id) == 0) return i;
    }
    return -1;
}

static float slot_param_get(int index)
{
    if (index < 0 || index >= g_daw_n) return 0.0f;
    uint32_t p = g_daw[index].pi;
    if (p == P_PRESET_PARAM) return (float)g_prog;
    if (p == P_ARP_ON_PARAM) return (float)(ctl_arp_on ? 1 : 0);
    if (p == P_ARP_HOLD_PARAM) return (float)(ctl_hold ? 1 : 0);
    if (p == P_ARP_TYPE_PARAM) return (float)ctl_arp_type;
    if (p == P_ARP_RATE_PARAM) return (float)ctl_arp_rate;
    if (p == P_SEQ_PLAY_PARAM) return (float)(ctl_seq_run ? 1 : 0);
    uint8_t cur = live.v[p];
    {
        uint32_t pt = live.v[P_PHASER_TYPE];
        if (pt >= 1u && pt < 8u) {
            if (p == P_PHASER_STAGE) cur = PHR_PRESET[pt][0];
            else if (p == P_PHASER_FB) cur = PHR_PRESET[pt][1];
            else if (p == P_PHASER_SPREAD) cur = PHR_PRESET[pt][2];
            else if (p == P_PHASER_FREQ) cur = PHR_PRESET[pt][3];
        }
    }
    return ((float)cur - daw_param_offset(p)) * daw_param_scale(p);
}

static void slot_param_set(int index, float val)
{
    if (index < 0 || index >= g_daw_n) return;
    uint32_t p = g_daw[index].pi;
    if (p == P_PRESET_PARAM) {
        int next = clampi((int)(val + 0.5f), 0, (int)NPROG - 1);
        if (next != g_prog) slot_load_prog(next);
        return;
    }
    if (p == P_ARP_ON_PARAM) { ctl_arp_on = val >= 0.5f ? 1u : 0u; return; }
    if (p == P_ARP_HOLD_PARAM) { ctl_hold = val >= 0.5f ? 1u : 0u; return; }
    if (p == P_ARP_TYPE_PARAM) { ctl_arp_type = (uint32_t)clampi((int)(val + 0.5f), 0, NARP_TYPE - 1); return; }
    if (p == P_ARP_RATE_PARAM) { ctl_arp_rate = (uint32_t)clampi((int)(val + 0.5f), 0, NARP_RATE - 1); return; }
    if (p == P_SEQ_PLAY_PARAM) { slot_set_seq_running(val >= 0.5f ? 1 : 0); return; }
    int32_t iv = (int32_t)floorf(val / daw_param_scale(p) + daw_param_offset(p) + 0.5f);
    iv = clampi(iv, 0, PDEF[p].max);
    if (p == P_PHASER_TYPE && iv >= 1 && iv < 8) {
        live.v[P_PHASER_TYPE] = (uint8_t)iv;
        live.v[P_PHASER_STAGE] = PHR_PRESET[iv][0];
        live.v[P_PHASER_FB] = PHR_PRESET[iv][1];
        live.v[P_PHASER_SPREAD] = PHR_PRESET[iv][2];
        live.v[P_PHASER_FREQ] = PHR_PRESET[iv][3];
        return;
    }
    if (p == P_PHASER_STAGE || p == P_PHASER_FB || p == P_PHASER_SPREAD || p == P_PHASER_FREQ) {
        uint32_t old_t = live.v[P_PHASER_TYPE];
        if (old_t >= 1u && old_t < 8u) {
            live.v[P_PHASER_STAGE] = PHR_PRESET[old_t][0];
            live.v[P_PHASER_FB] = PHR_PRESET[old_t][1];
            live.v[P_PHASER_SPREAD] = PHR_PRESET[old_t][2];
            live.v[P_PHASER_FREQ] = PHR_PRESET[old_t][3];
            live.v[P_PHASER_TYPE] = 0;
        }
        live.v[p] = (uint8_t)iv;
        return;
    }
    live.v[p] = (uint8_t)iv;
}

static int slot_param_format(int index, float val, char *out, int cap)
{
    if (!out || cap <= 0 || index < 0 || index >= g_daw_n) return 0;
    const s2_param_info_t *info = &g_daw[index].info;
    uint32_t p = g_daw[index].pi;
    if (info->choices && info->n_choices > 0) {
        int k = clampi((int)floorf(val - info->min_v + 0.5f), 0, info->n_choices - 1);
        return snprintf(out, (size_t)cap, "%s", info->choices[k] ? info->choices[k] : "");
    }
    if (p == P_CUTOFF) {
        int raw = clampi((int)(val + 0.5f), 0, 127);
        uint32_t hz = CUT_HZ[(raw + 8) % 137];
        if (hz >= 10000u) return snprintf(out, (size_t)cap, "%.1fk", (double)hz / 1000.0);
        return snprintf(out, (size_t)cap, "%uHz", hz);
    }
    if (p == P_ATTACK || p == P_DECAY || p == P_RELEASE) {
        int raw = clampi((int)(val + 0.5f), 0, 127);
        uint32_t mx = p == P_ATTACK ? ATT_MS_X10[raw] : p == P_DECAY ? DEC_MS_X10[raw] : REL_MS_X10[raw];
        if (mx < 1000u) return snprintf(out, (size_t)cap, "%.1fms", (double)mx / 10.0);
        if (mx < 10000u) return snprintf(out, (size_t)cap, "%ums", mx / 10u);
        return snprintf(out, (size_t)cap, "%.1fs", (double)mx / 10000.0);
    }
    if (p == P_REV_PRE) {
        int raw = clampi((int)(val + 0.5f), 0, 108);
        if (raw > 100) return snprintf(out, (size_t)cap, "%s", REV_PRE_SYNC_NAME[(raw - 101) & 7]);
        return snprintf(out, (size_t)cap, "%dms", raw);
    }
    if (p == P_PHASER_RATE) {
        int raw = clampi((int)(val + 0.5f), 0, 127);
        double hz = ((double)(raw + 4) * 4500.0 * (double)FS) / 4294967296.0;
        return snprintf(out, (size_t)cap, "%.2fHz", hz);
    }
    if (p == P_MOD2_RATE) {
        int raw = clampi((int)(val + 0.5f), 0, 127);
        uint32_t h = LFO_HZ_X100[raw];
        return h < 1000u ? snprintf(out, (size_t)cap, "%.2fHz", (double)h / 100.0)
                         : snprintf(out, (size_t)cap, "%.1fHz", (double)h / 100.0);
    }
    if (p == P_LFO_RATE) {
        int raw = clampi((int)(val + 0.5f), 0, 127);
        if (live.v[P_LFO_SYNC]) {
            uint32_t slot = raw < 31 ? (uint32_t)raw : (uint32_t)(raw * 30 / 127);
            return snprintf(out, (size_t)cap, "%s", LFO_SYNC_NAME[slot % 31u]);
        }
        uint32_t h = LFO_HZ_X100[raw];
        if (live.v[P_LFO_MODE]) h = (h * 11u) >> 2;
        return h < 1000u ? snprintf(out, (size_t)cap, "%.2fHz", (double)h / 100.0)
                         : snprintf(out, (size_t)cap, "%.1fHz", (double)h / 100.0);
    }
    if (info->unit && strcmp(info->unit, "st") == 0)
        return snprintf(out, (size_t)cap, "%+dst", (int)floorf(val + (val >= 0 ? 0.5f : -0.5f)));
    if (info->unit && strcmp(info->unit, "cents") == 0)
        return snprintf(out, (size_t)cap, "%+dc", (int)floorf(val + (val >= 0 ? 0.5f : -0.5f)));
    if (info->unit && strcmp(info->unit, "%") == 0)
        return snprintf(out, (size_t)cap, "%d%%", (int)floorf(val * 100.0f / (info->max_v > 0 ? info->max_v : 100.0f) + 0.5f));
    return snprintf(out, (size_t)cap, "%.0f%s", (double)val, info->unit ? info->unit : "");
}

static int slot_get_prog(void) { return g_prog; }

static void slot_load_prog(int slot)
{
    if (slot < 0) slot = 0;
    if (slot >= (int)NPROG) slot = (int)NPROG - 1;
    g_prog = slot;
    prog_get_internal((uint32_t)slot, &live);
    prog_wave_get_internal((uint32_t)slot, live_draw[0], live_chop[0]);
    if (slot < (int)NFACT) {
        uint32_t t = FACT_TEMPO[slot];
        if (t >= 40u && t <= 240u) ctl_tempo = t;
    }
    pt[0].cut_sm = (int32_t)CUTOFF_TAPER_WARM[live.v[P_CUTOFF] & 127u];
    pt[0].reso_sm = live.v[P_RESO] << 8;
}

static void patch_apply(uint32_t n) { slot_load_prog((int)n); }

static void slot_save_prog(int slot)
{
    if (slot < 0 || slot >= (int)NPROG) slot = g_prog;
    g_prog = slot;
    patch_auto_name_slot(&live, (uint32_t)slot);
    g_bank[slot] = live;
    g_bank_used[slot] = 1;
    memcpy(g_bank_draw[slot], live_draw[0], 32);
    memcpy(g_bank_chop[slot], live_chop[0], 8);
    g_bank_wave_used[slot] = 1;
    refresh_prog_names();
}

static void slot_init_live(void)
{
    patch_from_factory(&live, &FACT_INIT);
    memset(live_draw[0], 0, sizeof live_draw[0]);
    for (int i = 0; i < 4; i++) live_chop[0][i] = 0xFFFFu;
    pt[0].cut_sm = (int32_t)CUTOFF_TAPER_WARM[live.v[P_CUTOFF] & 127u];
    pt[0].reso_sm = live.v[P_RESO] << 8;
}

static void slot_randomize_live(void)
{
    static uint32_t rnd = 0x9E3779B9u;
    for (uint32_t i = 0; i < NPARAM; i++) live.v[i] = PDEF[i].def;
    live.v[P_RANGE] = (uint8_t)(1 + (xorshift(&rnd) % 4));
    live.v[P_PULSE_LVL] = (uint8_t)(50 + (xorshift(&rnd) % 78));
    live.v[P_SAW_LVL] = (uint8_t)(50 + (xorshift(&rnd) % 78));
    live.v[P_SUB_LVL] = (uint8_t)(xorshift(&rnd) % 101);
    live.v[P_SUB_TYPE] = (uint8_t)(xorshift(&rnd) % 3);
    live.v[P_NOISE_LVL] = (uint8_t)((xorshift(&rnd) % 5 == 0) ? (10 + (xorshift(&rnd) % 61)) : 0);
    live.v[P_PWM_DEPTH] = (uint8_t)(20 + (xorshift(&rnd) % 81));
    live.v[P_PWM_SRC] = (uint8_t)(xorshift(&rnd) % 3);
    live.v[P_CUTOFF] = (uint8_t)(30 + (xorshift(&rnd) % 81));
    live.v[P_RESO] = (uint8_t)(xorshift(&rnd) % 91);
    live.v[P_FENV_AMT] = (uint8_t)(60 + (xorshift(&rnd) % 61));
    live.v[P_ATTACK] = (uint8_t)(xorshift(&rnd) % 61);
    live.v[P_DECAY] = (uint8_t)(20 + (xorshift(&rnd) % 71));
    live.v[P_SUSTAIN] = (uint8_t)(xorshift(&rnd) % 111);
    live.v[P_RELEASE] = (uint8_t)(20 + (xorshift(&rnd) % 71));
    live.v[P_LFO_RATE] = (uint8_t)(20 + (xorshift(&rnd) % 81));
    live.v[P_LFO_WAVE] = (uint8_t)(xorshift(&rnd) % 6);
    live.v[P_POLY_MODE] = (uint8_t)(xorshift(&rnd) % NPOLY_MODE);
    live.v[P_CHO_MODE] = (uint8_t)(xorshift(&rnd) % 5);
}

static void slot_mutate_live(void)
{
    static uint32_t rnd = 0x51F2E3D4u;
    mutate_patch_params(&live, &rnd);
}

static void slot_rename_live(const char *name)
{
    memset(&live.v[NPARAM], ' ', PATCH_NAME);
    if (name) {
        for (uint32_t i = 0; i < PATCH_NAME && name[i]; i++) {
            uint8_t c = (uint8_t)name[i];
            live.v[NPARAM + i] = (c >= 32u && c < 127u) ? c : (uint8_t)' ';
        }
    }
}

static void slot_get_prog_name(int slot, char out[10])
{
    patch_t p;
    prog_get_internal((uint32_t)(slot < 0 ? 0 : slot), &p);
    int i;
    for (i = 0; i < (int)PATCH_NAME; i++) out[i] = (char)p.v[NPARAM + i];
    out[PATCH_NAME] = 0;
    for (i = (int)PATCH_NAME - 1; i >= 0 && out[i] == ' '; i--) out[i] = 0;
}

static void slot_get_live_name(char out[10])
{
    int i;
    for (i = 0; i < (int)PATCH_NAME; i++) out[i] = (char)live.v[NPARAM + i];
    out[PATCH_NAME] = 0;
    for (i = (int)PATCH_NAME - 1; i >= 0 && out[i] == ' '; i--) out[i] = 0;
}

static void slot_get_draw(int16_t out[16]) { memcpy(out, live_draw[0], 32); }
static void slot_set_draw(const int16_t in[16]) { memcpy(live_draw[0], in, 32); }
static void slot_get_chop(uint16_t out[4]) { memcpy(out, live_chop[0], 8); }
static void slot_set_chop(int target, uint16_t mask) { live_chop[0][target & 3] = mask; }

static int slot_curve_filter(float *pts, int max_n)
{
    int n = max_n < 32 ? max_n : 32;
    float cutoff = (float)live.v[P_CUTOFF] / 127.0f;
    float reso = (float)live.v[P_RESO] / 127.0f;
    for (int i = 0; i < n; i++) {
        float f = (float)i / (float)(n - 1);
        float diff = f - cutoff;
        float peak = reso * 0.7f * (1.0f - fabsf(diff) * 4.0f);
        if (peak < 0.0f) peak = 0.0f;
        float y = (diff <= 0.0f) ? (0.5f + peak) : ((0.5f + peak) / (1.0f + diff * 12.0f));
        pts[i] = y < 0.0f ? 0.0f : (y > 1.0f ? 1.0f : y);
    }
    return n;
}

static int slot_curve_env(float *pts, int max_n)
{
    float a = (float)live.v[P_ATTACK] / 127.0f * 0.35f + 0.02f;
    float d = (float)live.v[P_DECAY] / 127.0f * 0.35f + 0.02f;
    float s = (float)live.v[P_SUSTAIN] / 127.0f;
    float r = (float)live.v[P_RELEASE] / 127.0f * 0.35f + 0.02f;
    float h = 0.20f, tot = a + d + h + r;
    int n = max_n < 48 ? max_n : 48;
    for (int i = 0; i < n; i++) {
        float x = (float)i / (float)(n - 1) * tot, y;
        if (x < a) y = x / a;
        else if (x < a + d) y = 1.0f - (1.0f - s) * (x - a) / d;
        else if (x < a + d + h) y = s;
        else y = s * (1.0f - (x - a - d - h) / r);
        pts[i] = y < 0.0f ? 0.0f : (y > 1.0f ? 1.0f : y);
    }
    return n;
}

static int slot_curve_lfo(float *pts, int max_n)
{
    static const uint8_t SH[8] = {90, 20, 70, 120, 40, 100, 10, 60};
    uint32_t shape = live.v[P_LFO_WAVE];
    int n = max_n < 32 ? max_n : 32;
    for (int i = 0; i < n; i++) {
        float x = (float)i / (float)n, y;
        switch (shape) {
        case 0: y = 1.0f - x; break;
        case 1: y = x; break;
        case 2: y = x < 0.5f ? x * 2.0f : 2.0f - x * 2.0f; break;
        case 3: y = x < 0.5f ? 1.0f : 0.0f; break;
        case 4: y = (float)SH[(i * 8) / n] / 127.0f; break;
        default: y = (float)((i * 37 + 19) % 100) / 100.0f; break;
        }
        pts[i] = y < 0.0f ? 0.0f : (y > 1.0f ? 1.0f : y);
    }
    return n;
}

static int slot_seq_sizeof(void) { return (int)sizeof(pattern_t); }
static int slot_seq_get_slot(void) { return g_pat_idx; }

static void slot_seq_select_slot(int slot)
{
    if (slot < 0) slot = 0;
    if (slot >= (int)NPAT) slot = (int)NPAT - 1;
    g_pat_slots[g_pat_idx] = pat;
    g_pat_idx = slot;
    pat = g_pat_slots[slot];
    if (pat.tempo >= 40u && pat.tempo <= 240u) ctl_tempo = pat.tempo;
}

static int slot_seq_get_bytes(uint8_t *dst, int cap)
{
    int sz = (int)sizeof(pattern_t);
    if (!dst || cap < sz) return 0;
    pat.tempo = (uint8_t)clampi((int)ctl_tempo, 40, 240);
    memcpy(dst, &pat, (size_t)sz);
    return sz;
}

static int slot_seq_set_bytes(const uint8_t *src, int len)
{
    if (!src || len < (int)sizeof(pattern_t)) return -1;
    const pattern_t *c = (const pattern_t *)src;
    if (c->magic != PAT_MAGIC) return -1;
    if (c->trk[0].len > SEQ_STEPS || c->trk[1].len > SEQ_STEPS) return -1;
    if ((uint32_t)c->trk[0].len + (uint32_t)c->trk[1].len > SEQ_STEPS) return -1;
    memcpy(&pat, c, sizeof(pattern_t));
    g_pat_slots[g_pat_idx] = pat;
    if (pat.tempo >= 40u && pat.tempo <= 240u) ctl_tempo = pat.tempo;
    return 0;
}

static void slot_seq_get_playhead(int *pos_a, int *pos_b, int *running)
{
    if (pos_a) *pos_a = (int)ui_seq_pos[0];
    if (pos_b) *pos_b = (int)ui_seq_pos[1];
    if (running) *running = ctl_seq_run ? 1 : 0;
}

static void slot_seq_get_track(int trk, s2_trk_info_t *out)
{
    if (!out) return;
    trk = trk ? 1 : 0;
    out->len = pat.trk[trk].len;
    out->div = pat.trk[trk].div;
    out->swing = pat.trk[trk].swing;
    out->transp = pat.trk[trk].transp;
    out->mute = pat.trk[trk].mute;
}

static void slot_seq_set_track(int trk, int len, int div, int swing, int transp, int mute)
{
    trk = trk ? 1 : 0;
    int other = pat.trk[trk ^ 1].len;
    int max_len = (int)SEQ_STEPS - other;
    pat.trk[trk].len = (uint16_t)clampi(len, 0, max_len);
    pat.trk[trk].div = (uint8_t)(div < 0 ? 0 : (div >= (int)NDIV ? (int)NDIV - 1 : div));
    pat.trk[trk].swing = (uint8_t)clampi(swing, 50, 75);
    pat.trk[trk].transp = (int8_t)clampi(transp, -24, 24);
    pat.trk[trk].mute = mute ? 1u : 0u;
}

static void slot_seq_get_step(int trk, int step, s2_step_info_t *out)
{
    if (!out) return;
    trk = trk ? 1 : 0;
    step = clampi(step, 0, (int)SEQ_STEPS - 1);
    const step_t *st = seq_step((uint32_t)trk, (uint32_t)step);
    memcpy(out->note, st->note, SEQ_CHORD);
    out->vel = st->vel;
    out->gate = st->gate;
    out->ratch = st->ratch;
    out->chance = st->chance;
}

static void slot_seq_set_step(int trk, int step, const s2_step_info_t *in)
{
    if (!in) return;
    trk = trk ? 1 : 0;
    step = clampi(step, 0, (int)SEQ_STEPS - 1);
    step_t *st = seq_step((uint32_t)trk, (uint32_t)step);
    for (int k = 0; k < (int)SEQ_CHORD; k++) st->note[k] = (uint8_t)clampi(in->note[k], 0, 127);
    st->vel = (uint8_t)clampi(in->vel, 1, 127);
    st->gate = (uint8_t)clampi(in->gate, 1, GATE_TIE);
    st->ratch = (uint8_t)((in->ratch & STEP_OFF) | (in->ratch & 3u));
    st->chance = (uint8_t)clampi(in->chance, 0, 100);
}

static void slot_seq_clear(int mode)
{
    if (mode == 0) {
        for (uint32_t i = 0; i < 128u; i++) step_clear(seq_step(0u, i));
        pat.trk[0].len = 16; pat.trk[0].div = D_16; pat.trk[0].swing = 50; pat.trk[0].transp = 0; pat.trk[0].mute = 0;
    } else if (mode == 1) {
        for (uint32_t i = 0; i < 128u; i++) step_clear(seq_step(1u, i));
        pat.trk[1].len = 0; pat.trk[1].div = D_16; pat.trk[1].swing = 50; pat.trk[1].transp = 0; pat.trk[1].mute = 0;
    } else {
        pat_init(&pat);
    }
    g_pat_slots[g_pat_idx] = pat;
}

static void slot_seq_record_note(int trk, int note, int vel)
{
    trk = trk ? 1 : 0;
    uint32_t len = pat.trk[trk].len;
    if (!len) return;
    uint32_t idx = ui_seq_pos[trk] % len;
    step_t *st = seq_step((uint32_t)trk, idx);
    st->note[0] = (uint8_t)clampi(note, 1, 127);
    st->vel = (uint8_t)clampi(vel, 1, 127);
    st->gate = 96;
    st->ratch &= (uint8_t)~STEP_OFF;
    st->chance = 100;
}

static void slot_pack_io_rec(uint8_t out[S2_IO_REC], int slot)
{
    patch_t p;
    int16_t dt[16];
    uint16_t cm[4];
    if (slot == S2_LIVE_SLOT) {
        p = live;
        out[0] = (uint8_t)S2_LIVE_SLOT;
        out[1] = 3u;
        memcpy(dt, live_draw[0], 32);
        memcpy(cm, live_chop[0], 8);
    } else {
        slot = clampi(slot, 0, (int)NPROG - 1);
        prog_get_internal((uint32_t)slot, &p);
        prog_wave_get_internal((uint32_t)slot, dt, cm);
        out[0] = (uint8_t)slot;
        out[1] = 1u;
    }
    memcpy(out + 2, &p, PATCH_BYTES);
    memcpy(out + 2 + PATCH_BYTES, dt, 32);
    memcpy(out + 2 + PATCH_BYTES + 32, cm, 8);
}

static void slot_unpack_io_rec(const uint8_t in[S2_IO_REC], int as_live)
{
    patch_t p;
    int16_t dt[16];
    uint16_t cm[4];
    memcpy(&p, in + 2, PATCH_BYTES);
    memcpy(dt, in + 2 + PATCH_BYTES, 32);
    memcpy(cm, in + 2 + PATCH_BYTES + 32, 8);
    for (uint32_t i = 0; i < NPARAM; i++) {
        if (p.v[i] > PDEF[i].max) p.v[i] = PDEF[i].max;
    }
    uint8_t is_live = (in[0] == (uint8_t)S2_LIVE_SLOT) || (in[0] == 0x7Fu && (in[1] & 2u));
    int slot = in[0];
    if (as_live) {
        live = p;
        memcpy(live_draw[0], dt, 32);
        memcpy(live_chop[0], cm, 8);
        if (!is_live && slot < (int)NPROG) {
            g_prog = slot;
            g_bank[slot] = p;
            g_bank_used[slot] = 1;
            memcpy(g_bank_draw[slot], dt, 32);
            memcpy(g_bank_chop[slot], cm, 8);
            g_bank_wave_used[slot] = 1;
        }
        pt[0].cut_sm = (int32_t)CUTOFF_TAPER_WARM[live.v[P_CUTOFF] & 127u];
        pt[0].reso_sm = live.v[P_RESO] << 8;
        refresh_prog_names();
    } else if (!is_live && slot < (int)NPROG) {
        g_bank[slot] = p;
        g_bank_used[slot] = 1;
        memcpy(g_bank_draw[slot], dt, 32);
        memcpy(g_bank_chop[slot], cm, 8);
        g_bank_wave_used[slot] = 1;
        refresh_prog_names();
    }
}

static int slot_get_eco(void) { return ctl_rev_eco ? 1 : 0; }
static void slot_set_eco(int eco)
{
    ctl_rev_eco = eco ? 1u : 0u;
    hq_mode = eco ? 0u : 1u;
}

static void slot_set_detune_cents(float cents)
{
    if (cents < -1000.0f) cents = -1000.0f;
    if (cents > 1000.0f) cents = 1000.0f;
    ctl_tune8 = (int32_t)lroundf(cents * 2.56f);
}

static void slot_apply_desync(int copy_idx, int enable)
{
    g_desync_on = enable ? 1 : 0;
    g_desync_copy = copy_idx;
    if (enable && copy_idx > 0) {
        uint32_t h = (uint32_t)copy_idx * 0x9E3779B9u ^ 0x517CC1B7u;
        rnd_state = (h ^ 0xA5A5A5A5u) | 1u;
        pt[0].lfo_ph = (uint32_t)copy_idx * 0x40000000u + (h & 0x0FFFFFFFu);
        pt[0].lfo_rnd_a = h ^ 0x13579BDFu;
        pt[0].lfo_rnd_b = h ^ 0x2468ACE1u;
        mod2_ph = (uint32_t)copy_idx * 0x55555555u + ((h >> 8) & 0x0FFFFFFFu);
        mod2_sh = (h ^ 0xDEADBEEFu) | 1u;
        mod2_noi = (h ^ 0xCAFEBABEu) | 1u;
        cho_ph = (uint32_t)copy_idx * 0x33333333u;
        ph_ph = (uint32_t)copy_idx * 0x2AAAAAABu;
        rv_ph1 = h * 17u;
        rv_ph2 = h * 31u;
        for (uint32_t i = 0; i < NV; i++) {
            uint32_t s = (h + (i + 1u) * 0x85EBCA6Bu) | 1u;
            vc[i].noise = s;
            vc[i].o_sqr.ph = s;
            vc[i].o_saw.ph = s;
            vc[i].o_sub.ph = s >> 1;
            vc[i].o_osc2.ph = s ^ 0x3C6EF372u;
        }
    } else {
        rnd_state = 0x12345678u;
        pt[0].lfo_ph = 0;
        pt[0].lfo_rnd_a = 0x12345678u;
        pt[0].lfo_rnd_b = 0x9E3779B9u;
        mod2_ph = 0;
        mod2_sh = 0x13579BDFu;
        mod2_noi = 0x2468ACE1u;
        cho_ph = 0;
        ph_ph = 0;
        rv_ph1 = 0;
        rv_ph2 = 0;
        for (uint32_t i = 0; i < NV; i++) {
            vc[i].noise = 0x12345678u + i * 0x9E3779B9u;
            vc[i].o_sqr.ph = 0;
            vc[i].o_saw.ph = 0;
            vc[i].o_sub.ph = 0;
            vc[i].o_osc2.ph = 0;
        }
    }
}

static const s2_vtable_t s_vt = {
    slot_init,
    slot_set_sample_rate,
    slot_render,
    slot_note,
    slot_pitch_bend,
    slot_cc,
    slot_panic,
    slot_set_transport,
    slot_get_seq_running,
    slot_set_seq_running,
    slot_get_tempo,
    slot_set_tempo,
    slot_param_count,
    slot_param_meta,
    slot_param_get,
    slot_param_set,
    slot_param_by_id,
    slot_param_format,
    slot_get_prog,
    slot_load_prog,
    slot_save_prog,
    slot_init_live,
    slot_randomize_live,
    slot_mutate_live,
    slot_rename_live,
    slot_get_prog_name,
    slot_get_live_name,
    slot_get_draw,
    slot_set_draw,
    slot_get_chop,
    slot_set_chop,
    slot_curve_filter,
    slot_curve_env,
    slot_curve_lfo,
    slot_seq_sizeof,
    slot_seq_get_slot,
    slot_seq_select_slot,
    slot_seq_get_bytes,
    slot_seq_set_bytes,
    slot_seq_get_playhead,
    slot_seq_get_track,
    slot_seq_set_track,
    slot_seq_get_step,
    slot_seq_set_step,
    slot_seq_clear,
    slot_seq_record_note,
    slot_pack_io_rec,
    slot_unpack_io_rec,
    slot_get_eco,
    slot_set_eco,
    slot_set_detune_cents,
    slot_apply_desync,
};

const s2_vtable_t *S2_CAT(s2_slot_vtable_, S2_SLOT_ID)(void) { return &s_vt; }
