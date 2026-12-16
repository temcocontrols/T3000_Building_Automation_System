# T3 Controller Faceplate

Technical documentation for the Home faceplate ("virtual device") feature of
`T3000Webview` (issue
[#508](https://github.com/temcocontrols/T3000_Building_Automation_System/issues/508)).

- Implementation: `T3000Webview` (`feature/t3-v2`), `src/t3-react/features/dashboard/` and
  `src/t3-react/shared/`.
- Requirement source: `01-requirements.md`.
- Artwork reference: `Documentation/T3BB-panel-artwork.md` and
  `Documentation/images/t3bb-panel-artwork/`.

## Documents

| File | Content |
|---|---|
| `01-requirements.md` | Issue #508 scope, functional requirements, acceptance criteria |
| `02-analysis.md` | Webview state, C++ data sources (device type, channel constants, actions), decisions |
| `03-ui-design.md` | Home layout, faceplate drawing, geometry, notice bars |
| `04-binding-design.md` | Type read → model → channel map → values → state → writes, port activity, diagnostics |
| `05-implementation.md` | Modules, hooks, components, tests |
| `06-test-plan.md` | Acceptance criteria, binding and interaction test cases, automated checks |

## Requirement map

| # | Requirement | Implementation |
|---|---|---|
| R1 | Faceplate drawn for the selected device | `DeviceFaceplate.tsx` + `.module.css` |
| R2 | Device follows the device tree selection | `DashboardPage.tsx`, `DeviceHero.tsx` |
| R3 | Home = Virtual Device hero | `DashboardPage.tsx`, `DeviceHero.tsx` |
| R4 | Model detection via `mini_type` | `deviceTypeApi.ts`, `useDeviceModel.ts`, `deviceModel.ts` |
| R5 | Model → channel counts / channel map | `deviceModel.ts` |
| R6 | Lamp / rocker / tag-column binding | `faceplateBinding.ts`, `useDevicePoints.ts`, `useDeviceFaceplate.ts` |
| R7 | Poll while mounted; offline keeps values dimmed | `useDevicePoints.ts`, `.canvasOffline` |
| R8 | Rocker click writes the output; read-only state | `outputWriteService.ts`, `useDeviceFaceplate.ts` |
| R9 | One layout for every model, rows from the counts; height follows the rows | `FaceplateHost.tsx`, `DeviceFaceplate.tsx` (`faceplateGeometry`) |
| R10 | Tag columns show user labels | `DeviceFaceplate` tag columns |
| R11 | Virtual devices `(VD)` | same path as real devices |
| R12 | Port TX/RX lamps | `devicePortActivityApi.ts`, `useDevicePortActivity.ts` |
| R13 | Machine label on the drawing | `DeviceFaceplate` brand area |
| R14 | Binding diagnostics (type, model, map, points, why, read) | `useDeviceFaceplate` diagnostics, `DeviceHero` Binding card |
| R15 | Notice bars for unresolved type / zero-channel model | `DeviceFaceplate` (`data-faceplate-notice`) |
| R16 | Read failures surfaced; How-to-refresh drawer | `DeviceHero`, `StatusBar`, `panelDataRefreshService` |

## Key files

```
src/t3-react/shared/services/deviceTypeApi.ts        Action 17 / entryType 98 → mini_type, fw
src/t3-react/shared/services/deviceModel.ts          PRODUCT_* / PM_* / name tables, channel map, geometry
src/t3-react/shared/services/faceplateBinding.ts     row → ChannelState, fault decode, mode rules
src/t3-react/shared/services/outputWriteService.ts   Action 16 write (value + control), DB copy × 1000
src/t3-react/shared/services/devicePortActivityApi.ts MISC health block (COM TX/RX counters)
src/t3-react/shared/hooks/useDeviceModel.ts          settings read + resolution
src/t3-react/shared/hooks/useDevicePoints.ts         DB paint, device read, 10 s poll
src/t3-react/shared/hooks/useDeviceFaceplate.ts      binding state machine, writes, diagnostics
src/t3-react/features/dashboard/components/DeviceFaceplate.tsx  drawing + geometry + notice bars
src/t3-react/features/dashboard/components/DeviceHero.tsx       hero, state card, Binding card
```
