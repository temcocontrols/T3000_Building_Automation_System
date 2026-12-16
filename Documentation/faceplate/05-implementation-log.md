# 05 — Implementation Log

All code is in **`T3000Webview`** (`feature/t3-v2` branch).
This document is updated after each phase.

## Phase 1 — Faceplate layout + Home hero

| File | What |
|---|---|
| `src/t3-react/features/dashboard/components/DeviceFaceplate.tsx` + `.module.css` | Native DOM/CSS T3-BB faceplate (no SVG file loaded): 1040×1900 design canvas scaled via `transform: scale(height/1900)`; ears/screws, chassis, bevel, panel; INPUTS/OUTPUTS badges; 32 UI rows (lamp, terminal, label); 2 TAG columns (24 rows); 12 DO rows (label, H-O-A rocker, terminal, lamp); 12 AO rows (0-10V); LCD + keypad; ports block (ETH1/COM1/COM2/COM3/USB, TX/RX); footer brand/model/channel lines + PWR/RUN/ERR. Binding hooks: `data-channel`, `data-lamp`, `data-rocker`, `data-tag-row`. Offline dim `.canvasOffline`. `height` prop (default 900; hero passes 820). |
| `src/t3-react/features/dashboard/components/DeviceHero.tsx` + `.module.css` | Virtual Device hero: header (title, device `<select>`, online pill, refresh, `Trend Dashboard →`), left faceplate, right state panel: device name + model chip, SN/panel/protocol/IP; tiles Alarms / Channels / Outputs ON (placeholder) / Last update (placeholder); quick links Inputs, Outputs, Variables, Alarms, Trend Logs, Settings. |
| `src/t3-react/features/dashboard/pages/DashboardPage.tsx` + `.module.css` | Home = attention chip (only when restart pending / shared DB disconnected / writes blocked / sampling paused; link to Trend Dashboard) + `DeviceHero`. Devices section was added, then removed (the left device tree already lists devices). Trend Logs section moved to Trend Dashboard. |
| `src/t3-react/shared/services/faceplateRegistry.ts` | `getFaceplateModel(device)` — temporary product-name regex match for T3-BB (`/T3[\s_-]*BB/i`); to be replaced by `mini_type` resolution (`04-binding-design.md`). |
| `src/t3-react/shared/hooks/usePageRefresh.ts` (use) | Home + Trend Dashboard respond to the global Refresh Data toolbar action. |

## Phase 2 — Trend Dashboard sub-home + Trend Log dialog storage

| File | What |
|---|---|
| `src/t3-react/features/dashboard/pages/TrendDashboardPage.tsx` + `.module.css` (new) | `/t3000/trend-dashboard` sub-home: header (Refresh, `DB Config →`); ModeBanner; Trend & Storage Overview KPI (Shared DB / Background Sync, Last Sync / Last Poll, Records Today, DB Size); Trend Logs — Last 24 Hours (Refresh, Storage ⚙, Verify Data, View All, Trend Policy, Verify drawer); Local Database Health / Sync & Database Health (`SyncHealthWidget`); Monitoring (`RecentActivity` + ok/failed/total); Network Topology (server/client only); SyncLogDrawer. |
| `src/t3-react/features/dashboard/components/SyncHealthWidget.tsx` + `.module.css` | Removed DB Size and Center DB Target / DB Folder stat cells; added **Trend Storage · Open storage stats →** link opening `#/t3000/trends/chart?mode=full&config=1` (the Trend Log dialog). |
| `src/t3-react/features/trendlogs/components/TrendChartContent.tsx` | Config drawer: replaced "Database Status" card with **Database & Storage** (Backend, Center DB, DB Size, Records Today, DB Folder) and added **Sync Status** card (Last Sync, Devices Today, Sync Interval); loads `getSyncHealth()` when the drawer opens; auto-opens the drawer when the hash has `config=1`. |
| `src/t3-react/app/App.tsx`, `app/router/routes.ts`, `app/pages/index.ts` | Route `/t3000/trend-dashboard` → `TrendDashboardPage` (initial iteration `/t3000/system` / `SystemPage` was removed). |
| `src/t3-react/layout/PageHeader.tsx` | Breadcrumb `/t3000/trend-dashboard` → `Dashboard › Trend Dashboard`. |
| `src/t3-react/layout/Header.tsx` | `REFRESHABLE_PATHS` += `/t3000/dashboard`, `/t3000/trend-dashboard`. |
| `scripts/typecheck-baseline.json` | Baseline owned errors lowered **322 → 254** (old DashboardPage removed 68 errors). |

## Verification performed

| Check | Result |
|---|---|
| `node node_modules/typescript/bin/tsc -p tsconfig.json --noEmit` | 0 errors in all new/changed files (remaining errors pre-existing elsewhere) |
| `node scripts/typecheck-app.mjs` | `no regressions` (baseline 254) |
| ESLint on changed files | 0 errors; only pre-existing `no-explicit-any` warnings (`TrendChartContent`, `Header`) |
| Existing unit tests | none reference the changed components |

## Pending (next phase — see `04-binding-design.md`)

- `useDeviceModel` (settings Action 17 / entryType 98 → `mini_type`) + cache.
- `deviceModel.ts` (mini_type → counts/layout table, C++ mirror) and `buildChannelMap`.
- `useDevicePoints` (DB rows + `PanelDataRefreshService` refresh + poll).
- `toChannelStates` + layout registry (`T3-BB` + generic fallback).
- Wire states into `DeviceFaceplate` / `DeviceHero` tiles.
- Rocker write path + read-only states; tag-column labels; lamp colour/blink spec.
