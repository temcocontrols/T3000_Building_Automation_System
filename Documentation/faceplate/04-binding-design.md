# 04 — Binding Design

Device type → channel map → point values → faceplate.

## 1. Flow

```
Device tree click ──► useDeviceTreeStore.selectNode / selectDevice
                          │ selectedDevice
                          ▼
                   DeviceHero  ──► useDeviceFaceplate(device, { online, writesBlocked })
                                        │
                                        ├─ useDeviceModel(device)
                                        │    1  TYPE    FFI Action 17 / entryType 98
                                        │               (READ_SETTING_COMMAND)
                                        │               All[400] → miniType = All[19],
                                        │               fwMain = All[22], fwSub = All[23]
                                        │               cache Map<serial, DeviceTypeInfo> (5 min)
                                        │    2  MODEL   matchDeviceModel(miniType, productClassId, names)
                                        │               mini_type → product_class → name pattern
                                        │               counts from the *_IN_A / *_OUT_D / *_OUT_A tables
                                        │
                                        ├─ buildChannelMap(model)
                                        │
                                        ├─ useDevicePoints(device, { inputEndIndex, outputEndIndex })
                                        │    a) GET input-points / output-points (DB paint)
                                        │    b) PanelDataRefreshService.refreshFromDevice
                                        │       input + output → FFI Action 17 → DB
                                        │    c) re-read the DB rows
                                        │    d) 10 s poll while mounted + online
                                        │
                                        ├─ toChannelStates(channels, inputs, outputs, options)
                                        ├─ useDevicePortActivity(device)
                                        │
                                        └─ { model, channels, states, diagnostics, … }
                                              │
                                              ▼
                   FaceplateHost → DeviceFaceplate (drawing)
                   DeviceHero   → state card, Binding card, channel info card
```

## 2. Device type read

```
POST /api/t3000/ffi/call
{ action: 17,            // GET_WEBVIEW_LIST
  panelId, serialNumber,
  entryType: 98,         // READ_SETTING_COMMAND
  entryIndexStart: 0, entryIndexEnd: 0, objectinstance }
← data.device_data[0] = { pid, type:"SETTING", index:0, id:"SETTING1", All:[400] }
```

- `All[19]` = `mini_type`, `All[22]` / `All[23]` = fw main / sub, `All[400]` block
  (`Str_Setting_Info`).
- Helper: `T3Transport.getDeviceSettings(serial, { panelId, objectInstance })` in
  `shared/services/deviceTypeApi.ts`; throws when the block is shorter than 400 bytes.
- One read per device; result cached 5 min (`getCachedDeviceTypeInfo`,
  `clearDeviceTypeCache`). Explicit Refresh clears and re-reads.
- `max_in` / `max_out` (bytes 267 / 268) are not read (`02-analysis.md §2.5`).

## 3. Model → counts

Resolution order (`matchDeviceModel`):

1. `MINI_TYPE_MODELS[mini_type]` — the C++ `PRODUCT_*` enum (`02-analysis.md §2.2`).
2. `PRODUCT_CLASS_MODELS[product_class_id]` — `PM_*` table.
3. `NAME_MODELS` — product-name patterns (`T3-BB`, `T3-LB`, `T3-TB-11I`, `T3-TB-EX`,
   `T3-TB`, `T3-TSTAT11`, `T3-TSTAT10`, `T3-HUB`, `T3-OEM-12`, `T3-OEM`, `T3-NG3`,
   `RMC-1232`, `T3-ESP-RMC`, `T3-ESP-LW`, `T3-3IIC`, `T3-FAN`, `T38AI8AO6DO`, `T322AI`,
   `T332AI`, `T36CTA`, `T3PT12`, `CM5`).
4. No match → `DEFAULT_FALLBACK_MODEL` (`isFallback: true`); the plate shows the error bar
   (`§12`).

Counts follow the device-type constants only. `GetInputType` / `GetOutputType` disagree
with the constants for mini_type 3, 13, 29 (`02-analysis.md §2.7`); the constants are used.

## 4. Channel map

```
UI{n} → { kind:'UI', pointType:'input',  index:n-1 }                 n = 1..inCount
DO{n} → { kind:'DO', pointType:'output', index:n-1 }                 n = 1..doCount
AO{n} → { kind:'AO', pointType:'output', index:doCount + (n-1) }     n = 1..aoCount
```

T3-BB: `UI1..UI32 → IN1..IN32`, `DO1..DO12 → OUT1..OUT12`,
`AO1..AO12 → OUT13..OUT24`. `describeChannelMap(model)` produces the diagnostics string
(`UI1..UI32 → IN1..IN32 · DO1..DO12 → OUT1..OUT12 · AO1..AO12 → OUT13..OUT24`).

## 5. Values and poll

1. DB paint: `GET /api/t3_device/devices/{sn}/input-points` and `/output-points`.
2. Live read: `PanelDataRefreshService.refreshFromDevice` for `input` and `output`
   (FFI Action 17, entryType 1 / 0) → C++ reads the device → saved to the DB.
   `RefreshOptions.endIndex` limits the range to the model's rows: input
   `0..inCount-1`, output `0..doCount+aoCount-1` (T3-BB: IN 0..31, OUT 0..23).
3. Re-read the DB rows after the refresh.
4. Poll every 10 s (`FACEPLATE_POLL_MS`) while mounted, online and not a sub-device.
   A failed device read backs off for 60 s (`DEVICE_FAIL_RETRY_MS`); an explicit Refresh
   bypasses the back-off.
5. Offline / sub-device: DB rows stay on screen, no device read.
6. Device switch: in-flight responses are discarded (`serialRef` check), state cleared and
   repainted for the new serial.

## 6. Channel state

`ChannelState` (`shared/services/faceplateBinding.ts`):

| Field | Source |
|---|---|
| `id`, `kind`, `pointType`, `index`, `pointNumber` | channel map |
| `label`, `fullLabel`, `shortLabel` | point row `fullLabel` / `label` (fallback: channel id) |
| `rawValue`, `value` | row `fValue`; `value = rawValue / 1000` |
| `units`, `digitalAnalog`, `rangeLabel` | row `units`, `digitalAnalog`, `rangeField` / `range` |
| `on` | UI digital: `raw >= 500`; UI analog: reading present and no fault; DO: `raw >= 500`; AO: `value > 0` |
| `alarm`, `faultText` | fault decode of `status` (`§6.1`) |
| `mode` | DO: `hwSwitchStatus` 0 → `off`, 2 → `hand`, 1 → `autoManual` 1 → value-driven `hand`/`off`, else `auto`; other kinds: `autoManual` 1 → `manual` |
| `writable`, `readOnlyReason` | DO and no read-only condition |
| `hasRow`, `row` | point row found by index |

Lamps: lit = green `#35c05a`; fault = red `#d13438` with 1 s blink (`.lampAlarm`).

### 6.1 Fault decode

- Input `status` (`decom`, `BacnetInput.cpp:1180-1200`): low nibble (`& 0x0f`) = fault —
  0 Normal, 1 Open, 2 Shorted; high nibble = jumper / signal type. Open/Shorted are
  ignored when `range` is 0 or `bac_Invalid_range(range)` (`> 30` and not 101–104).
  So 16 / 32 / 64 are normal, 65 is Open.
- Output `status`: 0 Normal, 1 Alarm (`BacnetOutput.cpp:1118`).

### 6.2 Value timing

- The DB row and Action 17 `value` are the firmware's internal value (× 1000).
- Action 16 multiplies `value * 1000` (`BacnetWebView.cpp` `UPDATE_WEBVIEW_LIST`).
- Displayed value = `raw / 1000`; writes send the engineering value.

## 7. Layout and geometry

One layout for every model: the T3-BB drawing with the model's row counts; the drawing
height follows the row count (`03-ui-design.md §2.2`).

- Left tag strip: one cell per UI row; right tag strip: one cell per output row (DO then
  AO). Cell height = row pitch (`ROW_HEIGHT + gap`).
- LCD, ports, brand/model/status block shift up with `--fp-shift`; chassis heights shrink
  by the same amount.

## 8. Writes

`toggleOutput(channelId)` (`useDeviceFaceplate.ts`) → `writeOutputPoint`
(`shared/services/outputWriteService.ts`):

1. `PUT /api/t3_device/outputs/{serial}/{index}` with
   `{ fullLabel, label, value, range, autoManual: 1, control, digitalAnalog, lowVoltage,
   highVoltage, pwmPeriod, calibrationSign, calibrationH, calibrationL }`.
   - `value` = 1 (ON) / 0 (OFF), engineering value.
   - `control` = 1 (ON) / 0 (OFF) for digital outputs (`digitalAnalog === 0`); analog outputs
     keep the row's `control`.
   - Backend `update_output_full` → FFI Action 16 → `WritePrivateData_Blocking(
     WRITEOUTPUT_T3000, index, index, …, &g_Output_data[panel][index])`, then DB save.
2. `PUT /api/t3_device/outputs/{serial}/{index}/db` with the same record and `value` × 1000
   so the DB row matches the firmware until the next poll.
3. Optimistic patch of the cached row: `fValue` 1000 / 0, `autoManual` 1, `control` 1 / 0.

`control` carries the on/off state the firmware applies to the output relay
(`Str_out_point.control`, 0 = off, 1 = on; T3000's own output page toggles it,
`BacnetOutput.cpp:1546-1556`). A write that sends the old `control` with a new `value`
leaves the output off on the next device read.

Read-only conditions: offline, sub-device (points managed by the parent), DB writes
blocked (`writesBlocked`), no point row. Reason shown in the rocker tooltip and the
channel info card.

The Outputs page value cell (`OutputsPage.tsx`) follows the same rules: Action 16 with a
matching `control`, DB copy stored × 1000.

## 9. Port activity (TX / RX lamps)

Source: the MISC health block — Action 17 / entryType 96 (`T3Transport.getDeviceMisc`),
400 bytes.

| Bytes | Field |
|---|---|
| 0–1 | `flag[0] = 0x55`, `flag[1] = 0xff` (block marker) |
| 146 | `flag1 = 0x55` (network health marker) |
| 147–158 | `com_rx[3]` uint32 LE (COM1..COM3) |
| 159–170 | `com_tx[3]` uint32 LE |
| 171–176 | `collision[3]` uint16 LE |
| 177–182 | `packet_error[3]` uint16 LE |
| 183–188 | `timeout[3]` uint16 LE |

- `Str_MISC` — `T3000/CM5/ud_str.h`; parsed in `global_function.cpp`.
- Counters are cumulative: the lamp lights when the counter rose since the previous read
  (30 s poll while mounted). 60 s back-off when the block is unavailable.
- `ETH1` TX/RX = network link (online / offline). `USB` has no counters.
- Markers are validated before use. The current C++ `READ_MISC` copies
  `g_Device_Basic_Setting[...].all[]` instead of the MISC block, so the markers fail and the
  lamps stay dark with the tooltip `traffic counters not reported by this device`.

## 10. Poll range

`RefreshOptions.endIndex` in `panelDataRefreshService.ts`:
input `0..inCount-1`, output `0..doCount+aoCount-1`. Sub-devices skip device reads.

## 11. Diagnostics (Home → state panel)

Binding card rows (`useDeviceFaceplate().diagnostics` → `DeviceHero`):

| Row | Content |
|---|---|
| Type | `mini_type 5 (T3-BB) · fw 69.2` when settings were read; else `settings failed · class 88 PM_ESP32_T3_SERIES · name "T3Controller"` |
| Model | `<model> · <n> UI / <n> DO / <n> AO`; unresolved → `unresolved → default T3-BB · 32 UI / 12 DO / 12 AO` |
| Map | `describeChannelMap(model)` |
| Points | `IN <rows> rows (<index range>) · OUT <rows> rows (<index range>) · matched <n>/<total>` |
| Why | resolution detail: `mini_type 5 (T3-BB) matched PRODUCT_* → T3-BB · counts from *_IN_A / *_OUT_D / *_OUT_A`; product-class and name rules; or the unresolved detail ending `→ no faceplate drawn` |
| Read | time, offline / reading / loading flags, read error |

Hover (`title`) evidence:

- Type: `productName`, `productClassId` (+ `PM_*` constant and family note),
  `nameShowOnTree`, `showLabelName`, settings target (`panel` / `object`) and result
  (`ok (400 bytes)` or the error), `mini_type`, `fw`.
- Model / Why: rule, detail, counts.
- Points: row counts, index ranges, matched channels; `—` = no reading / no point row.
- Read: last update, online / loading / reading flags, error text.

Settings read failure keeps the device-record model (when one matched) and reports
`error`; an unresolved type draws the notice bar (`§12`).

## 12. Notice bars

`DeviceFaceplate` shows a bar instead of the drawing when there is no model to draw
(`03-ui-design.md §2.3`):

- `model.isFallback` → error bar `Device type not loaded`; reason from the diagnostics:
  `settings read failed: <error>`, `mini_type X (<name>) is not in the PRODUCT_* table`, or
  `device settings not read`; tooltip = full resolution detail.
- Model resolved with `inCount + doCount + aoCount === 0` → info bar
  `<model> has no input or output channels` with meta
  `<model> · mini_type n · class n · 0 UI / 0 DO / 0 AO`.

## 13. Error surfacing

- Point refresh failures → `useDevicePoints` error → state card notice and status bar.
- `PanelDataRefreshService` appends ` T3000 hasn't loaded this device yet.` to the
  serial/panel mismatch error (`SERIAL_MISMATCH_HINT`, `isSerialMismatchMessage`).
- `StatusBar` shows a `How to refresh` link for that message; it opens a drawer with the
  steps to load the device in T3000, a `Try refresh again` action (`PAGE_REFRESH_EVENT`)
  and closes when the message is replaced.
- `DeviceHero` reports `binding.error` in the status bar once per message.
