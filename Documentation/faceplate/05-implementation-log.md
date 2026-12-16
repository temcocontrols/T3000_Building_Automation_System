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

## Phase 3 — point binding (R6–R14) — implemented, see `04-binding-design.md`

| File | What |
|---|---|
| `src/t3-react/shared/services/deviceTypeApi.ts` (new) | `readDeviceTypeInfo`: FFI Action 17 / entryType 98 (`T3Transport.getDeviceSettings`), 400-byte `Str_Setting_Info` → `miniType` (19), `fwMain`/`fwSub` (22/23), `maxIn`/`maxOut` (267/268); 5-min cache + `clearDeviceTypeCache`. Throws on a short block (busy / offline). |
| `src/t3-react/shared/services/deviceModel.ts` (new) | C++ mirror: `PRODUCT_*` (`mini_type`) → counts, `PM_*` product-class fallback, product-name patterns; ESP32 T3 `fw >= 6.37` takes `max_in` / `max_out` (DO kept, rest AO); `buildChannelMap` (UI→IN, DO→OUT, AO→OUT(do+1)..). Layout ids: `T3-BB` otherwise generic. |
| `src/t3-react/shared/services/faceplateBinding.ts` (new) | `toChannelStates` (row lookup by 0-based index), `ChannelState` (value/rawValue/on/alarm/mode/writable/readOnlyReason/label), lamp rules, `formatChannelValue` / `formatChannelMode`. Value scaling follows the firmware: DB & Action 17 raw × 1000, Action 16 `value * 1000`. |
| `src/t3-react/shared/services/outputWriteService.ts` (new) | Rocker write = `PUT /api/t3_device/outputs/{sn}/{index}` (Action 16 + DB save) then a `/db` PUT with the × 1000 value so the cached row matches the firmware. Sets Auto/Manual = 1 (Manual). |
| `src/t3-react/shared/hooks/useDeviceModel.ts` (new) | Settings read + cache; provisional model from the device record so the drawing never waits; failed read keeps the provisional model and reports `error`. |
| `src/t3-react/shared/hooks/useDevicePoints.ts` (new) | DB rows first (`input-points` / `output-points`), then `PanelDataRefreshService.refreshFromDevice` input + output, re-read rows, poll every 10 s while mounted + online; offline keeps rows; sub-devices show DB rows only; `patchOutput` for optimistic writes. |
| `src/t3-react/shared/hooks/useDeviceFaceplate.ts` (new) | The binding state machine: model → channel map → states → `outputsOn` / `outputsTotal`, `toggleOutput` (throws with the read-only reason), combined `refresh`. |
| `src/t3-react/features/dashboard/components/DeviceFaceplate.tsx` | Bound drawing: dynamic channel rows from the model, lamp on/alarm classes, rocker knob MAN-OFF/AUTO/MAN-ON from `hwSwitchStatus` + click/keyboard toggle (locked when not writable), 2 tag columns × ⌈channels/2⌉ cells carrying `fullLabel → label → id`, LCD/footer/badges from the model, RUN/ERR LEDs. |
| `src/t3-react/features/dashboard/components/FaceplateHost.tsx` (new) | Draws the default T3-BB faceplate for every model (the separate generic panel was later removed — see Phase 5). |
| `src/t3-react/features/dashboard/components/DeviceHero.tsx` | Wired to `useDeviceFaceplate`; live tiles (Channels, Outputs ON, Last update), read-failure notice, rocker writes with status-bar messages + read-only warnings, page-refresh hook. |
| `src/t3-react/features/dashboard/pages/DashboardPage.tsx` | Passes `writesBlocked` (sync health) to the hero. |
| `src/t3-react/shared/services/faceplateRegistry.ts` | Reduced to a deprecated wrapper over `resolveDeviceModelFromRecord`. |

### Decisions taken as defaults (confirm)

| # | Default |
|---|---|
| D5/D6 | UI digital lit when value ON (raw ≥ 500); UI analog lit when the reading is healthy; DO lit when ON; AO lit when > 0; fault `status` → red. No blink. |
| D7 | Rocker click toggles the DO value and sets Auto/Manual = Manual (same as the Outputs page). |
| D8 | Locked when offline / sub-device / database writes blocked / no point row; tooltip carries the reason. |
| D10 | Tag cells show `fullLabel → label → channel id`, one cell per channel. |
| D13 | Virtual devices use the same path (no `(VD)` special case). |
| D15 | Poll every 10 s while mounted + online. |
| D16 | Resolved — no separate generic faceplate; every model draws the T3-BB layout with its own channel counts. |
| D19 | AO read-only in v1; only DO rockers write. |

## Phase 4 — finishing touches

| File | What |
|---|---|
| `src/t3-react/shared/services/devicePortActivityApi.ts` (new) | MISC health read (Action 17 / entryType 96): validates the block markers (`0x55`, `0xff`, `0x55`) and parses `com_rx[3]` / `com_tx[3]` / `collision` / `packet_error` / `timeout` at bytes 147–188. Returns null when the device does not report the health layout (current firmware copies the settings block — see `04-binding-design.md §12`). |
| `src/t3-react/shared/hooks/useDevicePortActivity.ts` (new) | 30 s poll while online; lit lamps from counter deltas; 60 s back-off when the block is unavailable; reset on device switch. |
| `src/t3-react/features/dashboard/components/DeviceFaceplate.tsx` | Port TX/RX lamps bound (ETH1 = link, COM1–3 = counters, USB none) with counter tooltips; brand area shows the unit's own label (`productName` → tree label → model) with adaptive font size; alarm lamps blink. |
| ~~`GenericFaceplate.module.css`~~ | Removed with the generic faceplate (Phase 5). |
| `src/t3-react/shared/services/panelDataRefreshService.ts` | `RefreshOptions.endIndex` — full refresh can stop at the model's channel count. |
| `src/t3-react/shared/hooks/useDevicePoints.ts` | `inputEndIndex` / `outputEndIndex` options, passed to the refresh; no extra effect deps (refs). |
| `src/t3-react/shared/hooks/useDeviceFaceplate.ts` | Computes the end indexes from the model, exposes `portActivity`. |
| `src/t3-react/features/dashboard/components/FaceplateHost.tsx`, `DeviceHero.tsx` | Pass `portActivity` through. |
| `src/t3-react/shared/services/deviceModel.ts` | Labels aligned with `Getminitypename`; `getMiniTypeDisplayName(miniType)` (incl. `(Asix)` for 1–4). |
| `src/t3-react/features/settings/services/settingsRefreshApi.ts` | Dropped the two wrong `mini_type` name maps; `MiniTypeName` and the parse logs use `getMiniTypeDisplayName`. |

## Phase 5 — diagnostics + single default layout

| File | What |
|---|---|
| `src/t3-react/shared/hooks/useDeviceModel.ts` | Returns `typeInfo` (the raw settings bytes actually read). |
| `src/t3-react/shared/hooks/useDeviceFaceplate.ts` | `diagnostics` — model source, mini_type + display name, fw, max_in/max_out, class/name, model counts, channel-map summary, rows + index range, matched channels, last update, flags, error. |
| `src/t3-react/shared/services/deviceModel.ts` | `describeChannelMap(model)` ("UI1..UI10 → IN1..IN10 · DO1..DO5 → OUT1..OUT5 · AO1..AO2 → OUT6..OUT7"). |
| `src/t3-react/shared/services/faceplateBinding.ts` | `summarisePointRows(rows, pointType)` → count + index range. |
| `src/t3-react/features/dashboard/components/DeviceHero.tsx` + `.module.css` | **Binding** block at the top of the state panel (Type / Model / Map / Points / Read). |
| `src/t3-react/features/dashboard/components/GenericFaceplate.tsx` + `.module.css` | Removed — every model now draws the T3-BB faceplate with its own channel counts (row gap tightens when a model has more rows than the T3-BB slot). |
| `DeviceFaceplate.tsx` | Tag cells no longer print the channel id twice when the point has no label. |

## Phase 6 — resolution rules, fallback drawing, diagnostics hover

| File | What |
|---|---|
| `src/t3-react/shared/services/deviceModel.ts` | `matchDeviceModel` returns the rule (`mini_type` / `product_class` / `name`); `PRODUCT_CLASS_INFO` + `getProductClassInfo` (`PM_*` names + family notes); `DEFAULT_FALLBACK_MODEL` (T3-BB counts, `isFallback: true`). |
| `src/t3-react/shared/hooks/useDeviceModel.ts` | Returns `resolution { rule, detail, isFallback }` + `attempt { tried, ok, error, panelId, objectInstance }`; unresolved falls back to the default T3-BB model instead of null. |
| `src/t3-react/shared/hooks/useDeviceFaceplate.ts` | Diagnostics gain `rule`, `detail`, `isFallback`, `productClassLabel/Note`, `nameShowOnTree`, `showLabelName`, settings attempt + target. |
| `src/t3-react/features/dashboard/components/DeviceHero.tsx` | Binding block adds the **Why** row, hover text on every row (raw fields, settings target/result, error), `Unresolved` chip + `default layout` tile text, cache-aware read-failure notice. |

### Not verified by a test run

Per the repository rule the change was not run through `tsc` / tests in this session — the user verifies manually.
