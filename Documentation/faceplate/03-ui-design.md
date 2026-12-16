# 03 — UI Design (Home)

## 1. Page & route map

| Route | Page | Purpose |
|---|---|---|
| `/t3000/dashboard` (also `/t3000`) | `DashboardPage` | Home = **Virtual Device** (faceplate + device state) |

Global Refresh Data (`usePageRefresh` + `Header.tsx` `REFRESHABLE_PATHS`) includes
`/t3000/dashboard`. PageHeader is hidden on Home.

## 2. Home (`/t3000/dashboard`)

```
┌──────────────────────────────────────────────────────────────────────────────┐
│ ⚠ Attention chip (only if needed: restart pending / shared DB disconnected / │
│   writes blocked / sampling paused)                                           │
├───────────────────────────────┬──────────────────────────────────────────────┤
│  faceplate panel (resizable)  │  T3-BB-144  [T3-BB]  ⇄  ⟳                    │
│  ┌─────────────────────────┐  │  SN 240488 · Panel 1 · BACnet · 192.168.0.140│
│  │   virtual device        │  │  ┌ Device state ─────────────────────────┐  │
│  │   (T3-BB drawing)       │  │  │ Alarms · Outputs ON · Inputs · Channels│  │
│  └─────────────────────────┘  │  └───────────────────────────────────────┘  │
│                               │  ┌ Binding ─ Type/Model/Map/Points/Why/Read┐  │
│                               │  └───────────────────────────────────────┘  │
│                               │  ┌ Channel info (after clicking a channel)┐ │
│                               │  └───────────────────────────────────────┘  │
└───────────────────────────────┴──────────────────────────────────────────────┘
```

- Device on the faceplate = `selectedDevice` → first online → first device in the tree.
- **No device list on Home** — the left device tree already lists devices.
- Faceplate panel width is draggable (splitter) and remembered in `localStorage`.
- Device state card: **Alarms** (live), **Outputs ON**, **Inputs** lit, **Channels** from the model.
- Binding card: Type / Model / Map / Points / Why / Read (hover for raw detail).
- Clicking a channel row or TAG cell opens the Channel info card and highlights the channel.

### 2.1 Faceplate drawing (`DeviceFaceplate.tsx` + `.module.css`)

Native DOM/CSS (no SVG file is loaded), drawn on a **1040 × 1900 design canvas** and scaled
to the requested pixel height (`transform: scale(height / 1900)`; hero passes 820, default 900).

| Block | Details |
|---|---|
| Chassis | 4 mounting ears + screws, body (908×1808 r44), bevel, panel (824×1716 r20) |
| Headers | blue `#336699` badges `INPUTS 1-32`, `OUTPUTS DO / AO` |
| UI rows ×32 | lamp dot (`data-lamp`), screw terminal, label `UI1..UI32`; row `data-channel` |
| TAG columns ×2 | left strip = inputs (one cell per UI row), right strip = outputs (DO then AO, one cell per output row); cell height = row pitch (`data-tag-row`), header `TAG` |
| DO rows ×12 | right-aligned label, two-position rocker (`data-rocker`: left OFF grey / right ON green), terminal, lamp |
| AO rows ×12 | right-aligned label, `0-10V` note, terminal, lamp |
| LCD + keypad | green screen (`T3-BB / PANEL 1 UNIT 1 / RUN 56 CH / 192.168.0.140` placeholder), ◀ ▶ ✓ keys |
| Ports block | ETH1 (10/100), COM1 (RS485 MAIN), COM2 (RS485 SUB), COM3 (RS232), USB (OPTION) — TX/RX lamps |
| Footer | brand = unit label (e.g. `T3-BB`), `CONTROLLER`, `MODEL: …`, channel line, PWR/RUN/ERR LEDs |

Binding hooks already in the DOM: `data-channel="UI1..UI32|DO1..DO12|AO1..AO12"`,
`data-lamp`, `data-rocker`, `data-tag-row`.
Offline: `.canvasOffline` (opacity 0.55 + grayscale 0.4).
Unknown model: the default T3-BB layout with an `Unresolved` chip (see `04-binding-design.md §14`).
