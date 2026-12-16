# 02 — Analysis

## 1. Webview state before the feature

| Area | Where (`T3000Webview`) | State |
|---|---|---|
| Home (desktop) | `src/t3-react/features/dashboard/pages/DashboardPage.tsx` | Dashboard of DB/system cards: ModeBanner, System Overview KPIs, Network Topology, Sync & DB Health, Monitoring. No device drawing, no live point values |
| Home (mobile) | `src/t3-mobile/pages/HomePageMobile.tsx` | Hero temperature + tiles |
| Selected device | `src/t3-react/features/devices/store/deviceTreeStore.ts` | `selectedDevice` from the device tree, persisted in `localStorage` `t3.lastSelectedDevice` |
| Device record | `GET /api/t3_device/devices` → `DeviceInfo` | `serialNumber, panelId, objectInstance, productName, productClassId (PM_*), productId, ipAddress, protocol, isOnline, nameShowOnTree, showLabelName …` |
| Model type | settings 400-byte block (FFI Action 17 / entryType 98) | `mini_type` at byte 19 — used by the Settings page only |
| Points | `GET /api/t3_device/devices/{sn}/input-points`, `/output-points` | 64 rows each (table capacity, not hardware count); rows carry `label`, `fullLabel`, `fValue`, `autoManual`, `digitalAnalog`, `rangeField`, `control`, `units`, `status` |
| Refresh from device | `src/t3-react/shared/services/panelDataRefreshService.ts` | `PanelDataRefreshService.refreshFromDevice` → FFI Action 17 → saves to DB; no continuous point poll |
| Output write | `features/outputs/pages/OutputsPage.tsx` | FFI Action 16 (`UPDATE_WEBVIEW_LIST`) through `PUT /api/t3_device/outputs/{sn}/{index}`; Auto/Manual and value via the same PUT |
| Audit / lock | — | No audit trail, no "locked panel" concept |

## 2. C++ data sources

All references are `T3000_Building_Automation_System` (`T3000/`).

### 2.1 Device type `mini_type`

- 400-byte `Str_Setting_Info`, packed (`T3000/CM5/ud_str.h`): **byte 19 = `mini_type`**,
  bytes 21–37 `pro_info` (`hw_rev` 21, `fw0_rev_main` 22, `fw0_rev_sub` 23 …),
  `max_var` 266, `max_in` 267, `max_out` 268.
- C++ uses it for private devices:
  `if (Bacnet_Private_Device(product_class_id) && mini_type != 0) bacnet_device_type = Device_Basic_Setting.reg.mini_type;`
  (`BacnetInput.cpp`, `BacnetOutput.cpp`, `BacnetSetting.cpp`). Otherwise the `PM_*`
  product id (`T3000/ProductModel.h`) is used.
- Values = `PRODUCT_*` enum `T3000/global_define.h`:
  `0 CM5, 1 BIG_MINIPANEL (T3-BB), 2 SMALL_MINIPANEL (T3-LB), 3 TINY_MINIPANEL (T3-TB),
  4 TINY_EX_MINIPANEL, 5 MINIPANELARM (T3-BB), 6 MINIPANELARM_LB, 7 MINIPANELARM_TB,
  8 MINIPANELARM_NB (T3-Nano), 9 T3_TSTAT10, 10 T3_BMS, 11 T3_OEM, 12 T3_TB_11I,
  13 T3_FAN_MODULE, 14 T3_OEM_12I, 15 T3_AIRLAB, 16-19 ESP…, 21 T3_ESP_LW, 22 T3_NG3,
  26 T3_3IIC, 29 T3_RMC1232, 30 T3_HUB, 31 T3_TSTAT11, 43 PID_T322AI, 44 T38AI8AO6DO,
  46 PID_T3PT12, 53 PID_T332AI, 95 PID_T36CTA`.
- Name table: `BacnetSetting.cpp` `Getminitypename` (adds `(Asix)` for 1–4).

### 2.2 Channel counts per device type

Counts are the `*_IN_A` / `*_IN_D` / `*_OUT_D` / `*_OUT_A` constants (`global_define.h`)
that `Reload_Unit_Type()` (`BacnetInput.cpp`) and `Fresh_Output_List()` (`BacnetOutput.cpp`)
read.

| mini_type | Model | UI | DO | AO | Source |
|---|---|---|---|---|---|
| 0 | CM5 | 18 | 10 | 0 | `CM5_MINIPANEL_IN_A 10 + _IN_D 8 / _OUT_D 10` |
| 1, 5 | T3-BB | 32 | 12 | 12 | `BIG_MINIPANEL_IN_A 32 / _OUT_D 12 / _OUT_A 12` |
| 2, 6 | T3-LB | 16 | 6 | 4 | `SMALL_MINIPANEL_IN_A 16 / _OUT_D 6 / _OUT_A 4` |
| 3 | T3-TB | 11 | 6 | 2 | `TINY_MINIPANEL_IN_A 11 / _OUT_D 6 / _OUT_A 2` |
| 4, 7 | T3-TB | 8 | 8 | 6 | `TINYEX_MINIPANEL_IN_A 8 / _OUT_D 8 / _OUT_A 6` |
| 8 | T3-Nano | 0 | 0 | 0 | `BACNET_ROUTER_IN_A/_IN_D = 0`; `init_product_list()` T3-Nano = 0 / 0 / 0 |
| 9, 30, 31 | TSTAT10 / Hub / TSTAT11 | 10 | 5 | 2 | 10 UI, 5 DO, 2 AO |
| 10 | T3-BMS | 0 | 0 | 0 | `T3_BMS_IN_A / _OUT_D / _OUT_A = 0` |
| 11 | T3-OEM | 12 | 5 | 4 | — |
| 12 | T3-TB-11I | 11 | 6 | 5 | `TB_11I_IN_A 11 / _OUT_D 6 / _OUT_A 5` |
| 13 | T3-FAN-MODULE | 12 | 0 | 1 | `FAN_MODULE_IN_A 12 / FAN_MOUDLE_OUT_D 0 / _OUT_A 1` |
| 14 | T3-OEM-12I | 14 | 5 | 4 | — |
| 15 | T3-AIRLAB | 32 | 0 | 0 | `Fresh_Input_List` `PM_AIRLAB_ESP32` → 32 inputs, no outputs |
| 19 | T3-RMC | 18 | 7 | 0 | `RMC_IN_A 18 / _OUT_D 7 / _OUT_A 0` |
| 21 | T3-ESP-LW | 0 | 0 | 6 | `T3_ESP_LW_IN_A 0 / _OUT_D 0 / _OUT_A 6` |
| 22 | T3-NG3 | 24 | 8 | 5 | `NG3_IN_A 24 / _OUT_D 8 / _OUT_A 5` |
| 26 | T3-3IIC | 10 | 0 | 3 | `T3_3IIC_IN_A 10 / _OUT_D 0 / _OUT_A 3` |
| 29 | T3-RMC-1232 | 32 | 4 | 0 | `RMC1232_IN_A 32 / _OUT_D 4 / _OUT_A 0` |
| 43 | T322AI | 22 | 0 | 0 | `T322AI_OUT_D/A = 0` |
| 44 | T38AI8AO6DO | 8 | 6 | 8 | `T38AI8AO6DO_OUT_D 6 / _OUT_A 8` |
| 46 | T3PT12 | 12 | 0 | 0 | — |
| 53 | T332AI | 32 | 0 | 0 | `T332AI_OUT_D/A = 0` |
| 95 | T36CTA | 24 | 2 | 0 | — |

`product_class_id` (`PM_*`) fallback for devices without a usable `mini_type`:
`50 PM_CM5` 18 / 10 / 0, `65 PM_AIRLAB_ESP32` 32 / 0 / 0, `43 PM_T322AI` 22 / 0 / 0,
`44 PM_T38AI8AO6DO` 8 / 6 / 8, `46 PM_T3PT12` 12 / 0 / 0, `53 PM_T332AI_ARM` 32 / 0 / 0,
`95 PM_T36CTA` 24 / 2 / 0.

Table capacity: `BAC_INPUT_ITEM_COUNT = BAC_OUTPUT_ITEM_COUNT = 64` (`global_define.h`).

### 2.3 Output-page special counts

`BacnetOutput.cpp` `Fresh_Output_List`: `digital_special_output_count` /
`analog_special_output_count` per `bacnet_device_type`, `OUTPUT_LIMITE_ITEM_COUNT` = 64 for
minipanel types, `D + A` for T38AI8AO6DO (14), T322AI (0), T332AI (0), PWM_TRANSDUCER (6);
3 for STM32 sensors, 8 T3_LC, 2 T36CTA. Row `< digital_special_output_count` disables the
analog range.

### 2.4 Input-page limit

`BacnetInput.cpp` `Reload_Unit_Type()`: `INPUT_LIMITE_ITEM_COUNT` default 64 for minipanel;
overrides T38AI8AO6DO 8, T322AI 22, T332AI 32, PWM_TRANSDUCER 6, T3PT12 12, T3_LC 8,
T36CTA 24, STM32 sensors 3, MULTI_SENSOR 15, TSTAT_AQ / AIRLAB_ESP32 32.

### 2.5 Settings `max_in` / `max_out`

Bytes 267 / 268 of the settings block (`unsigned char`). They are the user-editable ESP32
table sizes (`CBacnetIODefine` dialog, `PM_ESP32_T3_SERIES` only; a non-ESP32 write stores
64 / 64). `ReInital_Someof_Point()` (`global_function.cpp`) grows the point tables to
`max_in` / `max_out` only when the value is greater than 64 (`BAC_INPUT_ITEM_COUNT` /
`BAC_OUTPUT_ITEM_COUNT`).

They are not the hardware channel count and are not read by the faceplate. Live case: a
T3-Nano (SN 444, `mini_type 8`, `PM_ESP32_T3_SERIES`) reports `max_in 80 / max_out 70`
while the device type's constants and `init_product_list()` are 0 UI / 0 DO / 0 AO.

### 2.6 Message actions (webview ↔ C++)

- Settings: FFI Action **17** (`GET_WEBVIEW_LIST`), `entryType 98`
  (`READ_SETTING_COMMAND`) → `data.device_data[0] = { type:"SETTING", index:0,
  id:"SETTING1", All:[400] }`. Webview helper: `T3Transport.getDeviceSettings`
  (`src/lib/t3-transport/core/T3Transport.ts`), endpoint `POST /api/t3000/ffi/call`.
- Points: Action 17 entryType `1` = INPUT, `0` = OUTPUT, `2` = VARIABLE → rows
  `{ id:"OUT1..64"/"IN1..64", index, description, label, value, auto_manual, digital_analog,
  range, control, low_voltage, high_voltage, hw_switch_status, decom … }`.
- Output write: `PUT /api/t3_device/outputs/{sn}/{index}` (`update_output_full`,
  `api/src/t3_device/output_update_routes.rs`) → Action **16** (`UPDATE_WEBVIEW_LIST`,
  `entryType 0`) → `WritePrivateData_Blocking(WRITEOUTPUT_T3000, …)` → DB save.
  C++ `BacnetWebView.cpp` `UPDATE_WEBVIEW_LIST` / `BAC_OUT`: `value` is multiplied by 1000
  and written into `g_Output_data[panel][index]`; `control` is copied and written with the
  record (`Str_out_point.control`, 0 = off, 1 = on).
- MISC health block: Action 17 `entryType 96`, 400 bytes (`Str_MISC`).

### 2.7 `GetInputType` / `GetOutputType` disagreements

`GetInputType()` / `GetOutputType()` (`global_function.cpp`) return a wider port range than
the constants for three types:

| mini_type | `GetInputType` input range | Constants | Difference |
|---|---|---|---|
| 3 TINY_MINIPANEL | ≤ 8 | `TINY_MINIPANEL_IN_A` = 11 | 8 vs 11 |
| 13 T3_FAN_MODULE | ≤ 2 (+ virtual) | `FAN_MODULE_IN_A` = 12 | 2 vs 12 |
| 29 T3_RMC1232 | ≤ 37 inputs, ≤ 3 outputs | `RMC1232_IN_A` = 32, `_OUT_D` = 4 | 37/3 vs 32/4 |

The constants are what the device point sheets use, so the model tables follow the constants.

## 3. `mini_type` name table

`getMiniTypeDisplayName(miniType)` in `shared/services/deviceModel.ts` mirrors
`Getminitypename` (`BacnetSetting.cpp`): `(Asix)` suffix for 1–4, `Unknown (n)` otherwise.
The name tables in `settingsRefreshApi.ts` were replaced by this function; the raw
`PRODUCT_*` value is read directly from settings byte 19 (no bit masking).

## 4. Requirement → implementation

| Requirement | Implementation |
|---|---|
| R1 faceplate for the device | `DeviceFaceplate.tsx` + `.module.css` (native DOM/CSS) |
| R2 model resolution | `deviceTypeApi.ts`, `useDeviceModel.ts`, `deviceModel.ts` |
| R3 lamps / rockers / tags bound | `faceplateBinding.ts`, `useDevicePoints.ts`, `useDeviceFaceplate.ts` |
| R4 rocker write + read-only | `outputWriteService.ts`, `toggleOutput` in `useDeviceFaceplate.ts` |
| R5 tag labels | `DeviceFaceplate` tag columns (`fullLabel` → `label` → id) |
| R6 counts + drawing height | `deviceModel.ts` (constants tables, `faceplateGeometry`) |
| R7 real + virtual devices | same path, no `(VD)` special case |
| R8 unresolved / no channels | notice bar in `DeviceFaceplate` |
| R9 port lamps | `devicePortActivityApi.ts`, `useDevicePortActivity.ts` |
| R10 error surfacing | `DeviceHero` → `useStatusBarStore`; `StatusBar` How-to-refresh drawer |

## 5. Decisions

| # | Item | Resolution |
|---|---|---|
| D1 | What is "Home" | Home = Virtual Device hero (`/t3000/dashboard`) |
| D2 | Which device is shown | `selectedDevice` → first online → first device |
| D3 | Model detection | `mini_type` (settings byte 19) → `product_class_id` → product-name pattern |
| D4 | Channel → point index map | UI n → input n−1; DO n → output n−1; AO n → output doCount+n−1 |
| D5 | What feeds each lamp | UI digital: value ON (raw ≥ 500); UI analog: healthy reading; DO: value ON; AO: value > 0; fault `status` → red |
| D6 | Lamp colour / blink | green `#35c05a` lit; red `#d13438` alarm with 1 s blink; no theme colours |
| D7 | Rocker click | toggles the DO value and sets Auto/Manual = Manual (1); knob is two-position (left OFF / right ON) |
| D8 | Read-only / locked | offline · sub-device (parent-managed) · DB writes blocked · no point row |
| D9 | Audit | writes use the same `PUT /outputs/{sn}/{idx}` path as the Outputs page; no separate audit trail |
| D10 | Tag labels | `fullLabel` → `label` → channel id; left strip = one cell per UI row, right strip = one cell per output row |
| D11 | Label on the drawing | brand area = unit's own label (`productName` → tree label → model); footer `MODEL: …` |
| D13 | Virtual devices | same path as real devices |
| D14 | Plate height | design width 1040, design height by row count (`04-binding-design.md §7`) |
| D15 | Poll interval | points 10 s, port counters 30 s, while mounted and online; stopped on unmount / device switch |
| D16 | Generic faceplate | one layout for every model, rows from the model's counts |
| D17 | Per-channel hooks | DOM `data-channel`, `data-lamp`, `data-rocker`, `data-tag-row` |
| D18 | Artwork | native DOM/CSS drawing; artwork files are layout references |
| D19 | AO control | AO read-only; only DO rockers write |
| D20 | Port TX/RX source | ETH1 = link (online); COM1–3 = MISC health counters (`entryType 96`, bytes 147–188); USB = none |
