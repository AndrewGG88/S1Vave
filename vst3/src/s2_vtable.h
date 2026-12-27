/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Andrew GG — S2Vave Native JUCE VST3 */
/* Internal per-slot function table so multiple plugin instances run on independent DSP state. */
#pragma once
#include "s2_engine.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    /* Lifecycle & audio */
    void  (*init)(float sample_rate);
    void  (*set_sample_rate)(float sample_rate);
    void  (*render)(float *out_l, float *out_r, int frames);

    /* MIDI & transport */
    void  (*note)(int on, int note, int vel);
    void  (*pitch_bend)(int val14);
    void  (*cc)(int cc, int val);
    void  (*panic)(void);
    void  (*set_transport)(int playing, float bpm);
    int   (*get_seq_running)(void);
    void  (*set_seq_running)(int run);
    float (*get_tempo)(void);
    void  (*set_tempo)(float bpm);

    /* Parameters */
    int   (*param_count)(void);
    int   (*param_meta)(int index, s2_param_info_t *out);
    float (*param_get)(int index);
    void  (*param_set)(int index, float val);
    int   (*param_by_id)(const char *id);
    int   (*param_format)(int index, float val, char *out, int cap);

    /* Presets & bank */
    int   (*get_prog)(void);
    void  (*load_prog)(int slot);
    void  (*save_prog)(int slot);
    void  (*init_live)(void);
    void  (*randomize_live)(void);
    void  (*mutate_live)(void);
    void  (*rename_live)(const char *name);
    void  (*get_prog_name)(int slot, char out[10]);
    void  (*get_live_name)(char out[10]);

    /* Draw & Chop */
    void  (*get_draw)(int16_t out[16]);
    void  (*set_draw)(const int16_t in[16]);
    void  (*get_chop)(uint16_t out[4]);
    void  (*set_chop)(int target, uint16_t mask);

    /* Live curves */
    int   (*curve_filter)(float *pts, int max_n);
    int   (*curve_env)(float *pts, int max_n);
    int   (*curve_lfo)(float *pts, int max_n);

    /* Sequencer */
    int   (*seq_sizeof)(void);
    int   (*seq_get_slot)(void);
    void  (*seq_select_slot)(int slot);
    int   (*seq_get_bytes)(uint8_t *dst, int cap);
    int   (*seq_set_bytes)(const uint8_t *src, int len);
    void  (*seq_get_playhead)(int *pos_a, int *pos_b, int *running);
    void  (*seq_get_track)(int trk, s2_trk_info_t *out);
    void  (*seq_set_track)(int trk, int len, int div, int swing, int transp, int mute);
    void  (*seq_get_step)(int trk, int step, s2_step_info_t *out);
    void  (*seq_set_step)(int trk, int step, const s2_step_info_t *in);
    void  (*seq_clear)(int mode);
    void  (*seq_record_note)(int trk, int note, int vel);

    /* Binary 138-byte IO_REC */
    void  (*pack_io_rec)(uint8_t out[S2_IO_REC], int slot);
    void  (*unpack_io_rec)(const uint8_t in[S2_IO_REC], int as_live);

    /* Eco / HQ mode */
    int   (*get_eco)(void);
    void  (*set_eco)(int eco);

    /* Unison stack helpers */
    void  (*set_detune_cents)(float cents);
    void  (*apply_desync)(int copy_index, int enable);
} s2_vtable_t;

#ifdef __cplusplus
}
#endif
