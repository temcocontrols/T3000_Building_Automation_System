# 03 — UI Design (Home)

## 1. Page & route map

| Route | Page | Purpose |
|---|---|---|
| `/t3000/dashboard` (also `/t3000`) | `DashboardPage` | Home = Virtual Device (faceplate + device state) |

Global Refresh Data (`usePageRefresh` + `Header.tsx` `REFRESHABLE_PATHS`) includes
`/t3000/dashboard`. The page header is hidden on Home.

## 2. Home (`/t3000/dashboard`)

```
┌──────────────────────────────────────────────────────────────────────────────┐
│ ⚠ Attention chip (only if needed: restart pending / shared DB disconnected / │
│   writes blocked / sampling paused)                                           │
├───────────────────────────────┬──────────────────────────────────────────────┤
│  faceplate panel (resizable)  │  T3-BB-144  [T3-BB]  ⇄  ⟳                    │
│  ┌─────────────────────────┐  │  SN 240488 · Panel 13 · BACnet · 192.168.0.144│
│  │   faceplate drawing     │  │  ┌ Device state ─────────────────────────┐  │
│  │   (rows = model counts) │  │  │ Alarms · Outputs ON · Inputs · Channels│  │
│  └─────────────────────────┘  │  └───────────────────────────────────────┘  │
│                               │  ┌ Binding ─ Type/Model/Map/Points/Why/Read┐  │
│                               │  └───────────────────────────────────────┘  │
│                               │  ┌ Channel info (after clicking a channel)┐ │
│                               │  └───────────────────────────────────────┘  │
└───────────────────────────────┴──────────────────────────────────────────────┘
```

- Device on the faceplate = `selectedDevice` → first online → first device in the tree.
- The left device tree is the device list; Home has no separate list.
- The faceplate panel width is draggable (splitter) and stored in `localStorage`
  (`t3.faceplate.panelWidth`).
- Device state card: **Alarms** (system-wide active count, `· all panels`, plus
  `N alarm lamps (this device)`), **Outputs ON** (DO list), **Inputs** (lit lamps,
  digital / analog), **Channels** (`32 UI · 12 DO · 12 AO` + model).
- Binding card: Type / Model / Map / Points / Why / Read, each with a hover detail
  (`04-binding-design.md §11`).
- Clicking a channel row or its TAG cell opens the Channel info card below the Binding
  card and highlights the channel.

### 2.1 Faceplate drawing (`DeviceFaceplate.tsx` + `.module.css`)

Native DOM/CSS; no SVG file is loaded.

| Block | Content |
|---|---|
| Canvas | width 1040, height = design height of the model (`§2.2`); scaled by `height / designHeight`, top 40 px trimmed |
| Chassis | 4 mounting ears + screws, body (908 × 1808 r44), bevel (872 × 1772 r34), panel (824 × 1716 r20) |
| Headers | blue `#336699` badges `INPUTS 1-<inCount>`, `OUTPUTS DO / AO` (top 112) |
| UI rows | one row per input: lamp dot (`data-lamp`), screw terminal, label `UI1..UIn`; row `data-channel` |
| TAG columns | left strip = UI rows (one cell per input row); right strip = DO rows then AO rows (one cell per output row); header `TAG`; cell height = row pitch (`data-tag-row`) |
| DO rows | label, two-position rocker (`data-rocker`: knob left grey = OFF, right green = ON), terminal, lamp |
| AO rows | label, `0-10V` note, terminal, lamp |
| LCD + keypad | green screen (`<model> / PANEL <n> UNIT <n> / RUN <n> CH / <ip>`), ◀ ▶ ✓ keys (drawing only) |
| Ports block | ETH1 (10/100), COM1 (RS485 MAIN), COM2 (RS485 SUB), COM3 (RS232), USB (OPTION) — TX/RX lamps |
| Footer | brand = unit label, `CONTROLLER`, `MODEL: <model>`, channel line, PWR/RUN/ERR LEDs |

DOM hooks: `data-channel`, `data-lamp`, `data-rocker`, `data-tag-row`,
`data-selected`, `data-faceplate-notice`. Offline: `.canvasOffline` (opacity 0.55,
grayscale 0.4).

### 2.2 Geometry

All dimensions are design pixels on the 1040-wide canvas.

```
ROW_HEIGHT = 30
uiGap      = inCount  > 32 ? max(0, floor(1312 / inCount)  - 30) : 11
outGap     = outCount > 24 ? max(0, floor(1100 / outCount) - 30) : 11
rows(list) = n * 30 + (n - 1) * gap
listTop    = 193
shift      = max(0, 1494 - (listTop + max(uiRows, outRows)))     // 1494 = T3-BB: 193 + 32*30 + 31*11
designHeight = 1900 - shift
aspect       = designHeight / 1040
```

The bottom block (LCD bezel 1530, ports 1396, `BACNET / MODBUS` 1754, brand 1536, sub
1602, model line 1664, channel line 1694, status row 1745) and the chassis heights
(body 1808, bevel 1772, panel 1716) are drawn with `calc(base - var(--fp-shift, 0px))`, and
the lower mounting ears move with the same shift. The host sizes the plate with
`faceplateAspectFor(model)` (inner width × aspect).

Examples: T3-BB (32 UI / 12 DO / 12 AO) → shift 0, height 1900; TSTAT11 (10 UI / 5 DO /
2 AO) → shift 902, height 998.

### 2.3 Notice bars

Shown in place of the drawing when there is nothing to draw (`data-faceplate-notice`).

| Condition | Bar | Content |
|---|---|---|
| `model.isFallback` (type unresolved) | error bar (red tint, `ErrorCircleRegular`), `data-faceplate-notice="unresolved"` | title `Device type not loaded`; text `The device type could not be resolved. Press Refresh to read the device again.`; reason line (red mono): `settings read failed: <error>` / `mini_type X (<name>) is not in the PRODUCT_* table` / `device settings not read`; tooltip = full resolution detail |
| model resolved, 0 channels | info bar (blue tint, `InfoRegular`), `data-faceplate-notice="no-channels"` | title `<model> has no input or output channels`; text `This device type has no I/O channels on the firmware device sheet, so there is nothing to draw.`; right-side meta `<model> · mini_type n · class n · 0 UI / 0 DO / 0 AO` |

`role="status"` is set on the bar; the bar closes as soon as the model resolves.
