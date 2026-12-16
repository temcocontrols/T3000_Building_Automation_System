# T3BB Faceplate — Requirements, Design & Tracking

Tracking home for the T3 controller faceplate ("virtual device") feature
(issue [#508](https://github.com/temcocontrols/T3000_Building_Automation_System/issues/508)).

- **Artwork / requirements baseline**: this folder + `Documentation/T3BB-panel-artwork.md`
  (Maurice's artwork package, `Documentation/images/t3bb-panel-artwork/`).
- **Real code lives in `T3000Webview`** (`feature/t3-v2` branch):
  `src/t3-react/features/dashboard/…`, `src/t3-react/features/trendlogs/…`.
- Status: **layout / IA phase implemented, point binding designed, not coded yet.**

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
| R6 | Model detection via `mini_type` (settings Action 17 / entryType 98) | `04-binding-design.md §2-3` | — | Pending |
| R7 | Model → channel counts / channel map tables | `04-binding-design.md §3-4` | — | Pending |
| R8 | Lamp / rocker / tag-column binding to point rows | `04-binding-design.md §5-6` | data hooks in place (`data-channel`, `data-lamp`, `data-rocker`, `data-tag-row`) | Pending |
| R9 | Poll while mounted; offline keeps last values dimmed | `04-binding-design.md §5` | offline dim done | Pending |
| R10 | Rocker click writes output (same path as Outputs page) + read-only state | `04-binding-design.md §7` | — | Pending |
| R11 | Generic faceplate for models without art | `04-binding-design.md §8` | placeholder fallback | Pending |
| R12 | Tag columns show user labels | `04-binding-design.md §5` | — | Pending |
| R13 | Works for virtual devices `(VD)` | `04-binding-design.md §8` | — | Pending |
| R14 | Hero state tiles (Outputs ON, Last update) | `03-ui-design.md §1`, `04-binding-design.md §5` | placeholder `—` | Pending |

## Decision log

See the D1–D19 table at the end of `02-analysis.md` (status column kept up to date here):

| # | Question | Answer / status |
|---|---|---|
| D1 | What is "Home" vs "device view" | Home = Virtual Device hero; ops/trend = Trend Dashboard; Trend Log dialog = storage |
| D2 | Which device is shown | `selectedDevice` → first online → first device |
| D3 | Model detection | Planned: `mini_type` (settings byte 19) with `productClassId` / name fallback |
| D4 | Channel → point index map | Confirmed: UI1..n = IN1..n, DO1..n = OUT1..n, AO1..n = OUT(do+1).. |
| D5 | What feeds each lamp | **Open** |
| D6 | Lamp colour / blink spec | **Open** |
| D7 | Rocker click semantics (H-O-A vs Auto/Manual) | **Open** |
| D8 | Read-only / "locked" definition | **Open** (proposal: offline / not writable / no permission) |
| D9 | Audit of output edits | **Open** |
| D10 | Which label in tag columns | **Open** (proposal: fullLabel → label → channel id) |
| D11 | Label on drawing (not "T3000") | **Open** (proposal: unit's own label; model as sub-title) |
| D12 | SQLite item → trend log dialog | **Confirmed + done** |
| D13 | Virtual devices | **Open** (recognise by `(VD)` suffix? simulated state?) |
| D14 | "2× panel height" | Resolved by native drawing: 1040×1900 design canvas scaled to height (820 in hero, 900 default) — tunable |
| D15 | Poll interval while Home visible | **Open** (proposal: 5–10 s, only while mounted) |
| D16 | Generic faceplate design | **Open** |
| D17 | Art with per-channel ids | Resolved: native DOM/CSS drawing with `data-channel` attributes (no SVG ids needed) |
| D18 | Canonical artwork / website check | **Open** — branch screenshot SVG vs requirement-folder Rev1 vector |
| D19 | AO read-only or controllable in v1 | **Open** |

## Change log

| Date | Change |
|---|---|
| 2026-12-16 | Initial docs: requirements, analysis, UI design, binding design, implementation log, test plan |
