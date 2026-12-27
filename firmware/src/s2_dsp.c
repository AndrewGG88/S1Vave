/* SPDX-License-Identifier: GPL-3.0-only */
/* S2Vave DSP in its own translation unit: compiled at -O2 with single-precision
 * FPU flags (tools/build.py), while platform/USB/UI in s1vave.c stay at -Os. */
#define S2_SPLIT_DSP 1
#define S2_PUB
#define FS 44100u
#define HALF_FRAMES 256u
#define NBLOB 8u
#include <stdint.h>
#include "fm1_time.h"
#include "fm1_dual.h"
#if MELODEE_DUAL_CORE
#include "fm1_multicore.h"
#define S2_PAR_SUBMIT(fn, ctx) audio_worker_submit((fn), (ctx))
#define S2_PAR_JOIN() audio_worker_join()
#define S2_PAR_CHECK() audio_worker_check()
int s2_core1_start(uint32_t power_ok, uint32_t early)
{
    return fm1_core1_boot_allowed(power_ok, early) ? fm1_multicore_start() : 0;
}
int s2_core1_online(void) { return audio_worker_online; }
#if MELODEE_AUDIO_PROFILE
uint32_t s2_core1_job_ticks(void)  { return audio_worker.job_ticks; }
uint32_t s2_core1_wait_ticks(void) { return audio_worker.wait_ticks; }
#else
uint32_t s2_core1_job_ticks(void)  { return 0u; }
uint32_t s2_core1_wait_ticks(void) { return 0u; }
#endif
#else
int s2_core1_start(uint32_t power_ok, uint32_t early) { (void)power_ok; (void)early; return 0; }
int s2_core1_online(void) { return 0; }
uint32_t s2_core1_job_ticks(void)  { return 0u; }
uint32_t s2_core1_wait_ticks(void) { return 0u; }
#endif
#include "obv_dsp.h"
#include "obv_params.h"
#include "obv_patches.h"
#include "obv_fx.h"
#include "obv_engine.h"
#include "obv_seq.h"

void s2_set_cut_reso(uint32_t part, int32_t cut_sm, int32_t reso_sm)
{
    pt[part & 1u].cut_sm = cut_sm;
    pt[part & 1u].reso_sm = reso_sm;
}

void s2_arp_q_flush(void) { arp_qr = arp_qw; }

void s2_app_audio(int32_t *out, uint32_t n)
{
    uint32_t t0 = fm1_ticks();
    engine_audio(out, n);
    uint32_t dt = fm1_ticks() - t0;
    ui_render_us = dt / FM1_TICKS_PER_US;
    if (dt > n * 435u) voice_shed();
}
