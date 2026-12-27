/* SPDX-License-Identifier: GPL-3.0-only */
/* Extern declarations for symbols compiled in s2_dsp.c (S2_SPLIT_DSP). */
#ifndef S2_DSP_EXTERN_H
#define S2_DSP_EXTERN_H

#define NV 8u
#define SCOPE_N 240u
#define SEQ_STEPS 256u
#define SEQ_CHORD 4u
#define GATE_TIE 127u
#define NPAT NBLOB
#define PAT_MAGIC 0x31535653u
#define STEP_OFF 0x80u
#define B_PROG pad[0]
#define B_DRY pad[1]

typedef struct { uint8_t note[SEQ_CHORD], vel, gate, ratch, chance; } step_t;
typedef struct { uint16_t len; uint8_t div, swing; int8_t transp; uint8_t mute, pad[2]; } seqtrk_t;
typedef struct {
    uint32_t magic;
    seqtrk_t trk[2];
    step_t st[SEQ_STEPS];
    int16_t draw_table[16];
    uint16_t chop_mask[4];
    int8_t master_prob;
    uint8_t step_loop_start;
    uint8_t step_loop_end;
    uint8_t tempo;
    uint8_t pad[4];
} pattern_t;

/* obv_fx.h */
extern uint8_t hq_mode;

/* obv_engine.h */
extern patch_t live, live_b, live_bq;
extern volatile uint32_t engine_ready;
extern volatile uint32_t ctl_bq_swap;
extern volatile int32_t ctl_bend;
extern volatile uint32_t ctl_sustain, ctl_hold, ctl_cc7;
extern volatile int32_t ctl_vib;
extern volatile int32_t ctl_tune8;
extern volatile uint32_t ctl_tempo, ctl_ext_quarter;
extern volatile uint32_t ctl_arp_restart, ctl_panic;
extern volatile uint32_t ctl_arp_on;
extern volatile uint32_t ctl_arp_type;
extern volatile uint32_t ctl_arp_rate;
extern volatile uint32_t ctl_note_pri;
extern volatile int32_t ui_vlevel[NV];
extern volatile uint8_t ui_vnote[NV];
extern volatile uint8_t ui_vgate[NV];
extern volatile uint32_t ui_render_us, ui_arp_step;
extern int16_t scope[SCOPE_N];
extern volatile uint32_t scope_state, scope_stride;
extern volatile uint32_t ctl_click, ctl_count, ui_seq_count;
extern volatile int32_t patch_fade_q15;
extern volatile int32_t patch_fade_step;
extern volatile uint32_t patch_pending;
extern volatile uint8_t patch_pending_valid;
extern volatile uint8_t patch_swapped;

void note_event_p(uint32_t part, uint32_t on, uint32_t note, uint32_t vel);
uint32_t engine_get_poly_limit(void);
void engine_set_poly_limit(uint32_t lim);
void mutate_patch_params(patch_t *p, uint32_t *rng);
void engine_audio(int32_t *out, uint32_t n);
int engine_quiet(void);
void engine_init(void);

/* obv_seq.h */
extern pattern_t pat;
extern int16_t live_draw[2][16];
extern uint16_t live_chop[2][4];
extern volatile uint32_t ctl_seq_run, ctl_seq_restart;
extern pattern_t pat_q, pat_old;
extern volatile uint32_t ctl_pat_swap, ctl_pat_keep, ui_pat_swapped;
extern volatile uint32_t ui_seq_pos[2], ui_seq_frac[2], ui_seq_dur[2], ui_seq_ticks, ui_seq_beat;
step_t *seq_step(uint32_t t, uint32_t i);
void step_clear(step_t *s);
void pat_init(pattern_t *p);
void pat_factory(uint32_t n, pattern_t *p);

/* s2_dsp.c helpers */
void s2_set_cut_reso(uint32_t part, int32_t cut_sm, int32_t reso_sm);
void s2_arp_q_flush(void);
void s2_app_audio(int32_t *out, uint32_t n);
int s2_core1_start(uint32_t power_ok, uint32_t early);
int s2_core1_online(void);
uint32_t s2_core1_job_ticks(void);
uint32_t s2_core1_wait_ticks(void);

#endif /* S2_DSP_EXTERN_H */
