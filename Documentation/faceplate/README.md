# T3BB Faceplate — Requirements, Design & Tracking

Tracking home for the T3 controller faceplate ("virtual device") feature
(issue [#508](https://github.com/temcocontrols/T3000_Building_Automation_System/issues/508)).

- **Artwork / requirements baseline**: this folder + `Documentation/T3BB-panel-artwork.md`
  (Maurice's artwork package, `Documentation/images/t3bb-panel-artwork/`).
- **Real code lives in `T3000Webview`** (`feature/t3-v2` branch):
  `src/t3-react/features/dashboard/…`, `src/t3-react/features/trendlogs/…`.
- Status: **layout / IA phase + point binding implemented (R1–R14); open decisions D9, D11, D18.**

## Documents

| File | Content |
|---|---|
| `01-requirements.md` | Issue #508 text, discussion quotes, artwork, scope, acceptance |
| `02-analysis.md` | Current webview state, C++ data sources, gap analysis |
| `03-ui-design.md` | Home, Trend Dashboard, Trend Log dialog layouts, routes |
| `04-binding-design.md` | Device type → channel map → point values → faceplate flow |
| `05-implementation-log.md` | What has been built, where, verification |
| `06-test-plan.md` | Acceptance criteria + manual test checklist |

## Status board

| # | Item | Design | Code (T3000Webview) | Status |
|---|---|---|---|---|
| R1 | Faceplate drawn for the selected device (T3-BB: 32 UI / 12 DO / 12 AO) | `03-ui-design.md §2` | `features/dashboard/components/DeviceFaceplate.tsx` | Layout done (native DOM/CSS, static art) |
| R2 | Faceplate follows device tree selection | `03-ui-design.md §1` | `DashboardPage.tsx` + `DeviceHero.tsx` | Done (selector + tree) |
| R3 | Home = Virtual Device hero; ops/trend items moved off Home | `03-ui-design.md §1` | `DashboardPage.tsx`, `DeviceHero.tsx` | Done |
| R4 | New Trend Dashboard sub-home (`/t3000/trend-dashboard`) | `03-ui-design.md §3` | `TrendDashboardPage.tsx` | Done |
| R5 | SQLite / DB storage info in the Trend Log dialog | `03-ui-design.md §4` | `TrendChartContent.tsx`, `SyncHealthWidget.tsx` | Done |
| R6 | Model detection via `mini_type` (settings Action 17 / entryType 98) | `04-binding-design.md §2` | `shared/services/deviceTypeApi.ts`, `shared/hooks/useDeviceModel.ts` | Done (cached read + product-class/name fallback) |
| R7 | Model → channel counts / channel map tables | `04-binding-design.md §3-4` | `shared/services/deviceModel.ts` | Done (C++ mirror + ESP32 max_in/max_out) |
| R8 | Lamp / rocker / tag-column binding to point rows | `04-binding-design.md §5-6` | `shared/services/faceplateBinding.ts`, `useDevicePoints.ts`, `useDeviceFaceplate.ts` | Done |
| R9 | Poll while mounted; offline keeps last values dimmed | `04-binding-design.md §5` | `useDevicePoints.ts` (10 s poll), `DeviceFaceplate` offline dim | Done |
| R10 | Rocker click writes output (same path as Outputs page) + read-only state | `04-binding-design.md §7` | `shared/services/outputWriteService.ts`, `DeviceFaceplate` | Done |
| R11 | All models draw the same default faceplate layout (T3-BB drawing, rows from the model's channel counts) | `04-binding-design.md §7-8` | `FaceplateHost.tsx` → `DeviceFaceplate.tsx` | Done |
| R12 | Tag columns show user labels | `04-binding-design.md §5` | `DeviceFaceplate` tag columns (2 × ⌈channels/2⌉ cells) | Done |
| R13 | Works for virtual devices `(VD)` | `04-binding-design.md §8` | device list + model resolution (no special-casing) | Done (uses the same path) |
| R14 | Hero state tiles (Outputs ON, Last update) | `03-ui-design.md §1`, `04-binding-design.md §5` | `DeviceHero.tsx` | Done |
| R15 | Port TX/RX lamps bound to the device health counters | `04-binding-design.md §12` | `devicePortActivityApi.ts`, `useDevicePortActivity.ts`, `DeviceFaceplate` | Done (ETH1 = link, COM1–3 = MISC counters, USB none) |
| R16 | Machine label on the drawing (not the T3000 logo) | `01-requirements.md §2` | `DeviceFaceplate` brand area | Done |
| R17 | Binding diagnostics on the Home state panel (type, model, map, points, **why**, read) with hover details; unresolved types draw the default T3-BB layout instead of an error card | `04-binding-design.md §14` | `useDeviceFaceplate` diagnostics, `useDeviceModel` resolution, `DeviceHero` Binding block | Done |
| R18 | Drawing adapts to any channel count (row gap tightens when a model has more rows than the T3-BB slot); separate generic panel removed | `04-binding-design.md §7` | `DeviceFaceplate.tsx` | Done |

## Decision log

See the D1–D19 table at the end of `02-analysis.md` (status column kept up to date here):

| # | Question | Answer / status |
|---|---|---|
| D1 | What is "Home" vs "device view" | Home = Virtual Device hero; ops/trend = Trend Dashboard; Trend Log dialog = storage |
| D2 | Which device is shown | `selectedDevice` → first online → first device |
| D3 | Model detection | Planned: `mini_type` (settings byte 19) with `productClassId` / name fallback |
| D4 | Channel → point index map | Confirmed: UI1..n = IN1..n, DO1..n = OUT1..n, AO1..n = OUT(do+1).. |
| D5 | What feeds each lamp | Default coded — UI digital: value ON (raw ≥ 500); UI analog: healthy reading; DO: value ON; AO: value > 0; fault `status` → red |
| D6 | Lamp colour / blink spec | Default coded — green `#35c05a` lit, red `#d13438` alarm with a 1 s hardware-style blink (CSS `lampBlink`); no theme colours |
| D7 | Rocker click semantics (H-O-A vs Auto/Manual) | Default coded — click toggles the DO value and sets Auto/Manual = Manual (1), same as the Outputs page Value + Auto/Man edit; knob shows MAN-OFF / AUTO / MAN-ON from `hwSwitchStatus` |
| D8 | Read-only / "locked" definition | Default coded — offline, sub-device (parent-managed), database writes blocked, or no point row → rocker locked with a reason tooltip |
| D9 | Audit of output edits | **Open** — writes go through `PUT /outputs/{sn}/{idx}` (same server path as the Outputs page, no extra audit trail) |
| D10 | Which label in tag columns | Default coded — `fullLabel` → `label` → channel id; 2 columns × ⌈channels / 2⌉ rows = one cell per channel |
| D11 | Label on drawing (not "T3000") | Done — brand area shows the unit's own label (`productName` → tree label → model), font shrinks for longer labels; footer shows `MODEL: T3-BB` |
| D12 | SQLite item → trend log dialog | **Confirmed + done** |
| D13 | Virtual devices | Default coded — virtual devices use the same path (no `(VD)` special-casing; model from type/settings or name) |
| D14 | "2× panel height" | Resolved by native drawing: 1040×1900 design canvas scaled to height (820 in hero, 900 default) — tunable |
| D15 | Poll interval while Home visible | Default coded — points every 10 s (range limited to the model's channel counts), port counters every 30 s; stopped on unmount / device switch; skipped for sub-devices |
| D16 | Generic faceplate design | Resolved — no separate generic faceplate: every model draws the T3-BB layout with its own channel counts (UI / DO / AO rows, 2 tag columns, LCD, ports, LEDs) |
| D17 | Art with per-channel ids | Resolved: native DOM/CSS drawing with `data-channel` attributes (no SVG ids needed) |
| D18 | Canonical artwork / website check | **Open** — branch screenshot SVG vs requirement-folder Rev1 vector |
| D19 | AO read-only or controllable in v1 | Default coded — AO read-only in v1; only DO rockers write |
| D20 | Port TX/RX lamp source | Coded — ETH1 = network link (online), COM1–COM3 = MISC health counters (Action 17 / entryType 96, bytes 147–188, 30 s poll, lamp lit while the counter rises), USB = none. Firmware currently returns the settings block for READ_MISC (BacnetWebView.cpp READ_MISC copy) → lamps stay dark with a "not reported" tooltip until the C++ copy is fixed |

## Change log

| Date | Change |
|---|---|
| 2026-12-16 | Initial docs: requirements, analysis, UI design, binding design, implementation log, test plan |
| 2026-12-16 | Point binding implemented in T3000Webview (R6–R14); default decisions recorded for D5–D8, D10, D13, D15, D16, D19 |
| 2026-12-16 | Phase 4: port TX/RX lamps (R15), machine label on the drawing (R16/D11), alarm blink (D6), range-limited poll, shared `mini_type` name table for the Settings page |
