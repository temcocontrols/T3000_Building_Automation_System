# 05 — Implementation

Code lives in `T3000Webview` (`feature/t3-v2`), under `src/t3-react/`.

## 1. Services

| Module | Responsibility |
|---|---|
| `shared/services/deviceTypeApi.ts` | Action 17 / entryType 98 read of the 400-byte settings block → `miniType` (19), `fwMain` (22), `fwSub` (23); 5 min cache per serial (`getCachedDeviceTypeInfo`, `clearDeviceTypeCache`); throws when the block is short. |
| `shared/services/deviceModel.ts` | C++ mirror: `MINI_TYPE_MODELS` (`PRODUCT_*`), `PRODUCT_CLASS_MODELS` (`PM_*`), `NAME_MODELS`; `matchDeviceModel` (rule + model), `resolveDeviceModel`, `resolveDeviceModelFromRecord`; `getMiniTypeDisplayName` (`Getminitypename`), `getProductClassInfo`; `buildChannelMap`, `describeChannelMap`, `channelIdFor`; `DEFAULT_FALLBACK_MODEL`; `faceplateGeometry` / `faceplateAspectFor`. Counts come from the constants tables; `max_in` / `max_out` are not used. |
| `shared/services/faceplateBinding.ts` | `toChannelStates(channels, inputs, outputs, options)`; row lookup by 0-based index (`inputIndex` / `outputIndex` or `IN`/`OUT` id); `ChannelState` (value, rawValue, on, alarm, faultText, mode, writable, readOnlyReason, label); packed input fault decode; output mode; `formatChannelValue`, `formatChannelMode`, `describeRowFields`; `summarisePointRows`. |
| `shared/services/outputWriteService.ts` | `writeOutputPoint`: `PUT /api/t3_device/outputs/{serial}/{index}` (Action 16 + DB save) with `value` 1/0, `autoManual` 1 and `control` 1/0 for digital outputs, then `PUT …/{index}/db` with `value` × 1000. |
| `shared/services/devicePortActivityApi.ts` | Action 17 / entryType 96 MISC block: validates markers (`0x55`, `0xff`, `0x55`) and parses `com_rx[3]`, `com_tx[3]`, `collision`, `packet_error`, `timeout` (bytes 147–188); `null` when the block is unavailable. |
| `shared/services/panelDataRefreshService.ts` | `refreshFromDevice` (Action 17 → DB save), `RefreshOptions.endIndex`, `quiet`, `SERIAL_MISMATCH_HINT`, `isSerialMismatchMessage`, `withSerialMismatchHint`. |
| `shared/services/faceplateRegistry.ts` | Legacy wrapper over `resolveDeviceModelFromRecord` / `DeviceModel` types. |

## 2. Hooks

| Module | Responsibility |
|---|---|
| `shared/hooks/useDeviceModel.ts` | Settings read + cache; provisional model from the device record; `resolution { rule, detail, isFallback }`, `attempt { tried, ok, error, panelId, objectInstance }`, `typeInfo`, `error`, `refresh`. |
| `shared/hooks/useDevicePoints.ts` | DB paint (`input-points` / `output-points`), `PanelDataRefreshService.refreshFromDevice` for input + output, re-read DB rows, 10 s poll (`FACEPLATE_POLL_MS`), 60 s back-off after a failed read, `inputEndIndex` / `outputEndIndex` from the model, `patchOutput`, serial guard against stale responses. |
| `shared/hooks/useDeviceFaceplate.ts` | Binding state machine: model → channel map → states → `outputsOn` / `outputsTotal`, `toggleOutput` (throws with the read-only reason), `refresh`, `portActivity`, `diagnostics` (`FaceplateDiagnostics`). |
| `shared/hooks/useDevicePortActivity.ts` | 30 s MISC read while online; lamp state from counter deltas; 60 s back-off when unavailable. |
| `shared/hooks/usePageRefresh.ts` | Page refresh event (`PAGE_REFRESH_EVENT`) used by the global Refresh Data action and the status bar drawer. |

## 3. Components

| Module | Responsibility |
|---|---|
| `features/dashboard/components/DeviceFaceplate.tsx` + `.module.css` | Native DOM/CSS drawing: chassis, badges, UI rows, DO/AO rows, tag columns, LCD/keypad, ports, footer; model-driven rows and geometry (`--fp-shift`); notice bars (`unresolved` / `no-channels`); channel hover/select (`data-channel`, `data-selected`); rocker toggle (click / Enter / Space) with busy and locked states; offline dim. |
| `features/dashboard/components/FaceplateHost.tsx` | Pass-through from `DeviceHero` to `DeviceFaceplate` (device, model, states, height, port activity, selection, notice reason/detail). |
| `features/dashboard/components/DeviceHero.tsx` + `.module.css` | Hero layout: faceplate panel (resizable), device picker, refresh, state card, Binding card, channel info card; reports `binding.error` to the status bar. |
| `features/dashboard/pages/DashboardPage.tsx` + `.module.css` | Home: attention chip + `DeviceHero`; passes `writesBlocked`. |
| `layout/StatusBar.tsx`, `store/statusBarStore.ts` | Status bar; `How to refresh` link + drawer for the serial/panel mismatch message (`Try refresh again` dispatches `PAGE_REFRESH_EVENT`). |
| `features/settings/services/settingsRefreshApi.ts` | Uses `getMiniTypeDisplayName` for the `mini_type` name (bit masking removed). |

## 4. Tests

`test/vitest/__tests__/T3000/faceplate.test.ts`:

- `deviceModel` — `mini_type` resolution (T3-BB 1/5, T3-LB 2/6, TSTAT11 31), product-class
  fallback, name fallback, unresolved → `DEFAULT_FALLBACK_MODEL`;
  constants-based counts for TINY / FAN / RMC-1232 / Nano / AIRLAB and no use of
  `max_in` / `max_out`; `getMiniTypeDisplayName`, `getProductClassInfo`.
- `deviceModel` channel map — 56 T3-BB channels, index mapping, `describeChannelMap`.
- `faceplateBinding` — row binding, value formatting, read-only reasons, packed input
  fault decode, output alarm decode, DO mode rules, analog input manual rule, row-index
  lookup, `summarisePointRows`.
- `devicePortActivityApi` — MISC health block parsing and marker validation.

```
npx vitest run test/vitest/__tests__/T3000/faceplate.test.ts
```
