# 02 — Analysis

## 1. Webview state before this work

| Area | Where (`T3000Webview`) | State |
|---|---|---|
| Home (desktop) | `src/t3-react/features/dashboard/pages/DashboardPage.tsx` | Dashboard of DB/system cards: ModeBanner, System Overview KPIs, Network Topology, Trend Logs 24h, Sync & DB Health, Monitoring. No device drawing, no live point values |
| Home (mobile) | `src/t3-mobile/pages/HomePageMobile.tsx` | Hero temperature + tiles; unchanged |
| Selected device | `src/t3-react/features/devices/store/deviceTreeStore.ts` | `selectedDevice` from the device tree (`selectNode` / `selectDevice`), persisted in `localStorage` `t3.lastSelectedDevice` |
| Device record | `GET /api/t3_device/devices` → `DeviceInfo` | `serialNumber, panelId, objectInstance, productName (free text), productClassId (PM_*), productId, ipAddress, protocol, isOnline, nameShowOnTree, showLabelName …` |
| Model type | settings 400-byte block (FFI Action 17 / entryType 98) | `mini_type` at byte 19 — used in Settings page only; its name maps are inconsistent (see §4) |
| Points | `GET /api/t3_device/devices/{sn}/input-points`, `/output-points` | 64 rows each (table capacity, not hardware count); rows carry `label`, `fullLabel`, `fValue`, `autoManual`, `digitalAnalog`, `rangeField`, `control`, `units`, `status` |
| Refresh from device | `src/t3-react/shared/services/panelDataRefreshService.ts` | `PanelDataRefreshService.refreshFromDevice / refreshAllInputs / refreshAllOutputs / refreshAllVariables` → FFI Action 17 → saves to DB. No continuous point poll |
| Output write | `features/outputs/pages/OutputsPage.tsx` | FFI Action 16 (`UPDATE_WEBVIEW_LIST`) + `PUT /api/t3_device/outputs/{sn}/{index}`; Auto/Manual via the same PUT |
| Audit / lock | — | No audit trail, no "locked panel" concept |
| Virtual devices | device list | No flag; visible only as name suffix `(VD)` |
| Trend log dialog | `features/trendlogs/components/TrendChartContent.tsx` (Config drawer) | Sampling interval, rediscover interval, Database Status, Data Splitting, Database Files, Cleanup, Shortcuts |

## 2. What did not exist (gaps)

- No drawing on Home, no faceplate art in `src`.
- No model → channel count map in the webview.
- No point-value poll while Home is visible.
- No `mini_type` → counts table (C++ has it in `global_define.h` and the `GetInputType` /
  `GetOutputType` functions).
- Tag columns / lamps / rockers had no binding hooks.
- DB/storage stats were on Home; SQLite status not in the Trend Log dialog.

## 3. C++ data sources (authoritative — issue #508 binding)

All references are `T3000_Building_Automation_System` `origin/master`:

### 3.1 Device type `mini_type`

- 400-byte `Str_Setting_Info` (packed `#pragma pack(1)`): **byte 19 = `mini_type`**,
  bytes 21–37 `pro_info` (`hw_rev` 21, `fw0_rev_main` 22, `fw0_rev_sub` 23 …),
  `max_var` 266, `max_in` 267, `max_out` 268 — `T3000/CM5/ud_str.h:903-991`.
- C++ uses it for private devices:
  `if (Bacnet_Private_Device(product_class_id) && mini_type != 0) bacnet_device_type = Device_Basic_Setting.reg.mini_type;`
  (`BacnetInput.cpp:1305-1306`, `BacnetOutput.cpp:1101-1102`, `BacnetSetting.cpp:361`).
  Otherwise the `PM_*` product id from `T3000/ProductModel.h` is used.
- Values = `PRODUCT_*` enum `T3000/global_define.h:1307-1345`:
  `0 CM5, 1 BIG_MINIPANEL (T3-BB), 2 SMALL (T3-LB), 3 TINY (T3-TB), 4 TINY_EX,
  5 MINIPANELARM (T3-BB), 6 MINIPANELARM_LB, 7 MINIPANELARM_TB, 8 MINIPANELARM_NB,
  9 T3_TSTAT10, 10 T3_BMS, 11 T3_OEM, 12 T3_TB_11I, 13 T3_FAN_MODULE, 14 T3_OEM_12I,
  15 T3_AIRLAB, 16-19 ESP…, 21 T3_ESP_LW, 22 T3_NG3, 26 T3_3IIC, 29 T3_RMC1232,
  30 T3_HUB, 31 T3_TSTAT11, 43 PID_T322AI, 44 T38AI8AO6DO, 46 PID_T3PT12,
  53 PID_T332AI, 95 PID_T36CTA`.
- Name table: `BacnetSetting.cpp:143-215` `Getminitypename` (adds `(Asix)` for 1–4).

### 3.2 Channel classification per port

`GetOutputType()` — `T3000/global_function.cpp:17073`, `GetInputType()` — `:17314`
(1-based port index). For `PM_MINIPANEL / PM_MINIPANEL_ARM / PM_ESP32_T3_SERIES` they switch
on `mini_type`:

| mini_type | Model | Inputs | DO | AO |
|---|---|---|---|---|
| 1, 5 | **T3-BB** | 1–32 | OUT 1–12 | OUT 13–24 |
| 2, 6 | T3-LB | 1–16 | 1–6 | 7–10 |
| 3 | T3-TB | 1–8 | 1–6 | 7–8 |
| 4, 7 | T3-TB | 1–8 | 1–8 | 9–14 |
| 8 | T3-Nano | (see switch) | — | — |
| 9, 31, 30 | TSTAT10 / TSTAT11 / Hub | 1–10 | 1–5 | 6–7 |
| 12 | T3-TB-11I | 1–11 | 1–6 | 7–11 |
| 11 / 14 | T3-OEM / OEM-12I | 1–12 / 1–14 | 1–5 | 6–9 |
| 13 | T3-FAN_MODULE | 12 (type ≤2 then virtual) | 1 | 2 |
| 19 / 29 | T3-ESP-RMC / RMC1232 | ≤18 / ≤37 (⚠) | 1–7 / 1–3 | — |
| 22 | T3-NG3 | 24 | 1–8 | 9–13 |
| 26 | T3-3IIC | 10 | — | 1–3 |
| 21 | T3-ESP-LW | 0 | — | 1–6 |
| 44 | T38AI8AO6DO | 1–8 | 1–6 | 7–14 |
| 43 / 53 | PID_T322AI / T332AI | 22 / 32 | 0 | 0 |
| 0 | CM5 | 10 analog + 8 digital | 10 | 0 |

Constants (`global_define.h:1357-1440`): `BIG_MINIPANEL_IN_A 32`, `BIG_MINIPANEL_OUT_D/A 12/12`,
`SMALL 16 / 6 / 4`, `TINY_IN_A 11`, `TINY_OUT 6/2`, `TINYEX 8 / 8 / 6`, `TB_11I 11 / 6 / 5`,
`CM5 10+8 / 10 / 0`, `FAN 12 / 0 / 1`, `RMC 18 / 7 / 0`, `RMC1232 32 / 4 / 0`,
`NG3 24 / 8 / 5`, `T3_3IIC 10 / 0 / 3`, `T3_ESP_LW 0 / 0 / 6`, `T38AI8AO6DO 6 / 8`,
`PWM_TRANSDUCER 0 / 6`, `T332AI 0/0`, `T322AI 0/0`.
`BAC_INPUT_ITEM_COUNT = BAC_OUTPUT_ITEM_COUNT = 64` (`global_define.h:441-442`).

### 3.3 Output-page special counts

`BacnetOutput.cpp:419-540` (`Fresh_Output_List`):
`digital_special_output_count` / `analog_special_output_count` per `bacnet_device_type`,
`OUTPUT_LIMITE_ITEM_COUNT` = 64 for minipanel types, `D + A` for T38AI8AO6DO (14),
T322AI (0), T332AI (0), PWM_TRANSDUCER (6); 3 for STM32 sensors, 8 T3_LC, 2 T36CTA.
`BacnetOutput.cpp:1657` — row `< digital_special_output_count` disables analog range.

### 3.4 Input-page limit

`BacnetInput.cpp:731-812`: `INPUT_LIMITE_ITEM_COUNT` default 64 for minipanel; overrides
`T38AI8AO6DO 8, T322AI 22, T332AI 32, PWM_TRANSDUCER 6, T3PT12 12, T3_LC 8, T36CTA 24,
STM32 sensors 3, MULTI_SENSOR 15, TSTAT_AQ/AIRLAB_ESP32 32`.
`Reload_Unit_Type()` (`:139-320`) marks analog/digital-only ranges per row.

### 3.5 ESP32 dynamic counts

`if (g_selected_product_id == PM_ESP32_T3_SERIES && fw_main*10 + fw_sub >= 637
/* ESP32_IO_COUNT_REDEFINE_VERSION, global_define.h:3059 */)`
→ limits = `max_in` / `max_out` from settings (`BacnetInput.cpp:803-808`,
`BacnetOutput.cpp:541-545`, vector rebuild `ReInital_Someof_Point` `global_function.cpp:17731`).

### 3.6 Message actions (webview ↔ C++)

- Settings: FFI Action **17** (`GET_WEBVIEW_LIST`), `entryType 98` (`READ_SETTING_COMMAND`)
  → `data.device_data[0] = { type:"SETTING", index:0, id:"SETTING1", All:[400] }`
  (`BacnetWebView.cpp:2564-2611`). Webview helper: `T3Transport.getDeviceSettings`
  (`src/lib/t3-transport/core/T3Transport.ts`), endpoint `POST /api/t3000/ffi/call`.
- Points: Action 17 entryType `1` = INPUT (`BacnetWebView.cpp:1694`), `0` = OUTPUT (`:1787`),
  `2` = VARIABLE → rows `{ id:"OUT1..64"/"IN1..64", index, description, label, value,
  auto_manual, digital_analog, range, control, low_voltage, high_voltage,
  hw_switch_status, decom … }`.
- Also: `GetDeviceBasicSettings(panel_id,…)` export returns JSON with `"mini_type"`
  (`BacnetWebView_Exports.cpp:~282`); Rust `GET /api/t3_device/devices/:serial/settings/hardware`
  reads `HARDWARE_INFO.Mini_Type` (`settings_routes.rs:425`).

### 3.7 Discrepancies noticed in C++ (confirm before relying on them)

- `TINY_MINIPANEL`: `GetInputType` ≤ 8, `TINY_MINIPANEL_IN_A` = 11.
- `T3_RMC1232`: `GetInputType` ≤ 37 vs `RMC1232_IN_A` = 32; `GetOutputType` ≤ 3 vs `OUT_D` = 4.
- `T3_ESP_RMC / T3_RMC1232 / T3_BMS / T3_NG3` output block leaves `OUTPUT_LIMITE_ITEM_COUNT` = 64.

## 4. Webview `mini_type` name maps (inconsistent)

`settingsRefreshApi.ts`:
- `parseSettingsData`: masks `raw & 0x3F`, names 0 `T3-8O`, 1 `T3-32I`, 2 `T3-8I13O`, 4 `T3-BBA`,
  5 `T3-BB`, 6 `T3-TB`, 7 `T3-LC`, 8 `T3-LB` …
- `getMiniTypeName`: 0 `CM5`, 1 `T3-BB`, 2 `T3-LB`, … missing 30 HUB, 31 TSTAT11, 29 RMC1232,
  10 BMS …

Neither matches the C++ `PRODUCT_*` enum / `Getminitypename`. Binding must use the C++ enum
directly (no bit masking).

## 5. Gap vs requirement

| Requirement | Gap / work |
|---|---|
| R1 faceplate for the device | Native DOM/CSS faceplate implemented (layout) |
| R2 generic fallback | Placeholder card; design open (D16) |
| R3 lamps bound to points | Needs model detection + point poll + state mapper (`04-binding-design.md`) |
| R4 lamp colour/blink | Spec open (D6) |
| R5 rocker click write + read-only | Needs shared `writeOutputPoint` + read-only rule (D7, D8) |
| R6 tag columns labels | Needs label binding (D10) |
| R7 audit | Open (D9) |
| R8 all devices real + virtual | Virtual devices flag open (D13) |
| R9 Home informative | Done: Virtual Device hero + Trend Dashboard split |
| R10 SQLite → trend dialog | Done: Database & Storage in Trend Log dialog |
| R11 title on drawing | Open (D11) |
| R12 artwork/ids | Resolved: native DOM drawing with `data-*` hooks; canonical art still open (D18) |

## 6. Decision log (D1–D19)

| # | Question | Status |
|---|---|---|
| D1 | What is "Home" / "device view" | Answered: Home = Virtual Device hero; ops/trend = Trend Dashboard |
| D2 | Which device is shown | Answered: selectedDevice → first online → first device |
| D3 | How model is detected | Designed: `mini_type` (settings byte 19) + `productClassId` fallback |
| D4 | Channel → point index map | Answered/confirmed: UI1..n=IN1..n, DO1..n=OUT1..n, AO1..n=OUT(do+1).. |
| D5 | What feeds each lamp | **Open** |
| D6 | Lamp colour / blink | **Open** |
| D7 | Rocker semantics | **Open** |
| D8 | "Read-only / locked" | **Open** |
| D9 | Audit | **Open** |
| D10 | Tag column label source | **Open** |
| D11 | Label on the drawing | **Open** |
| D12 | SQLite → trend dialog | Done |
| D13 | Virtual devices | **Open** |
| D14 | "2× panel height" | Resolved by native drawing scale (820 hero / 900 default) |
| D15 | Poll interval | **Open** (proposal 5–10 s while mounted) |
| D16 | Generic faceplate | **Open** |
| D17 | Per-channel ids in art | Resolved: native DOM/data-attributes |
| D18 | Canonical artwork / website check | **Open** |
| D19 | AO control in v1 | **Open** |
