# 03 — UI Design (Home / Trend Dashboard / Trend Log dialog)

## 1. Page & route map

| Route | Page | Purpose |
|---|---|---|
| `/t3000/dashboard` (also `/t3000`) | `DashboardPage` | Home = **Virtual Device** (faceplate + device state) |
| `/t3000/trend-dashboard` | `TrendDashboardPage` (new) | Trend log sub-home: mode, storage overview, trend chart, DB health, monitoring, network |
| `/t3000/trends/chart?mode=full&config=1` | `TrendChartPage` → `TrendChartContent` | Trend Log dialog opened directly on the "Database & Storage" config |

PageHeader breadcrumb: `/t3000/trend-dashboard` → `Dashboard › Trend Dashboard`.
Global Refresh Data (`usePageRefresh` + `Header.tsx` `REFRESHABLE_PATHS`) includes
`/t3000/dashboard` and `/t3000/trend-dashboard`.

## 2. Home (`/t3000/dashboard`)

```
┌──────────────────────────────────────────────────────────────────────────────┐
│ ⚠ Attention chip (only if needed: restart pending / shared DB disconnected / │
│   writes blocked / sampling paused)                        [Trend Dashboard →] │
├──────────────────────────────────────────────────────────────────────────────┤
│ VIRTUAL DEVICE    [T3-BB-144 (240488) ▼]            ● Online   ⟳  Trend Dashboard → │
│  ┌────────────────┐  T3-BB-144  [T3-BB]                                      │
│  │                │  SN 240488 · Panel 1 · BACnet · 192.168.0.140             │
│  │   faceplate    │  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐          │
│  │  (virtual      │  │ Alarms  │ │ Outputs │ │ Inputs  │ │ Updated │          │
│  │   device)      │  │   0     │ │   —     │ │   —     │ │   —     │          │
│  │                │  └─────────┘ └─────────┘ └─────────┘ └─────────┘          │
│  └────────────────┘  Open: [Inputs] [Outputs] [Variables] [Alarms]            │
│                      [Trend Logs] [Settings]                                  │
└──────────────────────────────────────────────────────────────────────────────┘
```

- Device on the faceplate = `selectedDevice` → first online → first device in the tree.
- **No device list on Home** — the left device tree already lists devices.
- Attention chip links to the Trend Dashboard.
- Hero tiles: **Alarms** (live), **Channels** (from model sheet), **Outputs ON** / **Last update**
  (placeholders until binding — see `04-binding-design.md`).

### 2.1 Faceplate drawing (`DeviceFaceplate.tsx` + `.module.css`)

Native DOM/CSS (no SVG file is loaded), drawn on a **1040 × 1900 design canvas** and scaled
to the requested pixel height (`transform: scale(height / 1900)`; hero passes 820, default 900).

| Block | Details |
|---|---|
| Chassis | 4 mounting ears + screws, body (908×1808 r44), bevel, panel (824×1716 r20) |
| Headers | blue `#336699` badges `INPUTS 1-32`, `OUTPUTS DO / AO` |
| UI rows ×32 | lamp dot (`data-lamp`), screw terminal, label `UI1..UI32`; row `data-channel` |
| TAG columns ×2 | 24 ruled cells each (`data-tag-row`), header `TAG` |
| DO rows ×12 | right-aligned label, H-O-A rocker pill (`data-rocker`), terminal, lamp |
| AO rows ×12 | right-aligned label, `0-10V` note, terminal, lamp |
| LCD + keypad | green screen (`T3-BB / PANEL 1 UNIT 1 / RUN 56 CH / 192.168.0.140` placeholder), ◀ ▶ ✓ keys |
| Ports block | ETH1 (10/100), COM1 (RS485 MAIN), COM2 (RS485 SUB), COM3 (RS232), USB (OPTION) — TX/RX lamps |
| Footer | brand `T3000 / CONTROLLER`, `MODEL: T3-BB-2R`, `56 CH 32 UI / 12 AO / 12 RO`, PWR/RUN/ERR LEDs |

Binding hooks already in the DOM: `data-channel="UI1..UI32|DO1..DO12|AO1..AO12"`,
`data-lamp`, `data-rocker`, `data-tag-row`.
Offline: `.canvasOffline` (opacity 0.55 + grayscale 0.4).
Unknown model: fallback card ("No faceplate layout for this model yet").

## 3. Trend Dashboard (`/t3000/trend-dashboard`) — new sub-home

```
┌ TREND DASHBOARD ────────────────────────── [Refresh ⟳]  [DB Config →] ─────────┐
│ Trend logs, database storage, sync & activity                                  │
├ MODE BANNER — Standalone / Shared DB Server / Client ──────────────────────────┤
├ TREND & STORAGE OVERVIEW ──────────────────────────────────────────────────────┤
│  Shared DB / Background Sync │ Last Sync / Last Poll │ Records Today │ DB Size  │
├ TREND LOGS — LAST 24 HOURS ── [Storage ⚙] [Verify Data] [View All →] [Policy] ─┤
│  chart                                                                          │
├ LOCAL DATABASE HEALTH / SYNC & DATABASE HEALTH ────────────────────────────────┤
│  role · backend · SQLite / center DB · sync interval · Activity Log · Test      │
│  Last Poll/Sync · Devices Today · Records Today · Trend Storage →               │
├ MONITORING ───────────────────────────────────── ok / failed / total  [Refresh] ┤
├ NETWORK TOPOLOGY (server / client only) ───────────────────────────────────────┤
└─────────────────────────────────────────────────────────────────────────────────┘
```

## 4. Trend Log dialog (`Trendlog Configuration` drawer in `TrendChartContent`)

Opened from the Trend Logs header **Storage ⚙** (or SyncHealthWidget "Trend Storage" link):

```
#/t3000/trends/chart?mode=full&config=1  → TrendChartContent opens the Config drawer
```

```
┌──────────────────────────── Trendlog Configuration ──────────────────────────┐
│  Sampling Interval               15 / 20 / 30 / 60 min / Custom               │
│  Refresh and Rediscover Interval 1 / 2 / 4 / 8 hours / Custom                │
│                                                                              │
│  DATABASE & STORAGE                                                          │
│  ┌──────────────────────────────────────────────────────────────────────────┐│
│  │ Backend: SQL Server / Local SQLite      Center DB: Connected/Standalone   ││
│  │ DB Size: 48.2 MB      Records Today: 12,340 (4,120 in · 2,100 out · …)    ││
│  │ DB Folder: C:\…\T3000 Output\Debug\Database                               ││
│  └──────────────────────────────────────────────────────────────────────────┘│
│  SYNC STATUS    Last Sync · Devices Today · Sync Interval                     │
│  Data Splitting Strategy   Database Files (n)   Cleanup Management           │
│  KEYBOARD SHORTCUTS                                                          │
│                                                   [Cancel]   [Save Changes]   │
└──────────────────────────────────────────────────────────────────────────────┘
```

`SyncHealthWidget` (on Trend Dashboard): DB Size / Center DB Target cells replaced by a
**Trend Storage → Open storage stats** link to this dialog.

## 5. Entry points & links

| From | To |
|---|---|
| Home attention chip | `/t3000/trend-dashboard` |
| Hero header "Trend Dashboard →" | `/t3000/trend-dashboard` |
| Trend Dashboard "DB Config →" | `/t3000/database/config` |
| Trend Logs "Storage ⚙" / SyncHealthWidget "Trend Storage" | `/t3000/trends/chart?mode=full&config=1` (dialog open) |
| Trend Logs "View All" / "Trend Policy" | `/t3000/trendlogs` / `#/t3000/haystack-tags` |
| Hero quick links | Inputs / Outputs / Variables / Alarms / Trend Logs / Settings |
