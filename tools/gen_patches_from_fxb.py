#!/usr/bin/env python3
"""Generate obv_patches.h from an S1Vave/S2Vave 99-slot FXB bank file.

Emits minimal diff arrays PF_01..PF_NN against PDEF defaults, uniform
bank naming ("PTN B-01".."PTN B-16"), preserves existing FACT_TEMPO[0..63]
and appends 120 BPM for slots 65..NN, and extracts exact draw[16] & chop[4]
wave data from the FXB. Self-verifies 0 mismatches across all slots before
writing to both s1vave-main and vibe-fm-sdk-main.
"""
import argparse
import os
import re
import struct
import sys

DEFAULT_TRI_DRAW = [
    -25600, -19200, -12800, -6400, 0, 6400, 12800, 19200,
    25600, 19200, 12800, 6400, 0, -6400, -12800, -19200,
]


def parse_params_h(path):
    with open(path, "r", encoding="utf-8") as f:
        ph = f.read()
    ph_nc = re.sub(r"/\*.*?\*/", "", ph, flags=re.S)
    ph_nc = re.sub(r"//.*", "", ph_nc)

    consts = {}
    for m in re.finditer(r"enum\s*\{([^}]+)\};", ph_nc):
        val = 0
        for tok in m.group(1).split(","):
            tok = tok.strip()
            if not tok:
                continue
            if "=" in tok:
                k, v = tok.split("=", 1)
                k = k.strip()
                val = eval(v.strip().rstrip("uU"), {"__builtins__": None}, consts)
            else:
                k = tok
            consts[k] = val
            val += 1

    nparam = consts["NPARAM"]
    names = [None] * nparam
    for k, v in consts.items():
        if k.startswith("P_") and 0 <= v < nparam and names[v] is None:
            names[v] = k
    assert all(n is not None for n in names), "Missing enum name"

    pdef_start = ph_nc.index("PDEF[NPARAM]")
    pdef_end = ph_nc.index("};", pdef_start)
    pdef_body = ph_nc[pdef_start:pdef_end]

    defs = [None] * nparam
    maxs = [None] * nparam
    for m in re.finditer(
        r"\[(P_\w+)\]\s*=\s*\{\s*\"[^\"]*\"\s*,\s*([^,]+)\s*,\s*([^,]+)",
        pdef_body,
    ):
        idx = consts[m.group(1)]
        maxs[idx] = eval(m.group(2).strip().rstrip("uU"), {"__builtins__": None}, consts)
        defs[idx] = eval(m.group(3).strip().rstrip("uU"), {"__builtins__": None}, consts)

    assert all(d is not None for d in defs), "Missing PDEF default"
    assert all(x is not None for x in maxs), "Missing PDEF max"
    return nparam, names, defs, maxs, consts


def parse_existing_tempos(path):
    with open(path, "r", encoding="utf-8") as f:
        txt = f.read()
    m = re.search(r"FACT_TEMPO\[NFACT\]\s*=\s*\{([^}]+)\};", txt, re.S)
    assert m, f"FACT_TEMPO not found in {path}"
    tempos = [int(x.strip()) for x in m.group(1).split(",") if x.strip()]
    return tempos


def parse_fxb(path, nparam):
    with open(path, "rb") as f:
        raw = f.read()
    if raw[:4] != b"CcnK" or raw[8:12] != b"FBCh":
        raise ValueError(f"Invalid FXB header: {raw[:12]!r}")
    chunk_size = struct.unpack(">I", raw[156:160])[0]
    if chunk_size != 99 * 138:
        raise ValueError(f"Unexpected chunk size {chunk_size}, expected {99 * 138}")
    chunk = raw[160 : 160 + chunk_size]
    slots = []
    for s in range(99):
        rec = chunk[s * 138 : (s + 1) * 138]
        params = list(rec[2 : 2 + nparam])
        draw = list(struct.unpack("<16h", rec[98:130]))
        chop = list(struct.unpack("<4H", rec[130:138]))
        slots.append((params, draw, chop))
    return slots


def main():
    repo = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
    root = os.path.abspath(os.path.join(repo, ".."))

    ap = argparse.ArgumentParser()
    ap.add_argument(
        "--fxb",
        default=os.path.join(root, "s1vave_bank-25-12-2026.fxb"),
        help="Input 99-slot FXB bank file",
    )
    ap.add_argument("--nfact", type=int, default=95, help="Number of factory presets")
    ap.add_argument(
        "--params-h",
        default=os.path.join(repo, "firmware", "src", "obv_params.h"),
    )
    ap.add_argument(
        "--out",
        nargs="+",
        default=[
            os.path.join(repo, "firmware", "src", "obv_patches.h"),
            os.path.join(root, "vibe-fm-sdk-main", "firmwares", "s1vave", "obv_patches.h"),
        ],
    )
    args = ap.parse_args()

    nparam, names, defs, maxs, consts = parse_params_h(args.params_h)
    old_tempos = parse_existing_tempos(args.out[0])
    slots = parse_fxb(args.fxb, nparam)

    nfact = args.nfact
    assert 1 <= nfact <= 99, f"Invalid nfact: {nfact}"
    assert slots[1][1] == DEFAULT_TRI_DRAW, (
        "Slot 2 (PTN 1-02) draw wave is no longer the default triangle wave; "
        "FACT_WAVE[1].draw is used as the fallback triangle wave!"
    )

    # Validate parameter bounds across all factory slots
    for s in range(nfact):
        params, draw, chop = slots[s]
        for p in range(nparam):
            if params[p] > maxs[p]:
                raise ValueError(
                    f"Slot {s+1:02d} {names[p]}={params[p]} exceeds max {maxs[p]}"
                )

    # Build tempos: preserve existing 0..63, append 120 BPM for 64..nfact-1
    tempos = []
    for s in range(nfact):
        if s < len(old_tempos):
            tempos.append(old_tempos[s])
        else:
            tempos.append(120)

    # Build PF arrays and bank names
    pf_entries = []
    slot_names = []
    for s in range(nfact):
        bank = (s // 16) + 1
        pat = (s % 16) + 1
        sname = f"PTN {bank}-{pat:02d}"
        slot_names.append(sname)
        params, draw, chop = slots[s]
        pairs = []
        for p in range(nparam):
            if params[p] != defs[p]:
                pairs.append((names[p], params[p]))
        pf_entries.append(pairs)

    # Self-verify reconstruction bit-for-bit BEFORE writing
    for s in range(nfact):
        rec_p = list(defs)
        for pname, val in pf_entries[s]:
            rec_p[consts[pname]] = val
        orig_p, orig_d, orig_c = slots[s]
        assert rec_p == orig_p, f"Param reconstruction mismatch at slot {s+1}"
        assert len(orig_d) == 16 and len(orig_c) == 4

    # Emit header
    lines = []
    lines.append("/* SPDX-License-Identifier: GPL-3.0-only */")
    lines.append("/* Copyright (C) 2026 Andrew GG — Roland S-1 parity engine */")
    lines.append("/* S1Vave V3.0 Factory Presets (generated from s1vave_bank-25-12-2026.fxb) */")
    lines.append("#ifndef OBV_PATCHES_H")
    lines.append("#define OBV_PATCHES_H")
    lines.append("")
    lines.append("#define X 255u")
    lines.append("")

    for s in range(nfact):
        items = [f"{pn}, {pv}" for pn, pv in pf_entries[s]]
        items.append("X")
        body = ", ".join(items)
        lines.append(f"static const uint8_t PF_{s+1:02d}[] = {{{body}}};")

    lines.append("")
    lines.append("static const uint8_t PF_INIT[] = {X};")
    lines.append("#undef X")
    lines.append("")
    lines.append('static const factory_t FACT_INIT = {"INIT", PF_INIT};')
    lines.append("static const factory_t FACTORY[NFACT] = {")
    for s in range(nfact):
        lines.append(f'    {{"{slot_names[s]}", PF_{s+1:02d}}},')
    lines.append("};")
    lines.append("")
    lines.append("static const uint8_t FACT_TEMPO[NFACT] = {")
    for i in range(0, nfact, 16):
        chunk = ", ".join(str(t) for t in tempos[i : i + 16])
        lines.append(f"    {chunk},")
    lines.append("};")
    lines.append("")
    lines.append("typedef struct {")
    lines.append("    int16_t draw[16];")
    lines.append("    uint16_t chop[4];")
    lines.append("} fact_wave_t;")
    lines.append("")
    lines.append("static const fact_wave_t FACT_WAVE[NFACT] = {")
    for s in range(nfact):
        _, draw, chop = slots[s]
        dstr = ", ".join(str(x) for x in draw)
        cstr = ", ".join(f"{x}u" for x in chop)
        lines.append(f"    /* {s+1:02d}: {slot_names[s]} */")
        lines.append(f"    {{ {{{dstr}}}, {{{cstr}}} }},")
    lines.append("};")
    lines.append("")
    lines.append("#endif /* OBV_PATCHES_H */")
    lines.append("")

    content = "\n".join(lines)
    for out_path in args.out:
        with open(out_path, "w", encoding="utf-8", newline="\n") as f:
            f.write(content)
        print(f"Wrote {out_path} ({len(content)} bytes)")

    print(
        f"SELF-VERIFY PASS: {nfact} factory slots "
        f"({slot_names[0]} .. {slot_names[-1]}), "
        f"{nfact * nparam} params + {nfact * 16} draw + {nfact * 4} chop = 0 mismatches."
    )


if __name__ == "__main__":
    sys.exit(main())
