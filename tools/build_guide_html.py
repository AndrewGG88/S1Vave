#!/usr/bin/env python3
"""Generate a self-contained, offline-ready HTML manual from docs/S1VAVE_V3_GUIDE.md.

Zero external dependencies. Works directly via file:/// in any modern browser.
Includes sticky sidebar TOC, scroll-spy, live search, responsive OLED snapshot cards,
click-to-zoom lightbox, and clean @media print CSS for Save-as-PDF.
"""

from __future__ import annotations

import html
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC_MD = ROOT / "docs" / "S1VAVE_V3_GUIDE.md"
OUT_HTML = ROOT / "docs" / "S1VAVE_V3_GUIDE.html"

IMG_CELL_RE = re.compile(r"^\s*!\[([^\]]*)\]\(([^)]+)\)\s*$")
INLINE_RE = re.compile(
    r"(`[^`]+`)"                                      # 1: inline code
    r"|(!\[([^\]]*)\]\(([^)]+)\))"                    # 2: image (3: alt, 4: src)
    r"|(\[([^\]]+)\]\(([^)]+)\))"                     # 5: link (6: text, 7: href)
    r"|(\*\*([^*]+)\*\*)"                             # 8: bold (9: text)
    r"|(\*([^*\n]+)\*)"                               # 10: italic (11: text)
)


def gh_slug(text: str) -> str:
    """GitHub-compatible heading anchor slug."""
    plain = re.sub(r"`([^`]*)`", r"\1", text)
    plain = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", plain)
    plain = re.sub(r"[*_]", "", plain)
    plain = plain.lower().strip()
    plain = re.sub(r"[^a-z0-9\s\-]", "", plain)
    plain = re.sub(r"\s+", "-", plain)
    return plain


def render_inline(text: str) -> str:
    """Render inline Markdown (code, images, links, bold, italic) safely."""
    out: list[str] = []
    pos = 0
    for m in INLINE_RE.finditer(text):
        if m.start() > pos:
            out.append(html.escape(text[pos : m.start()]))
        if m.group(1) is not None:
            code = m.group(1)[1:-1]
            out.append(f"<code>{html.escape(code)}</code>")
        elif m.group(2) is not None:
            alt = html.escape(m.group(3), quote=True)
            src = html.escape(m.group(4), quote=True)
            cls = "snapshot-img svg-diagram" if src.endswith(".svg") else "snapshot-img"
            out.append(f'<img class="{cls}" src="{src}" alt="{alt}" loading="lazy" data-zoom="1">')
        elif m.group(5) is not None:
            label = render_inline(m.group(6))
            href = html.escape(m.group(7), quote=True)
            extra = ' target="_blank" rel="noopener noreferrer"' if href.startswith(("http://", "https://")) else ""
            out.append(f'<a href="{href}"{extra}>{label}</a>')
        elif m.group(8) is not None:
            out.append(f"<strong>{render_inline(m.group(9))}</strong>")
        elif m.group(10) is not None:
            out.append(f"<em>{render_inline(m.group(11))}</em>")
        pos = m.end()
    if pos < len(text):
        out.append(html.escape(text[pos:]))
    return "".join(out)


def split_table_row(line: str) -> list[str]:
    s = line.strip()
    if s.startswith("|"):
        s = s[1:]
    if s.endswith("|"):
        s = s[:-1]
    return [c.strip() for c in s.split("|")]


def is_sep_row(line: str) -> bool:
    s = line.strip()
    if "|" not in s:
        return False
    cells = split_table_row(s)
    return bool(cells) and all(re.match(r"^:?-{2,}:?$", c.replace(" ", "")) for c in cells)


def parse_alignments(sep_line: str) -> list[str]:
    aligns: list[str] = []
    for c in split_table_row(sep_line):
        cs = c.strip()
        if cs.startswith(":") and cs.endswith(":"):
            aligns.append("center")
        elif cs.endswith(":"):
            aligns.append("right")
        else:
            aligns.append("left")
    return aligns


def render_table(headers: list[str], sep_line: str, rows: list[list[str]]) -> str:
    # Detect OLED snapshot gallery tables: all body cells are pure markdown images
    is_gallery = bool(rows) and all(
        all(IMG_CELL_RE.match(cell) for cell in row) for row in rows
    )
    if is_gallery:
        ncols = max(len(headers), max(len(r) for r in rows))
        cols_cls = "cols-2" if ncols <= 2 else "cols-3"
        cards: list[str] = []
        for r_idx, row in enumerate(rows):
            for c_idx, cell in enumerate(row):
                m = IMG_CELL_RE.match(cell)
                if not m:
                    continue
                alt = html.escape(m.group(1), quote=True)
                src = html.escape(m.group(2), quote=True)
                cap_raw = headers[c_idx] if r_idx == 0 and c_idx < len(headers) else m.group(1)
                cap_html = render_inline(cap_raw)
                cards.append(
                    f'<figure class="oled-card">'
                    f'<div class="oled-bezel">'
                    f'<img class="oled-shot" src="{src}" alt="{alt}" loading="lazy" data-zoom="1">'
                    f'</div>'
                    f'<figcaption>{cap_html}</figcaption>'
                    f'</figure>'
                )
        return f'<div class="oled-grid {cols_cls}">\n' + "\n".join(cards) + "\n</div>"

    aligns = parse_alignments(sep_line)
    parts = ['<div class="table-wrap"><table class="data-table">', "<thead><tr>"]
    for i, h in enumerate(headers):
        al = aligns[i] if i < len(aligns) else "left"
        parts.append(f'<th style="text-align:{al}">{render_inline(h)}</th>')
    parts.append("</tr></thead><tbody>")
    for row in rows:
        parts.append("<tr>")
        for i, cell in enumerate(row):
            al = aligns[i] if i < len(aligns) else "left"
            parts.append(f'<td style="text-align:{al}">{render_inline(cell)}</td>')
        parts.append("</tr>")
    parts.append("</tbody></table></div>")
    return "".join(parts)


def convert_markdown(md: str) -> tuple[str, list[tuple[int, str, str]]]:
    """Return (body_html, toc_entries[(level, slug, plain_title)])."""
    lines = md.splitlines()
    out: list[str] = []
    toc: list[tuple[int, str, str]] = []
    used_slugs: dict[str, int] = {}
    i = 0
    n = len(lines)
    skip_md_toc = False

    def unique_slug(raw: str) -> str:
        base = gh_slug(raw) or "section"
        cnt = used_slugs.get(base, 0)
        used_slugs[base] = cnt + 1
        return base if cnt == 0 else f"{base}-{cnt}"

    while i < n:
        line = lines[i]
        stripped = line.strip()

        if not stripped:
            i += 1
            continue

        # Skip the duplicate Markdown "Table of Contents" section since we have a sticky sidebar TOC
        if re.match(r"^##\s+Table of Contents\s*$", stripped, re.IGNORECASE):
            skip_md_toc = True
            i += 1
            continue
        if skip_md_toc:
            if stripped.startswith("---") or re.match(r"^##\s+", stripped):
                skip_md_toc = False
                if stripped.startswith("---"):
                    i += 1
            else:
                i += 1
                continue

        # Fenced code block
        if stripped.startswith("```"):
            lang = stripped[3:].strip()
            i += 1
            code_lines: list[str] = []
            while i < n and not lines[i].strip().startswith("```"):
                code_lines.append(lines[i])
                i += 1
            i += 1  # consume closing ```
            cls = f' class="language-{html.escape(lang)}"' if lang else ""
            code_html = html.escape("\n".join(code_lines))
            out.append(f'<pre class="code-block"><code{cls}>{code_html}</code></pre>')
            continue

        # Horizontal rule
        if re.match(r"^-{3,}\s*$", stripped):
            out.append("<hr>")
            i += 1
            continue

        # Headings
        hm = re.match(r"^(#{1,4})\s+(.+?)\s*$", line)
        if hm:
            lvl = len(hm.group(1))
            raw_title = hm.group(2)
            slug = unique_slug(raw_title)
            if lvl in (2, 3):
                plain = re.sub(r"[`*]", "", raw_title)
                toc.append((lvl, slug, plain))
            if lvl == 1:
                out.append(f'<h1 id="{slug}" class="doc-title">{render_inline(raw_title)}</h1>')
            else:
                out.append(
                    f'<h{lvl} id="{slug}">{render_inline(raw_title)}'
                    f' <a class="anchor" href="#{slug}" aria-label="Link to section">#</a></h{lvl}>'
                )
            i += 1
            continue

        # Centered HTML image block (<p align="center">...</p>)
        if stripped.startswith("<p align=\"center\">"):
            block_lines = [stripped]
            while i + 1 < n and "</p>" not in block_lines[-1]:
                i += 1
                block_lines.append(lines[i].strip())
            i += 1
            block = " ".join(block_lines)
            im = re.search(r'<img\s+[^>]*src="([^"]+)"[^>]*alt="([^"]*)"[^>]*/?>', block)
            if im:
                src = html.escape(im.group(1), quote=True)
                alt = html.escape(im.group(2), quote=True)
                out.append(
                    f'<figure class="hero-figure">'
                    f'<img class="snapshot-img" src="{src}" alt="{alt}" loading="lazy" data-zoom="1">'
                    f'<figcaption>{alt}</figcaption>'
                    f'</figure>'
                )
            else:
                out.append(block)
            continue

        # Blockquote
        if stripped.startswith(">"):
            bq_lines: list[str] = []
            while i < n and lines[i].strip().startswith(">"):
                bq_lines.append(re.sub(r"^>\s?", "", lines[i].strip()))
                i += 1
            inner = " ".join(bq_lines)
            out.append(f'<blockquote class="callout">{render_inline(inner)}</blockquote>')
            continue

        # GFM Table
        if "|" in line and i + 1 < n and is_sep_row(lines[i + 1]):
            headers = split_table_row(line)
            sep_line = lines[i + 1]
            i += 2
            rows: list[list[str]] = []
            while i < n and lines[i].strip() and "|" in lines[i]:
                rows.append(split_table_row(lines[i]))
                i += 1
            out.append(render_table(headers, sep_line, rows))
            continue

        # Standalone image paragraph
        im_only = IMG_CELL_RE.match(stripped)
        if im_only:
            alt = html.escape(im_only.group(1), quote=True)
            src = html.escape(im_only.group(2), quote=True)
            is_svg = src.endswith(".svg")
            cls = "hero-figure svg-figure" if is_svg else "hero-figure"
            out.append(
                f'<figure class="{cls}">'
                f'<img class="snapshot-img" src="{src}" alt="{alt}" loading="lazy" data-zoom="1">'
                f'<figcaption>{alt}</figcaption>'
                f'</figure>'
            )
            i += 1
            continue

        # Unordered list
        if re.match(r"^[-*]\s+", stripped):
            items: list[str] = []
            while i < n and re.match(r"^\s*[-*]\s+", lines[i]):
                item_txt = re.sub(r"^\s*[-*]\s+", "", lines[i]).strip()
                items.append(f"<li>{render_inline(item_txt)}</li>")
                i += 1
            out.append("<ul>" + "".join(items) + "</ul>")
            continue

        # Ordered list
        if re.match(r"^\d+\.\s+", stripped):
            items = []
            while i < n and re.match(r"^\s*\d+\.\s+", lines[i]):
                item_txt = re.sub(r"^\s*\d+\.\s+", "", lines[i]).strip()
                items.append(f"<li>{render_inline(item_txt)}</li>")
                i += 1
            out.append("<ol>" + "".join(items) + "</ol>")
            continue

        # Paragraph
        para: list[str] = []
        while (
            i < n
            and lines[i].strip()
            and not lines[i].strip().startswith(("#", "```", ">", "---", "<p align="))
            and not re.match(r"^([-*]|\d+\.)\s+", lines[i].strip())
            and not ("|" in lines[i] and i + 1 < n and is_sep_row(lines[i + 1]))
        ):
            para.append(lines[i].strip())
            i += 1
        out.append(f"<p>{render_inline(' '.join(para))}</p>")

    return "\n".join(out), toc


def build_toc_html(toc: list[tuple[int, str, str]]) -> str:
    items: list[str] = []
    for lvl, slug, title in toc:
        cls = "toc-h2" if lvl == 2 else "toc-h3"
        items.append(f'<a class="{cls}" href="#{html.escape(slug)}">{html.escape(title)}</a>')
    return "\n".join(items)


TEMPLATE = """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>S1Vave V3.0 — Complete Owner's Manual &amp; Reference Guide</title>
<style>
  :root {
    --bg: #0b0e11;
    --bg-elev: #12171c;
    --bg-card: #151b21;
    --bg-hover: #1b232b;
    --border: #252f38;
    --text: #e6eef2;
    --text-dim: #95a7b1;
    --accent: #00e5a3;
    --accent-soft: rgba(0, 229, 163, 0.12);
    --orange: #ff7a00;
    --cyan: #20bcff;
    --gold: #ffc040;
    --sidebar-w: 292px;
    --radius: 12px;
    --font-sans: "Segoe UI", Inter, system-ui, -apple-system, Roboto, sans-serif;
    --font-mono: "Cascadia Code", "JetBrains Mono", Consolas, ui-monospace, monospace;
  }

  * { box-sizing: border-box; }
  html { scroll-behavior: smooth; }
  body {
    margin: 0;
    background: var(--bg);
    color: var(--text);
    font-family: var(--font-sans);
    font-size: 15px;
    line-height: 1.65;
    display: flex;
    min-height: 100vh;
  }

  /* Sidebar */
  .sidebar {
    position: fixed;
    top: 0; left: 0; bottom: 0;
    width: var(--sidebar-w);
    background: var(--bg-elev);
    border-right: 1px solid var(--border);
    display: flex;
    flex-direction: column;
    z-index: 40;
  }
  .sb-head {
    padding: 18px 18px 14px;
    border-bottom: 1px solid var(--border);
  }
  .brand-row {
    display: flex;
    align-items: center;
    gap: 10px;
    margin-bottom: 10px;
  }
  .brand-mark {
    font-weight: 900;
    font-size: 19px;
    letter-spacing: 0.08em;
    color: #fff;
  }
  .brand-mark span { color: var(--accent); }
  .v-badge {
    font-size: 10px;
    font-weight: 800;
    letter-spacing: 0.08em;
    color: #06130e;
    background: var(--accent);
    padding: 2px 7px;
    border-radius: 999px;
  }
  .sb-sub {
    font-size: 11.5px;
    color: var(--text-dim);
    margin: 0 0 12px;
  }
  .search-wrap {
    position: relative;
  }
  .search-input {
    width: 100%;
    padding: 8px 30px 8px 11px;
    border-radius: 8px;
    border: 1px solid var(--border);
    background: var(--bg);
    color: var(--text);
    font-size: 13px;
    outline: none;
    transition: border-color 0.15s;
  }
  .search-input:focus { border-color: var(--accent); }
  .search-clear {
    position: absolute;
    right: 6px; top: 50%;
    transform: translateY(-50%);
    background: transparent;
    border: 0;
    color: var(--text-dim);
    font-size: 15px;
    cursor: pointer;
    display: none;
  }
  .search-status {
    margin-top: 6px;
    font-size: 11px;
    color: var(--accent);
    min-height: 14px;
  }
  .toc {
    flex: 1;
    overflow-y: auto;
    padding: 12px 10px 24px;
  }
  .toc a {
    display: block;
    text-decoration: none;
    color: var(--text-dim);
    border-radius: 7px;
    transition: background 0.12s, color 0.12s;
    line-height: 1.35;
  }
  .toc-h2 {
    padding: 7px 10px;
    margin-top: 3px;
    font-size: 13px;
    font-weight: 600;
    color: var(--text);
  }
  .toc-h3 {
    padding: 4px 10px 4px 22px;
    font-size: 12px;
  }
  .toc a:hover { background: var(--bg-hover); color: #fff; }
  .toc a.active {
    background: var(--accent-soft);
    color: var(--accent);
  }
  .sb-foot {
    padding: 10px 16px;
    border-top: 1px solid var(--border);
    display: flex;
    gap: 8px;
  }
  .sb-btn {
    flex: 1;
    padding: 7px 10px;
    border-radius: 7px;
    border: 1px solid var(--border);
    background: var(--bg-card);
    color: var(--text);
    font-size: 11.5px;
    font-weight: 600;
    cursor: pointer;
    transition: border-color 0.15s, color 0.15s;
  }
  .sb-btn:hover { border-color: var(--accent); color: var(--accent); }

  /* Mobile toggle */
  .mobile-bar {
    display: none;
    position: fixed;
    top: 0; left: 0; right: 0;
    height: 52px;
    background: rgba(18, 23, 28, 0.96);
    backdrop-filter: blur(8px);
    border-bottom: 1px solid var(--border);
    align-items: center;
    justify-content: space-between;
    padding: 0 14px;
    z-index: 45;
  }
  .menu-btn {
    padding: 6px 11px;
    border-radius: 7px;
    border: 1px solid var(--border);
    background: var(--bg-card);
    color: var(--text);
    font-weight: 700;
    cursor: pointer;
  }

  /* Main content */
  .main {
    margin-left: var(--sidebar-w);
    flex: 1;
    padding: 36px 46px 90px;
    max-width: calc(var(--sidebar-w) + 1140px);
  }
  .doc-title {
    font-size: 34px;
    line-height: 1.18;
    font-weight: 900;
    letter-spacing: -0.02em;
    margin: 0 0 16px;
    background: linear-gradient(90deg, #ffffff 0%, #c8f7e8 55%, #00e5a3 100%);
    -webkit-background-clip: text;
    background-clip: text;
    color: transparent;
  }
  h2 {
    margin: 48px 0 16px;
    padding-bottom: 10px;
    font-size: 24px;
    font-weight: 800;
    color: #fff;
    border-bottom: 2px solid var(--border);
    scroll-margin-top: 24px;
  }
  h3 {
    margin: 30px 0 12px;
    font-size: 18px;
    font-weight: 700;
    color: var(--accent);
    scroll-margin-top: 24px;
  }
  h4 {
    margin: 22px 0 10px;
    font-size: 14.5px;
    font-weight: 700;
    text-transform: uppercase;
    letter-spacing: 0.06em;
    color: var(--orange);
    scroll-margin-top: 24px;
  }
  .anchor {
    opacity: 0;
    color: var(--text-dim);
    text-decoration: none;
    font-weight: 400;
    margin-left: 6px;
    font-size: 0.85em;
    transition: opacity 0.15s;
  }
  h2:hover .anchor, h3:hover .anchor, h4:hover .anchor { opacity: 0.8; }

  p { margin: 10px 0; color: #d5e0e6; }
  ul, ol { margin: 10px 0 16px; padding-left: 22px; color: #d5e0e6; }
  li { margin: 5px 0; }
  strong { color: #fff; font-weight: 700; }
  a { color: var(--cyan); text-decoration: none; }
  a:hover { text-decoration: underline; }
  hr {
    border: 0;
    border-top: 1px solid var(--border);
    margin: 34px 0;
  }

  code {
    font-family: var(--font-mono);
    font-size: 0.86em;
    background: #1c242c;
    color: #79f2cc;
    border: 1px solid #2b3743;
    padding: 1px 6px;
    border-radius: 5px;
    white-space: nowrap;
  }
  pre.code-block {
    background: #0d1115;
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 16px 18px;
    overflow-x: auto;
    margin: 14px 0 18px;
  }
  pre.code-block code {
    background: transparent;
    border: 0;
    padding: 0;
    color: #dce9ef;
    font-size: 13px;
    line-height: 1.55;
    white-space: pre;
  }

  .callout {
    margin: 16px 0 20px;
    padding: 14px 18px;
    background: var(--accent-soft);
    border-left: 4px solid var(--accent);
    border-radius: 0 var(--radius) var(--radius) 0;
    color: #e9f9f3;
  }
  .callout strong { color: #fff; }

  /* Figures & OLED snapshot cards */
  .hero-figure {
    margin: 20px 0 26px;
    padding: 16px;
    background: var(--bg-card);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    text-align: center;
  }
  .hero-figure img {
    max-width: 100%;
    height: auto;
    border-radius: 8px;
    cursor: zoom-in;
    display: inline-block;
  }
  .hero-figure figcaption {
    margin-top: 10px;
    font-size: 12.5px;
    color: var(--text-dim);
  }

  .oled-grid {
    display: grid;
    gap: 16px;
    margin: 18px 0 24px;
  }
  .oled-grid.cols-2 { grid-template-columns: repeat(2, minmax(0, 320px)); }
  .oled-grid.cols-3 { grid-template-columns: repeat(3, minmax(0, 1fr)); }
  .oled-card {
    margin: 0;
    background: var(--bg-card);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 12px;
    display: flex;
    flex-direction: column;
    align-items: center;
    transition: border-color 0.15s, transform 0.15s;
  }
  .oled-card:hover {
    border-color: var(--accent);
    transform: translateY(-2px);
  }
  .oled-bezel {
    width: 100%;
    background: #060809;
    border: 2px solid #2a333c;
    border-radius: 8px;
    padding: 6px;
    display: flex;
    justify-content: center;
  }
  .oled-shot {
    width: 100%;
    max-width: 300px;
    height: auto;
    image-rendering: pixelated;
    border-radius: 4px;
    cursor: zoom-in;
    display: block;
  }
  .oled-card figcaption {
    margin-top: 9px;
    font-size: 12px;
    font-weight: 700;
    color: #fff;
    text-align: center;
    letter-spacing: 0.03em;
  }
  .oled-card figcaption code {
    font-size: 11.5px;
    color: var(--accent);
    background: rgba(0, 229, 163, 0.1);
    border-color: rgba(0, 229, 163, 0.25);
  }

  /* Data tables */
  .table-wrap {
    margin: 14px 0 22px;
    border: 1px solid var(--border);
    border-radius: var(--radius);
    overflow-x: auto;
    background: var(--bg-card);
  }
  table.data-table {
    width: 100%;
    border-collapse: collapse;
    font-size: 13.5px;
  }
  table.data-table thead th {
    background: #1a222a;
    color: #fff;
    font-weight: 700;
    font-size: 12px;
    text-transform: uppercase;
    letter-spacing: 0.05em;
    padding: 10px 13px;
    border-bottom: 1px solid var(--border);
    white-space: nowrap;
  }
  table.data-table tbody td {
    padding: 9px 13px;
    border-bottom: 1px solid rgba(37, 47, 56, 0.65);
    vertical-align: top;
    color: #d3dfe5;
  }
  table.data-table tbody tr:last-child td { border-bottom: 0; }
  table.data-table tbody tr:nth-child(even) { background: rgba(255, 255, 255, 0.015); }
  table.data-table tbody tr:hover { background: var(--bg-hover); }

  /* Search highlight */
  tr.search-hidden { display: none; }
  mark.hl {
    background: rgba(255, 192, 64, 0.35);
    color: #fff;
    padding: 0 2px;
    border-radius: 3px;
  }

  /* Lightbox */
  .lightbox {
    position: fixed;
    inset: 0;
    background: rgba(5, 7, 9, 0.92);
    backdrop-filter: blur(6px);
    display: none;
    align-items: center;
    justify-content: center;
    flex-direction: column;
    padding: 24px;
    z-index: 100;
    cursor: zoom-out;
  }
  .lightbox.open { display: flex; }
  .lightbox img {
    max-width: 92vw;
    max-height: 82vh;
    border-radius: 10px;
    border: 2px solid var(--border);
    box-shadow: 0 20px 60px rgba(0, 0, 0, 0.75);
    background: #060809;
  }
  .lightbox img.pixelated { image-rendering: pixelated; }
  .lightbox-cap {
    margin-top: 14px;
    font-size: 13.5px;
    color: var(--text);
    text-align: center;
    max-width: 820px;
  }
  .lightbox-hint {
    margin-top: 4px;
    font-size: 11.5px;
    color: var(--text-dim);
  }

  /* Responsive */
  @media (max-width: 980px) {
    .mobile-bar { display: flex; }
    .sidebar {
      transform: translateX(-100%);
      transition: transform 0.2s ease;
    }
    .sidebar.open { transform: translateX(0); }
    .main {
      margin-left: 0;
      padding: 72px 18px 60px;
      width: 100%;
    }
    .oled-grid.cols-3 { grid-template-columns: repeat(2, minmax(0, 1fr)); }
    .oled-grid.cols-2 { grid-template-columns: repeat(2, minmax(0, 1fr)); }
  }
  @media (max-width: 580px) {
    .oled-grid.cols-3, .oled-grid.cols-2 { grid-template-columns: 1fr; }
    .doc-title { font-size: 26px; }
  }

  /* Print / Save as PDF */
  @media print {
    :root { --bg: #fff; --bg-elev: #fff; --bg-card: #f7f9fb; --text: #111; --text-dim: #555; --border: #cfd7de; }
    body { display: block; background: #fff; color: #111; font-size: 11pt; }
    .sidebar, .mobile-bar, .lightbox, .anchor { display: none !important; }
    .main { margin: 0; padding: 0; max-width: none; }
    .doc-title { background: none; color: #0b4f3a; -webkit-text-fill-color: #0b4f3a; }
    h2 { color: #0b4f3a; page-break-after: avoid; }
    h3 { color: #0f7657; page-break-after: avoid; }
    .oled-card, .hero-figure, .table-wrap, pre.code-block { break-inside: avoid; border-color: #cfd7de; }
    .oled-card figcaption, strong { color: #111; }
    p, li, table.data-table tbody td { color: #222; }
    code { background: #eef2f5; color: #0b5d44; border-color: #d0d8df; }
    .oled-bezel { background: #111; }
  }
</style>
</head>
<body>

<div class="mobile-bar">
  <span class="brand-mark">S1<span>VAVE</span> <span class="v-badge">V3.0</span></span>
  <button class="menu-btn" id="menuBtn" type="button">☰ Menu</button>
</div>

<aside class="sidebar" id="sidebar">
  <div class="sb-head">
    <div class="brand-row">
      <div class="brand-mark">S1<span>VAVE</span></div>
      <span class="v-badge">V3.0 MANUAL</span>
    </div>
    <p class="sb-sub">M-VAVE FM-1 · SMK-37 · VST3/AU · VIBE FM</p>
    <div class="search-wrap">
      <input type="search" id="searchInput" class="search-input" placeholder="Search params, CC, shortcuts…">
      <button type="button" id="searchClear" class="search-clear" title="Clear">×</button>
    </div>
    <div class="search-status" id="searchStatus"></div>
  </div>
  <nav class="toc" id="tocNav">
    __TOC__
  </nav>
  <div class="sb-foot">
    <button class="sb-btn" type="button" onclick="window.print()">Print / PDF</button>
    <button class="sb-btn" type="button" onclick="window.scrollTo({top:0,behavior:'smooth'})">Top ↑</button>
  </div>
</aside>

<main class="main" id="content">
  __BODY__
</main>

<div class="lightbox" id="lightbox" role="dialog" aria-modal="true">
  <img id="lbImg" src="" alt="">
  <div class="lightbox-cap" id="lbCap"></div>
  <div class="lightbox-hint">Click anywhere or press Esc to close</div>
</div>

<script>
(() => {
  const sidebar = document.getElementById('sidebar');
  const menuBtn = document.getElementById('menuBtn');
  if (menuBtn) {
    menuBtn.addEventListener('click', () => sidebar.classList.toggle('open'));
  }

  // Lightbox zoom for all screenshots & diagrams
  const lb = document.getElementById('lightbox');
  const lbImg = document.getElementById('lbImg');
  const lbCap = document.getElementById('lbCap');
  document.querySelectorAll('img[data-zoom="1"]').forEach(img => {
    img.addEventListener('click', () => {
      lbImg.src = img.src;
      lbImg.alt = img.alt;
      lbImg.classList.toggle('pixelated', img.classList.contains('oled-shot'));
      const fig = img.closest('figure');
      const fc = fig ? fig.querySelector('figcaption') : null;
      lbCap.textContent = fc ? fc.textContent : img.alt;
      lb.classList.add('open');
    });
  });
  lb.addEventListener('click', () => lb.classList.remove('open'));
  document.addEventListener('keydown', e => {
    if (e.key === 'Escape') lb.classList.remove('open');
  });

  // Scroll-spy for sidebar TOC
  const tocLinks = Array.from(document.querySelectorAll('#tocNav a'));
  const headings = tocLinks
    .map(a => document.getElementById(a.getAttribute('href').slice(1)))
    .filter(Boolean);
  tocLinks.forEach(a => a.addEventListener('click', () => sidebar.classList.remove('open')));
  const obs = new IntersectionObserver(entries => {
    const vis = entries.filter(e => e.isIntersecting).sort((a, b) => a.boundingClientRect.top - b.boundingClientRect.top);
    if (!vis.length) return;
    const id = vis[0].target.id;
    tocLinks.forEach(a => a.classList.toggle('active', a.getAttribute('href') === '#' + id));
  }, { rootMargin: '-10% 0px -75% 0px', threshold: 0 });
  headings.forEach(h => obs.observe(h));

  // Instant search across table rows & TOC entries
  const searchInput = document.getElementById('searchInput');
  const searchClear = document.getElementById('searchClear');
  const searchStatus = document.getElementById('searchStatus');
  const tableRows = Array.from(document.querySelectorAll('table.data-table tbody tr'));

  function applySearch() {
    const q = searchInput.value.trim().toLowerCase();
    searchClear.style.display = q ? 'block' : 'none';
    if (!q) {
      tableRows.forEach(r => r.classList.remove('search-hidden'));
      tocLinks.forEach(a => a.style.display = '');
      searchStatus.textContent = '';
      return;
    }
    let rowHits = 0;
    tableRows.forEach(r => {
      const match = r.textContent.toLowerCase().includes(q);
      r.classList.toggle('search-hidden', !match);
      if (match) rowHits++;
    });
    let tocHits = 0;
    tocLinks.forEach(a => {
      const match = a.textContent.toLowerCase().includes(q);
      a.style.display = match ? '' : 'none';
      if (match) tocHits++;
    });
    searchStatus.textContent = `${rowHits} table row${rowHits === 1 ? '' : 's'} · ${tocHits} section${tocHits === 1 ? '' : 's'}`;
  }
  searchInput.addEventListener('input', applySearch);
  searchClear.addEventListener('click', () => {
    searchInput.value = '';
    applySearch();
    searchInput.focus();
  });
})();
</script>
</body>
</html>
"""


def main() -> None:
    md_text = SRC_MD.read_text(encoding="utf-8")
    body_html, toc = convert_markdown(md_text)
    toc_html = build_toc_html(toc)
    doc = TEMPLATE.replace("__TOC__", toc_html).replace("__BODY__", body_html)
    OUT_HTML.write_text(doc, encoding="utf-8")
    print(f"Generated {OUT_HTML} ({len(doc):,} bytes, {len(toc)} TOC entries)")


if __name__ == "__main__":
    main()
