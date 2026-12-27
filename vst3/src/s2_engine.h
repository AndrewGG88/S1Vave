/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Andrew GG — S2Vave Native JUCE VST3 */
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define S2_NPROG       128
#define S2_LIVE_SLOT   0xFF
#define S2_NPAT        8
#define S2_PATCH_BYTES 96
#define S2_PATCH_NAME  9
#define S2_IO_REC      138
#define S2_SEQ_STEPS   256
#define S2_SEQ_CHORD   4

typedef struct s2_ctx s2_ctx_t;

typedef struct {
    const char *id;
    const char *name;
    const char *group;
    const char *unit;
    float min_v;
    float max_v;
    float def_v;
    int steps;
    int n_choices;
    const char *const *choices;
    int is_bipolar;
} s2_param_info_t;

typedef struct {
    int len;
    int div;
    int swing;
    int transp;
    int mute;
} s2_trk_info_t;

typedef struct {
    uint8_t note[S2_SEQ_CHORD];
    uint8_t vel;
    uint8_t gate;
    uint8_t ratch;
    uint8_t chance;
} s2_step_info_t;

/* Instance lifecycle (thread-safe multi-instance slot pool) */
s2_ctx_t *s2_create(float sample_rate);
s2_ctx_t *s2_create_exclusive(float sample_rate);
void      s2_destroy(s2_ctx_t *ctx);

/* Unison stack helpers */
void s2_set_detune_cents(s2_ctx_t *ctx, float cents);
void s2_apply_desync(s2_ctx_t *ctx, int copy_index, int enable);

/* Lifecycle & audio */
void s2_set_sample_rate(s2_ctx_t *ctx, float sample_rate);
void s2_render(s2_ctx_t *ctx, float *out_l, float *out_r, int frames);

/* MIDI & transport */
void  s2_note(s2_ctx_t *ctx, int on, int note, int vel);
void  s2_pitch_bend(s2_ctx_t *ctx, int val14);
void  s2_cc(s2_ctx_t *ctx, int cc, int val);
void  s2_panic(s2_ctx_t *ctx);
void  s2_set_transport(s2_ctx_t *ctx, int playing, float bpm);
int   s2_get_seq_running(s2_ctx_t *ctx);
void  s2_set_seq_running(s2_ctx_t *ctx, int run);
float s2_get_tempo(s2_ctx_t *ctx);
void  s2_set_tempo(s2_ctx_t *ctx, float bpm);

/* Stateless immutable parameter metadata (safe to call from any thread) */
int   s2_param_count(void);
int   s2_param_meta(int index, s2_param_info_t *out);
int   s2_param_by_id(const char *id);

/* Instance parameter access */
float s2_param_get(s2_ctx_t *ctx, int index);
void  s2_param_set(s2_ctx_t *ctx, int index, float val);
int   s2_param_format(s2_ctx_t *ctx, int index, float val, char *out, int cap);

/* Presets & bank (99 slots) */
int  s2_get_prog(s2_ctx_t *ctx);
void s2_load_prog(s2_ctx_t *ctx, int slot);
void s2_save_prog(s2_ctx_t *ctx, int slot);
void s2_init_live(s2_ctx_t *ctx);
void s2_randomize_live(s2_ctx_t *ctx);
void s2_mutate_live(s2_ctx_t *ctx);
void s2_rename_live(s2_ctx_t *ctx, const char *name);
void s2_get_prog_name(s2_ctx_t *ctx, int slot, char out[10]);
void s2_get_live_name(s2_ctx_t *ctx, char out[10]);

/* Draw & Chop */
void s2_get_draw(s2_ctx_t *ctx, int16_t out[16]);
void s2_set_draw(s2_ctx_t *ctx, const int16_t in[16]);
void s2_get_chop(s2_ctx_t *ctx, uint16_t out[4]);
void s2_set_chop(s2_ctx_t *ctx, int target, uint16_t mask);

/* Live curves (0..1) */
int s2_curve_filter(s2_ctx_t *ctx, float *pts, int max_n);
int s2_curve_env(s2_ctx_t *ctx, float *pts, int max_n);
int s2_curve_lfo(s2_ctx_t *ctx, float *pts, int max_n);

/* Sequencer (8 slots, 256 shared steps) */
int  s2_seq_sizeof(void); /* stateless */
int  s2_seq_get_slot(s2_ctx_t *ctx);
void s2_seq_select_slot(s2_ctx_t *ctx, int slot);
int  s2_seq_get_bytes(s2_ctx_t *ctx, uint8_t *dst, int cap);
int  s2_seq_set_bytes(s2_ctx_t *ctx, const uint8_t *src, int len);
void s2_seq_get_playhead(s2_ctx_t *ctx, int *pos_a, int *pos_b, int *running);
void s2_seq_get_track(s2_ctx_t *ctx, int trk, s2_trk_info_t *out);
void s2_seq_set_track(s2_ctx_t *ctx, int trk, int len, int div, int swing, int transp, int mute);
void s2_seq_get_step(s2_ctx_t *ctx, int trk, int step, s2_step_info_t *out);
void s2_seq_set_step(s2_ctx_t *ctx, int trk, int step, const s2_step_info_t *in);
void s2_seq_clear(s2_ctx_t *ctx, int mode); /* 0 = Track A, 1 = Track B, 2 = Pattern */
void s2_seq_record_note(s2_ctx_t *ctx, int trk, int note, int vel);

/* Binary 138-byte IO_REC (FXP / FXB / FM-1 SysEx compatible) */
void s2_pack_io_rec(s2_ctx_t *ctx, uint8_t out[S2_IO_REC], int slot); /* 0x7F = live, 0..98 = bank */
void s2_unpack_io_rec(s2_ctx_t *ctx, const uint8_t in[S2_IO_REC], int as_live);

/* Eco / HQ mode */
int  s2_get_eco(s2_ctx_t *ctx);
void s2_set_eco(s2_ctx_t *ctx, int eco);

#ifdef __cplusplus
}
#endif
