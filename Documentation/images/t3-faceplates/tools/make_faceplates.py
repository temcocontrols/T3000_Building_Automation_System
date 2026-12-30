#!/usr/bin/env python3
"""Generate one T3 controller faceplate drawing (SVG) per T3 model.

Technique follows Chen Bin's Home faceplate (T3000Webview, DeviceFaceplate.tsx):
one generic plate, drawn from the model's channel counts, so every model gets the
same anatomy and only the row counts / plate height change.

  * design canvas 1040 px wide, height follows the row counts
  * input rows   : terminal (2 screws) - status dot - label strip - value box
  * output rows  : label strip - value box - status dot - rocker - HOA - terminal
  * port block   : ETH / COM1 / COM2 / RS232 with TX/RX lamps
  * bottom block : WIFI OPTION panel, POWER / HEARTBEAT / FUSE lamps, footer

Model counts are read from the T3000Webview model table (deviceModel.ts,
MINI_TYPE_MODELS) so the drawings cannot drift from the app.
"""
import json
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent
SVG_DIR = ROOT / "svg"
MODEL_TABLE = HERE / "deviceModel.ts"

W = 1040
ROW_H = 32
ROW_GAP = 12
LIST_TOP = 190
IN_SLOT = 32 * ROW_H + 31 * ROW_GAP
OUT_SLOT = 24 * ROW_H + 23 * ROW_GAP
PORTS_GAP = 28
PORTS_H = 318
IN_X, IN_W = 100, 414
OUT_X, OUT_W = 518, 422

INK = "#0f1113"
BODY = "#15181b"
BODY_EDGE = "#0d0e0f"
PANEL = "#1d2124"
PANEL_EDGE = "#0d0e0f"
STRIP = "#23282c"
STRIP_EDGE = "#3b4146"
TEXT = "#e8eaec"
TEXT_DIM = "#8c9298"
LAMP_OFF = "#3f464c"
GREEN = "#38b36a"
AMBER = "#e0a33a"
RED = "#d0544a"
BLUE = "#4a90d0"
SCREW_HI = "#a8aeb4"
SCREW_MID = "#6a7076"
SCREW_LO = "#33373b"

# Extra models the model table labels by family only.
OVERRIDES = {
    4: "T3-TB-EX",
    7: "T3-TB-EX",
}

# mini_type values that are routers / BMS: no channels on the drawing.
NO_CHANNEL_NOTE = {
    "T3-BMS": "BMS / virtual points - no local channels",
    "T3-Nano": "BACnet router - no local channels",
}


def parse_models(path: pathlib.Path):
    text = path.read_text(encoding="utf-8")
    m = re.search(r"const MINI_TYPE_MODELS[^{]*\{(.*?)\n\};", text, re.S)
    if not m:
        sys.exit("model table not found in " + str(path))
    rows = re.findall(
        r"(\d+):\s*\{\s*label:\s*'([^']+)',\s*inCount:\s*(\d+),\s*doCount:\s*(\d+),\s*aoCount:\s*(\d+)",
        m.group(1),
    )
    if not rows:
        sys.exit("no rows parsed from the model table")
    out = []
    for mini, label, i, d, a in rows:
        mini = int(mini)
        name = OVERRIDES.get(mini, label)
        out.append({"mini": mini, "label": label, "name": name,
                    "in": int(i), "do": int(d), "ao": int(a)})
    return out


def dedupe(models):
    """One drawing per (name, counts) - several mini_type ids share a plate."""
    seen, out = {}, []
    for m in models:
        key = (m["name"], m["in"], m["do"], m["ao"])
        if key in seen:
            seen[key]["minis"].append(m["mini"])
            continue
        m["minis"] = [m["mini"]]
        seen[key] = m
        out.append(m)
    return out


def gaps(n, slot):
    """Row gap: the default, tightened when a model has more rows than the slot."""
    if n <= 0:
        return ROW_GAP
    if n * ROW_H + (n - 1) * ROW_GAP <= slot:
        return ROW_GAP
    return max(0, (slot - n * ROW_H) // max(1, n - 1))


def esc(s):
    return (s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;"))


def screw(cx, cy, r=6.5):
    return (
        f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="url(#screw)" stroke="#15171a" stroke-width="1"/>'
        f'<circle cx="{cx}" cy="{cy}" r="{r * 0.42:.1f}" fill="#202427" opacity="0.55"/>'
    )


def terminal(x, y, w, screws=2):
    out = [f'<rect x="{x}" y="{y}" width="{w}" height="30" rx="6" fill="url(#term)" '
           f'stroke="#0d0e0f" stroke-width="1"/>']
    step = w / (screws + 1)
    for i in range(screws):
        out.append(screw(x + step * (i + 1), y + 15))
    return "".join(out)


def lamp(cx, cy, color, r=7, on=True):
    fill = color if on else LAMP_OFF
    glow = (f'<circle cx="{cx}" cy="{cy}" r="{r + 4}" fill="{color}" opacity="0.18"/>'
            if on else "")
    return glow + (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="{fill}" stroke="#0b0d0f" '
                   f'stroke-width="1"/>')


def strip(x, y, w, h, text, size=13, weight="600", fill=TEXT):
    return (
        f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="3" fill="{STRIP}" '
        f'stroke="{STRIP_EDGE}" stroke-width="1"/>'
        f'<text x="{x + 8}" y="{y + h / 2 + size * 0.36:.1f}" font-size="{size}" '
        f'font-weight="{weight}" fill="{fill}">{esc(text)}</text>'
    )


def value_box(x, y, w, h, text="---"):
    return (
        f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="3" fill="#0c0e10" '
        f'stroke="#33383d" stroke-width="1"/>'
        f'<text x="{x + w - 8}" y="{y + h / 2 + 4.5:.1f}" font-size="13" '
        f'text-anchor="end" fill="#c9ced3">{esc(text)}</text>'
    )


def rocker(x, y, on=False):
    knob_x = x + 22 if on else x + 4
    return (
        f'<rect x="{x}" y="{y}" width="40" height="26" rx="13" fill="#0e1012" '
        f'stroke="#5a6066" stroke-width="1.4"/>'
        f'<rect x="{knob_x}" y="{y + 3}" width="14" height="20" rx="7" fill="#b9bfc4" '
        f'stroke="#7d848a" stroke-width="0.8"/>'
    )


def hoa(x, y, pos="AUTO"):
    cells = ["H", "A", "O"]
    out = [f'<rect x="{x}" y="{y}" width="54" height="26" rx="4" fill="#111417" '
           f'stroke="#4a5056" stroke-width="1"/>']
    for i, c in enumerate(cells):
        active = (c == "A" and pos == "AUTO") or (c == "H" and pos == "HAND") or (c == "O" and pos == "OFF")
        col = GREEN if active else "#3a4045"
        out.append(f'<circle cx="{x + 9 + i * 18}" cy="{y + 13}" r="6.5" fill="{col}" '
                   f'stroke="#0b0d0f" stroke-width="1"/>'
                   f'<text x="{x + 9 + i * 18}" y="{y + 16.5}" font-size="6.5" '
                   f'text-anchor="middle" fill="{"#08110c" if active else "#8c9298"}">{c}</text>')
    return "".join(out)


def input_rows(n, gap):
    out = []
    for i in range(n):
        y = LIST_TOP + i * (ROW_H + gap)
        label = f"UI{i + 1}"
        out.append(f'<rect x="{IN_X}" y="{y}" width="{IN_W}" height="{ROW_H}" rx="5" fill="#191d20"/>')
        out.append(terminal(IN_X + 4, y + 1, 100, 2))
        out.append(lamp(IN_X + 4 + 100 + 12 + 7, y + ROW_H / 2, GREEN, 7, i % 3 != 2))
        out.append(strip(IN_X + 4 + 100 + 12 + 14 + 12, y + 3, 96, ROW_H - 6, label, 12.5))
        out.append(value_box(IN_X + 4 + 100 + 12 + 14 + 12 + 96 + 12, y + 3, 96, ROW_H - 6))
    return "".join(out)


def output_rows(do_n, ao_n, gap):
    out = []
    rows = []
    for i in range(do_n):
        rows.append((f"DO{i + 1}", True))
    for i in range(ao_n):
        rows.append((f"AO{i + 1}", False))
    for i, (label, is_digital) in enumerate(rows):
        y = LIST_TOP + i * (ROW_H + gap)
        out.append(f'<rect x="{OUT_X}" y="{y}" width="{OUT_W}" height="{ROW_H}" rx="5" fill="#191d20"/>')
        x = OUT_X + 5
        out.append(strip(x, y + 3, 86, ROW_H - 6, label, 12.5))
        out.append(value_box(x + 86 + 8, y + 3, 74, ROW_H - 6))
        out.append(lamp(x + 86 + 8 + 74 + 12 + 7, y + ROW_H / 2, AMBER, 7, i % 2 == 0))
        if is_digital:
            out.append(rocker(x + 86 + 8 + 74 + 30, y + 3, on=(i % 2 == 0)))
        else:
            out.append(f'<rect x="{x + 86 + 8 + 74 + 30}" y="{y + 3}" width="40" height="26" rx="13" '
                       f'fill="#14171a" stroke="#3f464c" stroke-width="1.2"/>')
        out.append(hoa(x + 86 + 8 + 74 + 30 + 44, y + 3, "AUTO"))
        out.append(terminal(x + 86 + 8 + 74 + 30 + 44 + 58, y + 1, 100, 1))
    return "".join(out), len(rows)


def ports_block(x, y, w):
    ports = [("ETH", "10/100  ETHERNET", BLUE),
             ("COM1", "RS485  MODBUS", GREEN),
             ("COM2", "RS485  BACnet MSTP", GREEN),
             ("RS232", "SERVICE PORT", AMBER)]
    out = [f'<rect x="{x}" y="{y}" width="{w}" height="{PORTS_H}" rx="10" fill="#1a1d20" '
           f'stroke="{PANEL_EDGE}" stroke-width="2"/>']
    pitch = 65
    for i, (name, sub, col) in enumerate(ports):
        py = y + 14 + i * pitch
        out.append(f'<text x="{x + 20}" y="{py + 18}" font-size="20" font-weight="700" '
                   f'fill="{TEXT}">{name}</text>')
        out.append(f'<text x="{x + 20}" y="{py + 38}" font-size="11" fill="{TEXT_DIM}">{sub}</text>')
        # port icon
        out.append(f'<rect x="{x + 186}" y="{py + 2}" width="52" height="46" rx="6" fill="url(#term)" '
                   f'stroke="#454b50" stroke-width="1"/>')
        out.append(screw(x + 212, py + 16, 6) + screw(x + 212, py + 34, 6))
        # TX / RX lamps
        out.append(f'<text x="{x + 268}" y="{py + 20}" font-size="10" fill="{TEXT_DIM}">TX</text>')
        out.append(lamp(x + 292, py + 16, col, 6, True))
        out.append(f'<text x="{x + 268}" y="{py + 40}" font-size="10" fill="{TEXT_DIM}">RX</text>')
        out.append(lamp(x + 292, py + 36, col, 6, i != 3))
    return "".join(out)


def bottom_block(x, y, w, model, chan_total):
    out = []
    # WIFI OPTION panel
    out.append(f'<rect x="{IN_X}" y="{y}" width="{IN_W}" height="132" rx="10" fill="{PANEL}" '
               f'stroke="{PANEL_EDGE}" stroke-width="2"/>')
    out.append(f'<text x="{IN_X + 18}" y="{y + 30}" font-size="16" font-weight="700" '
               f'fill="{TEXT}">WIFI OPTION</text>')
    out.append(f'<rect x="{IN_X + 18}" y="{y + 42}" width="112" height="58" rx="6" fill="#252a2e" '
               f'stroke="#454b50" stroke-width="1"/>')
    out.append(f'<text x="{IN_X + 74}" y="{y + 76}" font-size="11" text-anchor="middle" '
               f'fill="{TEXT_DIM}">MODULE</text>')
    out.append(f'<text x="{IN_X + 146}" y="{y + 60}" font-size="12" fill="{TEXT_DIM}">'
               f'Optional - fitted at order</text>')
    out.append(lamp(IN_X + 150, y + 82, GREEN, 6, True))
    out.append(f'<text x="{IN_X + 164}" y="{y + 86}" font-size="11" fill="{TEXT_DIM}">LINK</text>')
    out.append(lamp(IN_X + 150, y + 106, AMBER, 6, True))
    out.append(f'<text x="{IN_X + 164}" y="{y + 110}" font-size="11" fill="{TEXT_DIM}">ACT</text>')

    # status LEDs
    lx = OUT_X
    out.append(f'<rect x="{lx}" y="{y}" width="{OUT_W}" height="132" rx="10" fill="{PANEL}" '
               f'stroke="{PANEL_EDGE}" stroke-width="2"/>')
    leds = [("POWER", GREEN, True), ("HEARTBEAT", GREEN, True), ("FUSE", RED, False)]
    for i, (name, col, on) in enumerate(leds):
        cx = lx + 52 + i * 130
        out.append(lamp(cx, y + 48, col, 10, on))
        out.append(f'<text x="{cx}" y="{y + 84}" font-size="11.5" text-anchor="middle" '
                   f'fill="{TEXT_DIM}">{name}</text>')
    out.append(f'<text x="{lx + 18}" y="{y + 112}" font-size="10.5" fill="#6f757b">'
               f'STATUS  /  DIAGNOSTIC</text>')

    # footer
    fy = y + 132 + 26
    out.append(f'<rect x="{IN_X}" y="{fy}" width="{W - 2 * IN_X}" height="96" rx="10" fill="#111417" '
               f'stroke="{PANEL_EDGE}" stroke-width="2"/>')
    out.append(f'<text x="{IN_X + 24}" y="{fy + 44}" font-size="30" font-weight="700" '
               f'letter-spacing="2" fill="{TEXT}">T3000</text>')
    out.append(f'<text x="{IN_X + 24}" y="{fy + 68}" font-size="12" letter-spacing="3.4" '
               f'fill="{TEXT_DIM}">CONTROLLER</text>')
    out.append(f'<text x="{W - IN_X - 24}" y="{fy + 38}" font-size="16" text-anchor="end" '
               f'fill="{TEXT}">MODEL  {esc(model["name"])}</text>')
    out.append(f'<text x="{W - IN_X - 24}" y="{fy + 62}" font-size="11.5" text-anchor="end" '
               f'fill="{TEXT_DIM}">{model["in"]} UI  /  {model["do"]} DO  /  {model["ao"]} AO  '
               f'-  {chan_total} CH</text>')
    out.append(f'<text x="{W - IN_X - 24}" y="{fy + 84}" font-size="11" text-anchor="end" '
               f'fill="#6f757b">BACnet / Modbus</text>')
    return "".join(out), fy + 96


def build_svg(model):
    in_n, do_n, ao_n = model["in"], model["do"], model["ao"]
    out_n = do_n + ao_n
    chan_total = in_n + out_n
    in_gap = gaps(in_n, IN_SLOT)
    out_gap = gaps(out_n, OUT_SLOT)

    in_h = in_n * ROW_H + max(0, in_n - 1) * in_gap
    out_h = out_n * ROW_H + max(0, out_n - 1) * out_gap
    ports_top = LIST_TOP + out_h + PORTS_GAP
    content_bottom = max(LIST_TOP + in_h, ports_top + PORTS_H)
    bottom_y = content_bottom + 34
    H = bottom_y + 132 + 26 + 96 + 40

    body = []
    body.append(f'<rect x="0" y="0" width="{W}" height="{H}" fill="{BODY}"/>')
    body.append(f'<rect x="10" y="10" width="{W - 20}" height="{H - 20}" rx="16" fill="#121518" '
                f'stroke="{BODY_EDGE}" stroke-width="3"/>')

    # header
    body.append(f'<text x="{IN_X}" y="74" font-size="40" font-weight="700" letter-spacing="4" '
                f'fill="{TEXT}">T3000</text>')
    body.append(f'<text x="{IN_X}" y="100" font-size="13" letter-spacing="4.4" '
                f'fill="{TEXT_DIM}">CONTROLLER  -  T3 SERIES FACEPLATE</text>')
    body.append(f'<text x="{W - IN_X}" y="74" font-size="22" text-anchor="end" '
                f'fill="{TEXT}">MODEL  {esc(model["name"])}</text>')
    body.append(f'<text x="{W - IN_X}" y="100" font-size="12" text-anchor="end" '
                f'fill="{TEXT_DIM}">{chan_total} channels  -  mini_type '
                f'{",".join(str(m) for m in model["minis"])}</text>')

    # column badges
    body.append(f'<rect x="200" y="130" width="214" height="34" rx="6" fill="#20262b" '
                f'stroke="#3b4146" stroke-width="1"/>')
    body.append(f'<text x="307" y="153" font-size="13.5" text-anchor="middle" font-weight="700" '
                f'fill="{TEXT}">{in_n} INPUTS</text>')
    body.append(f'<rect x="518" y="130" width="200" height="34" rx="6" fill="#20262b" '
                f'stroke="#3b4146" stroke-width="1"/>')
    body.append(f'<text x="618" y="153" font-size="13.5" text-anchor="middle" font-weight="700" '
                f'fill="{TEXT}">{do_n} DO  /  {ao_n} AO</text>')

    if chan_total == 0:
        note = NO_CHANNEL_NOTE.get(model["name"], "no local channels")
        body.append(f'<rect x="{IN_X}" y="{LIST_TOP}" width="{W - 2 * IN_X}" height="220" rx="10" '
                    f'fill="#1d2124" stroke="#3b4146" stroke-width="1.5"/>')
        body.append(f'<text x="{W / 2}" y="{LIST_TOP + 96}" font-size="20" text-anchor="middle" '
                    f'fill="{TEXT}">{esc(note)}</text>')
        body.append(f'<text x="{W / 2}" y="{LIST_TOP + 128}" font-size="12.5" text-anchor="middle" '
                    f'fill="{TEXT_DIM}">Plate kept for the family layout - no channel rows drawn</text>')
    else:
        if in_n:
            body.append(input_rows(in_n, in_gap))
        if out_n:
            body.append(output_rows(do_n, ao_n, out_gap)[0])
            body.append(ports_block(OUT_X, ports_top, OUT_W))

    bblock, bottom_end = bottom_block(IN_X, bottom_y, W - 2 * IN_X, model, chan_total)
    body.append(bblock)

    defs = f'''<defs>
<linearGradient id="term" x1="0" y1="0" x2="0" y2="1">
  <stop offset="0" stop-color="#3d4246"/><stop offset="1" stop-color="#26292c"/>
</linearGradient>
<radialGradient id="screw" cx="0.38" cy="0.32" r="0.75">
  <stop offset="0" stop-color="{SCREW_HI}"/><stop offset="0.5" stop-color="{SCREW_MID}"/>
  <stop offset="1" stop-color="{SCREW_LO}"/>
</radialGradient>
</defs>'''
    title = f'{model["name"]} T3 faceplate - {chan_total} channels'
    return (
        f'<?xml version="1.0" encoding="UTF-8"?>\n'
        f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" '
        f'width="{W}" height="{H}" viewBox="0 0 {W} {H}" role="img" aria-label="{esc(title)}">\n'
        f'<title>{esc(title)}</title>\n{defs}\n' + "\n".join(body) + "\n</svg>\n"
    )


def main():
    if not MODEL_TABLE.exists():
        sys.exit("missing model table: " + str(MODEL_TABLE))
    models = dedupe(parse_models(MODEL_TABLE))
    models.sort(key=lambda m: (m["in"] + m["do"] + m["ao"], m["name"]), reverse=True)
    SVG_DIR.mkdir(parents=True, exist_ok=True)
    index = []
    for m in models:
        slug = re.sub(r"[^A-Za-z0-9]+", "-", m["name"]).strip("-")
        path = SVG_DIR / f"{slug.lower()}.svg"
        path.write_text(build_svg(m), encoding="utf-8")
        index.append({
            "model": m["name"], "file": f"svg/{path.name}",
            "in": m["in"], "do": m["do"], "ao": m["ao"],
            "channels": m["in"] + m["do"] + m["ao"],
            "minis": m["minis"],
        })
        print("wrote", path.name, m["in"], m["do"], m["ao"])
    (ROOT / "index.json").write_text(json.dumps(index, indent=2), encoding="utf-8")
    print("models:", len(index))


if __name__ == "__main__":
    main()
