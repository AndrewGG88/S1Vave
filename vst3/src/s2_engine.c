/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Andrew GG — S2Vave Native JUCE VST3 */
/* Thread-safe 16-slot multi-instance dispatcher over isolated S2Vave DSP engines. */
#include <stdlib.h>
#include "s2_vtable.h"

#ifdef _MSC_VER
#include <intrin.h>
static long s2_cas_long(volatile long *p, long expected, long desired)
{
    return _InterlockedCompareExchange(p, desired, expected);
}
static void s2_cpu_yield(void) { _mm_pause(); }
#else
static long s2_cas_long(volatile long *p, long expected, long desired)
{
    return __sync_val_compare_and_swap(p, expected, desired);
}
static void s2_cpu_yield(void) {}
#endif

#define S2_MAX_SLOTS 32

extern const s2_vtable_t *s2_slot_vtable_0(void);
extern const s2_vtable_t *s2_slot_vtable_1(void);
extern const s2_vtable_t *s2_slot_vtable_2(void);
extern const s2_vtable_t *s2_slot_vtable_3(void);
extern const s2_vtable_t *s2_slot_vtable_4(void);
extern const s2_vtable_t *s2_slot_vtable_5(void);
extern const s2_vtable_t *s2_slot_vtable_6(void);
extern const s2_vtable_t *s2_slot_vtable_7(void);
extern const s2_vtable_t *s2_slot_vtable_8(void);
extern const s2_vtable_t *s2_slot_vtable_9(void);
extern const s2_vtable_t *s2_slot_vtable_10(void);
extern const s2_vtable_t *s2_slot_vtable_11(void);
extern const s2_vtable_t *s2_slot_vtable_12(void);
extern const s2_vtable_t *s2_slot_vtable_13(void);
extern const s2_vtable_t *s2_slot_vtable_14(void);
extern const s2_vtable_t *s2_slot_vtable_15(void);
extern const s2_vtable_t *s2_slot_vtable_16(void);
extern const s2_vtable_t *s2_slot_vtable_17(void);
extern const s2_vtable_t *s2_slot_vtable_18(void);
extern const s2_vtable_t *s2_slot_vtable_19(void);
extern const s2_vtable_t *s2_slot_vtable_20(void);
extern const s2_vtable_t *s2_slot_vtable_21(void);
extern const s2_vtable_t *s2_slot_vtable_22(void);
extern const s2_vtable_t *s2_slot_vtable_23(void);
extern const s2_vtable_t *s2_slot_vtable_24(void);
extern const s2_vtable_t *s2_slot_vtable_25(void);
extern const s2_vtable_t *s2_slot_vtable_26(void);
extern const s2_vtable_t *s2_slot_vtable_27(void);
extern const s2_vtable_t *s2_slot_vtable_28(void);
extern const s2_vtable_t *s2_slot_vtable_29(void);
extern const s2_vtable_t *s2_slot_vtable_30(void);
extern const s2_vtable_t *s2_slot_vtable_31(void);
extern const s2_vtable_t *s2_slot_vtable_meta(void);

struct s2_ctx {
    const s2_vtable_t *vt;
    int slot; /* 0..15 owned slot, or -1 fallback sharing slot 0 */
};

static const s2_vtable_t *slot_vt(int idx)
{
    switch (idx) {
    case 0:  return s2_slot_vtable_0();
    case 1:  return s2_slot_vtable_1();
    case 2:  return s2_slot_vtable_2();
    case 3:  return s2_slot_vtable_3();
    case 4:  return s2_slot_vtable_4();
    case 5:  return s2_slot_vtable_5();
    case 6:  return s2_slot_vtable_6();
    case 7:  return s2_slot_vtable_7();
    case 8:  return s2_slot_vtable_8();
    case 9:  return s2_slot_vtable_9();
    case 10: return s2_slot_vtable_10();
    case 11: return s2_slot_vtable_11();
    case 12: return s2_slot_vtable_12();
    case 13: return s2_slot_vtable_13();
    case 14: return s2_slot_vtable_14();
    case 15: return s2_slot_vtable_15();
    case 16: return s2_slot_vtable_16();
    case 17: return s2_slot_vtable_17();
    case 18: return s2_slot_vtable_18();
    case 19: return s2_slot_vtable_19();
    case 20: return s2_slot_vtable_20();
    case 21: return s2_slot_vtable_21();
    case 22: return s2_slot_vtable_22();
    case 23: return s2_slot_vtable_23();
    case 24: return s2_slot_vtable_24();
    case 25: return s2_slot_vtable_25();
    case 26: return s2_slot_vtable_26();
    case 27: return s2_slot_vtable_27();
    case 28: return s2_slot_vtable_28();
    case 29: return s2_slot_vtable_29();
    case 30: return s2_slot_vtable_30();
    default: return s2_slot_vtable_31();
    }
}

static volatile long g_slot_mask = 0;
static volatile long g_meta_state = 0; /* 0 = uninit, 1 = initializing, 2 = ready */

static const s2_vtable_t *meta_vt(void)
{
    const s2_vtable_t *vt = s2_slot_vtable_meta();
    for (;;) {
        long st = g_meta_state;
        if (st == 2) return vt;
        if (st == 0 && s2_cas_long(&g_meta_state, 0, 1) == 0) {
            vt->init(48000.0f);
            s2_cas_long(&g_meta_state, 1, 2);
            return vt;
        }
        s2_cpu_yield();
    }
}

static int claim_slot(void)
{
    for (;;) {
        uint32_t mask = (uint32_t)g_slot_mask;
        int free_idx = -1;
        for (int i = 0; i < S2_MAX_SLOTS; i++) {
            if ((mask & (1u << i)) == 0u) { free_idx = i; break; }
        }
        if (free_idx < 0) return -1;
        if ((uint32_t)s2_cas_long(&g_slot_mask, (long)mask, (long)(mask | (1u << free_idx))) == mask)
            return free_idx;
    }
}

static void release_slot(int idx)
{
    if (idx < 0 || idx >= S2_MAX_SLOTS) return;
    for (;;) {
        uint32_t mask = (uint32_t)g_slot_mask;
        if ((uint32_t)s2_cas_long(&g_slot_mask, (long)mask, (long)(mask & ~(1u << idx))) == mask)
            return;
    }
}

s2_ctx_t *s2_create(float sample_rate)
{
    s2_ctx_t *ctx = (s2_ctx_t *)malloc(sizeof(s2_ctx_t));
    if (!ctx) return NULL;
    int slot = claim_slot();
    ctx->slot = slot;
    ctx->vt = slot_vt(slot >= 0 ? slot : 0);
    if (slot >= 0) ctx->vt->init(sample_rate);
    return ctx;
}

s2_ctx_t *s2_create_exclusive(float sample_rate)
{
    int slot = claim_slot();
    if (slot < 0) return NULL;
    s2_ctx_t *ctx = (s2_ctx_t *)malloc(sizeof(s2_ctx_t));
    if (!ctx) { release_slot(slot); return NULL; }
    ctx->slot = slot;
    ctx->vt = slot_vt(slot);
    ctx->vt->init(sample_rate);
    return ctx;
}

void s2_destroy(s2_ctx_t *ctx)
{
    if (!ctx) return;
    if (ctx->vt && ctx->slot >= 0) ctx->vt->panic();
    release_slot(ctx->slot);
    free(ctx);
}

/* Stateless immutable metadata */
int s2_param_count(void) { return meta_vt()->param_count(); }
int s2_param_meta(int index, s2_param_info_t *out) { return meta_vt()->param_meta(index, out); }
int s2_param_by_id(const char *id) { return meta_vt()->param_by_id(id); }
int s2_seq_sizeof(void) { return meta_vt()->seq_sizeof(); }

/* Instance dispatch */
void  s2_set_sample_rate(s2_ctx_t *c, float sr)             { if (c) c->vt->set_sample_rate(sr); }
void  s2_render(s2_ctx_t *c, float *l, float *r, int n)     { if (c) c->vt->render(l, r, n); }
void  s2_note(s2_ctx_t *c, int on, int note, int vel)       { if (c) c->vt->note(on, note, vel); }
void  s2_pitch_bend(s2_ctx_t *c, int val14)                 { if (c) c->vt->pitch_bend(val14); }
void  s2_cc(s2_ctx_t *c, int cc, int val)                   { if (c) c->vt->cc(cc, val); }
void  s2_panic(s2_ctx_t *c)                                 { if (c) c->vt->panic(); }
void  s2_set_transport(s2_ctx_t *c, int playing, float bpm) { if (c) c->vt->set_transport(playing, bpm); }
int   s2_get_seq_running(s2_ctx_t *c)                       { return c ? c->vt->get_seq_running() : 0; }
void  s2_set_seq_running(s2_ctx_t *c, int run)              { if (c) c->vt->set_seq_running(run); }
float s2_get_tempo(s2_ctx_t *c)                             { return c ? c->vt->get_tempo() : 120.0f; }
void  s2_set_tempo(s2_ctx_t *c, float bpm)                  { if (c) c->vt->set_tempo(bpm); }
float s2_param_get(s2_ctx_t *c, int index)                  { return c ? c->vt->param_get(index) : 0.0f; }
void  s2_param_set(s2_ctx_t *c, int index, float val)       { if (c) c->vt->param_set(index, val); }
int   s2_param_format(s2_ctx_t *c, int i, float v, char *o, int cap) { return c ? c->vt->param_format(i, v, o, cap) : 0; }
int   s2_get_prog(s2_ctx_t *c)                              { return c ? c->vt->get_prog() : 0; }
void  s2_load_prog(s2_ctx_t *c, int slot)                   { if (c) c->vt->load_prog(slot); }
void  s2_save_prog(s2_ctx_t *c, int slot)                   { if (c) c->vt->save_prog(slot); }
void  s2_init_live(s2_ctx_t *c)                             { if (c) c->vt->init_live(); }
void  s2_randomize_live(s2_ctx_t *c)                        { if (c) c->vt->randomize_live(); }
void  s2_mutate_live(s2_ctx_t *c)                           { if (c) c->vt->mutate_live(); }
void  s2_rename_live(s2_ctx_t *c, const char *name)         { if (c) c->vt->rename_live(name); }
void  s2_get_prog_name(s2_ctx_t *c, int slot, char out[10]) { if (c) c->vt->get_prog_name(slot, out); else out[0] = 0; }
void  s2_get_live_name(s2_ctx_t *c, char out[10])           { if (c) c->vt->get_live_name(out); else out[0] = 0; }
void  s2_get_draw(s2_ctx_t *c, int16_t out[16])             { if (c) c->vt->get_draw(out); }
void  s2_set_draw(s2_ctx_t *c, const int16_t in[16])        { if (c) c->vt->set_draw(in); }
void  s2_get_chop(s2_ctx_t *c, uint16_t out[4])             { if (c) c->vt->get_chop(out); }
void  s2_set_chop(s2_ctx_t *c, int tgt, uint16_t mask)      { if (c) c->vt->set_chop(tgt, mask); }
int   s2_curve_filter(s2_ctx_t *c, float *pts, int max_n)   { return c ? c->vt->curve_filter(pts, max_n) : 0; }
int   s2_curve_env(s2_ctx_t *c, float *pts, int max_n)      { return c ? c->vt->curve_env(pts, max_n) : 0; }
int   s2_curve_lfo(s2_ctx_t *c, float *pts, int max_n)      { return c ? c->vt->curve_lfo(pts, max_n) : 0; }
int   s2_seq_get_slot(s2_ctx_t *c)                          { return c ? c->vt->seq_get_slot() : 0; }
void  s2_seq_select_slot(s2_ctx_t *c, int slot)             { if (c) c->vt->seq_select_slot(slot); }
int   s2_seq_get_bytes(s2_ctx_t *c, uint8_t *dst, int cap)  { return c ? c->vt->seq_get_bytes(dst, cap) : 0; }
int   s2_seq_set_bytes(s2_ctx_t *c, const uint8_t *src, int len) { return c ? c->vt->seq_set_bytes(src, len) : -1; }
void  s2_seq_get_playhead(s2_ctx_t *c, int *a, int *b, int *r) { if (c) c->vt->seq_get_playhead(a, b, r); }
void  s2_seq_get_track(s2_ctx_t *c, int t, s2_trk_info_t *o) { if (c) c->vt->seq_get_track(t, o); }
void  s2_seq_set_track(s2_ctx_t *c, int t, int len, int div, int sw, int tr, int mu) { if (c) c->vt->seq_set_track(t, len, div, sw, tr, mu); }
void  s2_seq_get_step(s2_ctx_t *c, int t, int s, s2_step_info_t *o) { if (c) c->vt->seq_get_step(t, s, o); }
void  s2_seq_set_step(s2_ctx_t *c, int t, int s, const s2_step_info_t *in) { if (c) c->vt->seq_set_step(t, s, in); }
void  s2_seq_clear(s2_ctx_t *c, int mode)                   { if (c) c->vt->seq_clear(mode); }
void  s2_seq_record_note(s2_ctx_t *c, int t, int n, int v)  { if (c) c->vt->seq_record_note(t, n, v); }
void  s2_pack_io_rec(s2_ctx_t *c, uint8_t o[S2_IO_REC], int s) { if (c) c->vt->pack_io_rec(o, s); }
void  s2_unpack_io_rec(s2_ctx_t *c, const uint8_t i[S2_IO_REC], int live) { if (c) c->vt->unpack_io_rec(i, live); }
int   s2_get_eco(s2_ctx_t *c)                               { return c ? c->vt->get_eco() : 0; }
void  s2_set_eco(s2_ctx_t *c, int eco)                      { if (c) c->vt->set_eco(eco); }
void  s2_set_detune_cents(s2_ctx_t *c, float cents)         { if (c) c->vt->set_detune_cents(cents); }
void  s2_apply_desync(s2_ctx_t *c, int idx, int enable)     { if (c) c->vt->apply_desync(idx, enable); }
