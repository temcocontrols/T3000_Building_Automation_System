# 01 — Requirements

Source: issue [#508](https://github.com/temcocontrols/T3000_Building_Automation_System/issues/508)
"Home: draw the T3 controller faceplate, every channel labelled" (MauriceDuteau, 2026-11-22),
plus the discussion notes appended to the issue.

## 1. Issue text (summary)

Home (and the device view) should show the controller that is on the wall, with every channel
on the drawing carrying its **label, terminal and lamp**:

| Block | Content |
|---|---|
| Left | **UI1 – UI32** — terminal block + status lamp each, numbered as the hardware |
| Right | **DO1 – DO12** — H-O-A rocker + lamp each; **AO1 – AO12** below with the 0-10 V marking |
| Middle | two write-on tag columns, the LCD and keypad |
| Ports | **ETH1, COM1 (RS485 main), COM2 (RS485 sub), COM3 (RS232), USB** — each with TX/RX lamps |
| Status | **PWR, RUN, ERR** |
| Style | house blue `#336699` |

Channel count = T3-BB sheet: **56 channels — 32 UI, 12 AO, 12 relay**.

### What is still needed in code

1. Render the faceplate for the device being viewed, and fall back to a generic faceplate
   for a product with no art.
2. Bind each lamp and rocker to its point, so a change made from another client shows here
   on the next poll. Colour and blink follow the hardware, not the theme.
3. Rocker click writes the same output point the Outputs view writes, with a visible
   read-only state when the point is not writable or the panel is locked.
4. Tag columns show the user's own channel labels, the ones already in the device list,
   instead of sitting blank.

### Acceptance

- Someone who knows the hardware can read "DO3 is on, COM1 is receiving" straight off Home
  without opening Outputs or Variables.
- Every channel on the picture is labelled and lines up with its terminal; no channel of
  the 56 is missing or unlabelled.
- Clicking a rocker writes the output point and is audited the same way as an Outputs edit.
- A change from another client, or from the keypad, is reflected here within the normal
  poll interval.

## 2. Added discussion (quotes → consequences)

| Quote | Meaning |
|---|---|
| "I used AI to generate this image from the website photos … Ideally once we get a workflow going I will send a PR request about new features." | Art will improve; keep art replaceable |
| "Rather than T3000, we can put what actually shows in the label, it may be something like T3-BB" | Title on the drawing = the unit's own label, not "T3000" (D11) |
| "checek the website" | Verify terminal layout against the product page |
| "try to show real positions of the switches, real state of the leds and so on" | Geometry follows the device; lamp state is the real device state |
| "Lets make the home page more informative, add a virtual device there and show the user the state of the device." | Home gets the faceplate ("virtual device") showing live state |
| "The item about SQLite, that for trend logs, put it in the trend log dialog" | SQLite / DB storage items move into the Trend Log dialog |
| "This is for all devices, real and virtual. It will give the user at a glance overview of what is going on with his device" | Works for every device in the list (real and virtual), not only T3-BB |

## 3. Artwork

| Asset | What it is |
|---|---|
| `Documentation/T3BB-panel-artwork.md` + `Documentation/images/t3bb-panel-artwork/` | Maurice's artwork package (`feature/t3bb-panel-artwork`): source screenshot 257×500, posterized `T3BB-flat-reference.png`, `T3BB-high-fidelity.svg` = **SVG wrapper around the embedded raster PNG** (not vector), proof crops, `trace_t3bb.py`, `capture_t3bb_shots.py` |
| `T3-BB-faceplate-Rev1.svg` (in T3Copilot requirement folder) | 1040×1900 true vector faceplate (UI1–32, DO1–12, AO1–12, TAG columns, LCD/keypad, ports, footer) — the layout reference used for the native drawing |

**Open (D18):** which artwork is canonical. The branch screenshot shows a software panel with
numeric values; the Rev1 vector matches the physical terminal faceplate from issue #508.
The implementation draws the faceplate natively (DOM/CSS, `03-ui-design.md`), so the
artwork is only a layout/colour reference.

## 4. Scope of this feature

- **Home** — Virtual Device hero (faceplate + device state), device selector; no DB stats.
- **Trend Dashboard** (new sub-home) — mode (standalone / shared DB), trend & storage overview,
  Trend Logs 24h, Local / Sync Database Health, Monitoring, Network Topology (server/client).
- **Trend Log dialog** — database storage info (backend, DB size, records today, DB folder)
  and sync status.
- **Faceplate data binding** — model detection (`mini_type`), channel map, point values,
  lamp/rocker/tag-column binding (design in `04-binding-design.md`; not coded yet).
