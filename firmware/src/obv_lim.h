/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Kris Bishop (bk40-home), Andrew GG — S2Vave lookahead output limiter */
/* Transparent 16-sample lookahead stereo output limiter (ported from M-Vsynth2 vs_lim.c).
 * Zero-multiply passthrough whenever peaks stay below 0.97 full scale (OL_CEIL = 31784).
 * Pure integer C with no 64-bit hardware division (safe on JieLi AC791N / pi32v2 and WASM). */
#ifndef OBV_LIM_H
#define OBV_LIM_H
#include <stdint.h>

#define OBV_LIM_N   16u
#define OBV_OL_ONE  (1 << 30)       /* gain 1.0 (Q30) */
#define OBV_OL_CEIL 31784           /* 0.97 * 32767 (Q15) */
#define OBV_OL_REL  3893443         /* 2^30 * 16 / 4410 (~100 ms release at 44.1 kHz) */
#define OBV_OL_SH   4               /* log2(OBV_LIM_N) */

typedef struct {
    int32_t held[2u * OBV_LIM_N];
    int32_t g, tgt;
    uint8_t pending;
} obv_lim_t;

static inline uint32_t obv_udiv64_32(uint64_t num, uint32_t den)
{
    uint64_t rem = num >> 32;
    uint32_t lo = (uint32_t)num;
    uint32_t q = 0;
    if (den == 0u || rem >= den) return 0xFFFFFFFFu;
    for (int i = 0; i < 32; i++) {
        rem = (rem << 1) | (lo >> 31);
        lo <<= 1;
        q <<= 1;
        if (rem >= den) {
            rem -= den;
            q |= 1u;
        }
    }
    return q;
}

static inline void obv_lim_init(obv_lim_t *l)
{
    for (uint32_t i = 0; i < 2u * OBV_LIM_N; i++) l->held[i] = 0;
    l->g = OBV_OL_ONE;
    l->tgt = OBV_OL_ONE;
    l->pending = 0;
}

static inline void obv_lim_block(obv_lim_t *l, int32_t *out)
{
    uint32_t i, peak = 0, nz = 0;
    int32_t tgt, end, step, g;
    for (i = 0; i < 2u * OBV_LIM_N; i++) {
        uint32_t a = (uint32_t)(out[i] < 0 ? -out[i] : out[i]);
        if (a > peak) peak = a;
        nz |= a;
    }
    tgt = peak > OBV_OL_CEIL ? (int32_t)obv_udiv64_32((uint64_t)OBV_OL_CEIL << 30, peak) : OBV_OL_ONE;
    end = l->g + OBV_OL_REL;
    if (end > l->tgt) end = l->tgt;
    if (end > tgt) end = tgt;
    step = (end - l->g) >> OBV_OL_SH;
    g = l->g;
    for (i = 0; i < OBV_LIM_N; i++) {
        int32_t nl = out[2u * i], nr = out[2u * i + 1u];
        if (g == OBV_OL_ONE && step == 0) {
            out[2u * i] = l->held[2u * i];
            out[2u * i + 1u] = l->held[2u * i + 1u];
        } else {
            g = (i + 1u == OBV_LIM_N) ? end : (g + step);
            out[2u * i] = (int32_t)(((int64_t)l->held[2u * i] * g) >> 30);
            out[2u * i + 1u] = (int32_t)(((int64_t)l->held[2u * i + 1u] * g) >> 30);
        }
        l->held[2u * i] = nl;
        l->held[2u * i + 1u] = nr;
    }
    l->g = end;
    l->tgt = tgt;
    l->pending = (uint8_t)(nz != 0u);
}

#endif /* OBV_LIM_H */
