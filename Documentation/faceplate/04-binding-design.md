# 04 — Binding Design (device type → channels → point values → faceplate)

Goal: when a device is clicked in the device tree, resolve its real hardware type and
channel counts from the device, load the point values, and drive the faceplate (lamps,
rockers, tag columns) accordingly. **Not coded yet.**

## 1. Flow overview

```
                       ┌──────────────────────────────────────────────┐
Device tree click ──►  │  useDeviceTreeStore.selectNode/selectDevice  │
                       └───────┬───────────────────────┬──────────────┘
                               │                       └─ auto sync if DB empty (existing)
                               ▼
                       ┌──────────────────────────────┐
                       │ DashboardPage                │
                       │ faceplateDevice = selected   │
                       └───────┬──────────────────────┘
                               │ <DeviceHero device online …/>
                               ▼
       ┌───────────────────────────────────────────────────────────────────┐
       │ useDeviceFaceplate(device)        ← NEW hook (state machine)       │
       │                                                                   │
       │ 1  TYPE      FFI Action 17 / entryType 98 (READ_SETTING_COMMAND)  │
       │              → data.device_data[0].All[400]                       │
       │              miniType = All[19]   fwMain/sub = All[22]/[23]       │
       │              maxIn = All[267]     maxOut = All[268]               │
       │              cache: Map<serial, DeviceTypeInfo>                   │
       │                                                                   │
       │ 2  MODEL     resolveModel(miniType, productClassId, fw, maxIn/Out) │
       │              → { modelId:'T3-BB', inA:32, inD:0, do:12, ao:12,     │
       │                  layoutId:'T3-BB' }                               │
       │                                                                   │
       │ 3  CHANNEL MAP   buildChannelMap(model)                           │
       │              UI1..UI32 → input  index  0..31                       │
       │              DO1..DO12 → output index  0..11                       │
       │              AO1..AO12 → output index 12..23                       │
       │                                                                   │
       │ 4  VALUES    a) GET /api/t3_device/devices/{sn}/input-points      │
       │                 GET /api/t3_device/devices/{sn}/output-points     │
       │              b) PanelDataRefreshService.refreshAllInputs(serial)  │
       │                 refreshAllOutputs(serial)                         │
       │                 → FFI Action 17 entryType 1 / 0 → C++ → DB       │
       │              c) map rows by index → ChannelState{}                │
       │                                                                   │
       │ 5  POLL      every N s while mounted; stop on unmount/switch      │
       └───────────────────────────┬───────────────────────────────────────┘
                                   ▼  { modelId, layoutId, channelMap, states }
       ┌───────────────────────────────────────────────────────────────────┐
       │ FaceplateHost                                                     │
       │   layout = FACEPLATES[layoutId]  ?? GenericFaceplate              │
       │   T3-BB → <DeviceFaceplate states={states}/>                      │
       │   other → <GenericFaceplate counts={model} states={states}/>      │
       └───────────────────────────────────────────────────────────────────┘
```

## 2. Step 1 — device type (`mini_type`)

```
POST /api/t3000/ffi/call
{ action: 17,      // GET_WEBVIEW_LIST
  panelId, serialNumber,
  entryType: 98,   // READ_SETTING_COMMAND
  entryIndexStart: 0, entryIndexEnd: 0, objectinstance }
← data.device_data[0] = { pid, type:"SETTING", index:0, id:"SETTING1", All:[400] }
```

Bytes (`Str_Setting_Info`, packed): `All[19]` = `mini_type`, `All[22]` / `All[23]` = firmware
main/sub, `All[267]` = `max_in`, `All[268]` = `max_out`.
Webview helper: `T3Transport.getDeviceSettings(serial, { panelId, objectInstance })`.

- Read once per device (cache in a store + on explicit Refresh). Serial read is slow —
  do not call per render.
- Fallback if FFI fails: `productClassId` (`PM_*`, `ProductModel.h`) + `productName` text;
  optional DB `HARDWARE_INFO.Mini_Type` (`GET /api/t3_device/devices/:serial/settings/hardware`).
- Use the C++ `PRODUCT_*` enum directly — do **not** use the existing
  `settingsRefreshApi` name maps / bit masking (see `02-analysis.md §4`).

## 3. Step 2 — model → counts + layout id

Mirror of the C++ tables (`02-analysis.md §3.2`), e.g.

| mini_type | Model | inA / inD | DO | AO | layoutId |
|---|---|---|---|---|---|
| 1, 5 | **T3-BB** | 32 / 0 | 12 | 12 | `T3-BB` |
| 2, 6 | T3-LB | 16 / 0 | 6 | 4 | `T3-LB` (future) |
| 3 | T3-TB | 8 / 0 | 6 | 2 | `T3-TB` (future) |
| 4, 7 | T3-TB | 8 / 0 | 8 | 6 | `T3-TB` (future) |
| 12 | T3-TB-11I | 11 / 0 | 6 | 5 | generic |
| 9, 31, 30 | TSTAT10/11/Hub | 10 / 0 | 5 | 2 | generic |
| 11 / 14 | T3-OEM / OEM-12I | 12 / 0, 14 / 0 | 5 | 4 | generic |
| 0 | CM5 | 10 / 8 | 10 | 0 | generic |
| … | … | … | … | … | generic |

Counts follow the runtime `GetInputType` / `GetOutputType` switch (`02-analysis.md §3.2`),
not the `*_IN_A` constants where the two disagree (mini_type 3: ≤8 vs `TINY_IN_A` 11;
RMC1232: 37 vs 32, outputs 3 vs 4 — see `02-analysis.md §3.7`).

ESP32 T3 series with firmware ≥ 637 (`PM_ESP32_T3_SERIES`, `fw_main*10+fw_sub >= 637`):
counts come from `max_in` / `max_out` (see open question Q3).

## 4. Step 3 — channel map (pure function)

```
UI{n} → { source:'input',  index:n-1 }            n = 1..(inA+inD)
DO{n} → { source:'output', index:n-1 }            n = 1..do
AO{n} → { source:'output', index:do + (n-1) }     n = 1..ao
```

T3-BB: `UI1..32 → IN1..IN32`, `DO1..12 → OUT1..OUT12`, `AO1..12 → OUT13..OUT24`.
Channels above a device's counts are not drawn; entries without a point row stay blank.

## 5. Step 4/5 — getting the values

1. **DB (fast, offline first paint)** — same endpoints the Inputs/Outputs pages use:
   - `GET /api/t3_device/devices/{sn}/input-points`
   - `GET /api/t3_device/devices/{sn}/output-points`
   Rows: `index`, `label`, `fullLabel`, `fValue`, `digitalAnalog`, `rangeField`, `control`,
   `units`, `status`, `autoManual`.
2. **Live from device** — `PanelDataRefreshService.refreshAllInputs(serial)` /
   `refreshAllOutputs(serial)` → FFI Action 17 entryType 1 / 0 (index 0..63) → C++ reads
   device → saved to DB. (Optimisation later: pass the device's count as `entryIndexEnd`.)
3. **Poll** while the faceplate is mounted (interval TBD, D15). Stop on unmount / device switch.
   Cancel in-flight work when the selected device changes.

## 6. Step 6 — channel state

```
ChannelState {
  id: 'UI3' | 'DO3' | 'AO1'
  label / fullLabel:  from point row (fallback: channel id)
  value:              fValue + units
  kind:               'AI' | 'DI' | 'DO' | 'AO'
  on:                 boolean                 // lamp state
  mode:               'auto' | 'manual' | 'hand' | 'off'   // autoManual / hw_switch_status
  alarm:              boolean                 // decom / status
  writable:           boolean
}
```

- **UI** lamp ← input state (rule TBD — D5)
- **DO** lamp ← `value` (>0 = on); rocker ← `auto_manual` / `hw_switch_status`
- **AO** ← value/range (0–10 V)
- **Tag columns** ← `fullLabel` / `label` (D10)
- Sub-title / heading ← the unit's own label (D11)

## 7. Step 7 — layout selection

```
resolveModel() → layoutId
     ├─ 'T3-BB' → <DeviceFaceplate states/>            (existing DOM/CSS drawing)
     └─ other / unknown → <GenericFaceplate counts states/>   (generic, model counts)
```

Registry: `FACEPLATES = { 'T3-BB': T3BBFaceplate /* , 'T3-LB': …, 'T3-TB': … */ }`.
DEVICE drawing hooks already present: `data-channel`, `data-lamp`, `data-rocker`, `data-tag-row`.

## 8. States, errors, writes

- `resolving type` → spinner "Reading device type…"
- unknown / unresolved model → fallback card ("device type could not be resolved")
- offline → dimmed canvas + timestamp (`.canvasOffline` already)
- FFI timeout → keep DB values + non-blocking notice
- rocker click → same write path as Outputs page (FFI Action 16 + `PUT`), read-only when not
  writable / offline (D7, D8)
- virtual devices `(VD)` → TBD (D13)

## 9. Proposed code units (when coding starts)

| Unit | Where (`T3000Webview`) |
|---|---|
| `useDeviceModel(serial)` — settings read + cache | `src/t3-react/shared/hooks/` |
| `deviceModel.ts` — `mini_type` → counts/layout (C++ mirror) | `src/t3-react/shared/services/` |
| `buildChannelMap(model)` / `toChannelStates(rows, map)` | `src/t3-react/shared/services/faceplateBinding.ts` |
| `useDevicePoints(serial, model)` — DB + refresh + poll | `src/t3-react/shared/hooks/` |
| `FACEPLATES` registry + `GenericFaceplate` | `src/t3-react/features/dashboard/components/` |
| wire into `DeviceHero` / `DeviceFaceplate` | existing files |

## 10. Open questions before coding

1. Settings read: cached FFI Action 17 / entryType 98 once per device, fallback
   `productClassId` / DB `HARDWARE_INFO` — OK?
2. Values: DB rows first, then `refreshAllInputs/Outputs`; poll interval?
3. ESP32 dynamic counts: how to split `max_out` into DO vs AO (`digital_analog` per point or
   `GetOutputType` rules)?
4. Lamp state rules (D5), colours/blink (D6).
5. Rocker write semantics + read-only/locked rule (D7, D8).
6. Generic faceplate layout (D16); canonical artwork (D18).

## 11. Implementation notes (as coded — Phase 3)

| Topic | Implementation |
|---|---|
| Value scaling | DB / Action 17 `value` is the firmware's internal value × 1000 (`BACnetWebView.cpp:1877`); Action 16 multiplies `value * 1000` (`:2697`), so writes send the engineering value. Display = raw / 1000. |
| Fault state | `decom` arrives as `status`. Input is packed (`BacnetInput.cpp:1177-1193`): low nibble = fault (0 Normal / 1 Open / 2 Shorted), high nibble = jumper / signal type — so 16 / 32 / 64 are normal, 65 is Open; Open/Shorted ignored while range is 0. Output: 0 Normal / 1 Alarm (`BacnetOutput.cpp:1118`). Fault → red blinking lamp + tooltip `fault: Open/Shorted/Alarm`. |
| Alarm count | `ALARMS` on the state card is the system-wide active-alarm count (`GET /alarms/active` returns `{total}` only) — labelled `· all panels`; `N alarm lamps (this device)` counts point faults of the selected device. |
| Rocker write | `PUT /api/t3_device/outputs/{sn}/{index}` (`update_output_full` = Action 16 + DB save) with `value` 1/0 and `autoManual: 1`, then a `/db` PUT with the × 1000 value so the row matches the firmware until the next poll. |
| Read-only | offline · sub-device (parent-managed) · shared-DB writes blocked · no point row. Reason is in the rocker tooltip. |
| Tag columns | 2 columns × ⌈channels / 2⌉ cells (28 + 28 on the T3-BB = 56), channel order UI → DO → AO, text `fullLabel → label → channel id`. |
| Poll | 10 s while mounted and online; skipped offline / sub-device, stopped on unmount and device switch. |
| ESP32 split | `doCount = min(model.doCount, max_out)`, `aoCount = max_out - doCount`. |
| Fallback model | product class id (`PM_*`) → product-name pattern; settings read failure keeps it and shows a notice. |
| One default layout | Every model draws the T3-BB faceplate; the model's counts set the number of UI / DO / AO rows and tag cells (row gap tightens above 32 UI / 24 out rows). |

## 12. Port activity (TX / RX lamps)

Source: the MISC health block — Action 17 / entryType 96 (`T3Transport.getDeviceMisc`), 400 bytes.

| Bytes | Field |
|---|---|
| 0–1 | `flag[0] = 0x55`, `flag[1] = 0xff` (block marker) |
| 146 | `flag1 = 0x55` (network health marker) |
| 147–158 | `com_rx[3]` uint32 LE (COM1..COM3) |
| 159–170 | `com_tx[3]` uint32 LE |
| 171–176 | `collision[3]` uint16 LE |
| 177–182 | `packet_error[3]` uint16 LE |
| 183–188 | `timeout[3]` uint16 LE |

- `Str_MISC` — `T3000/CM5/ud_str.h:1200-1222`; parsed in `global_function.cpp:5090-5150`.
- Counters are cumulative: the lamp lights when the counter rose since the previous read
  (read every 30 s while the faceplate is mounted).
- `ETH1` TX/RX lamps show the network link (online / offline). `USB` has no counters.
- Markers are validated before use. **Known firmware issue:** the Action 17 `READ_MISC`
  response copies `g_Device_Basic_Setting[...].all[]` instead of the MISC block
  (`BacnetWebView.cpp`), so the markers fail and the lamps stay dark with a
  "traffic counters not reported by this device" tooltip. Fixing the C++ copy lights the
  lamps without a webview change.

## 13. Poll range

The point poll reads only the model's own rows via `RefreshOptions.endIndex`:
`input 0..inCount-1`, `output 0..doCount+aoCount-1` (T3-BB: IN 0..31, OUT 0..23) instead
of the fixed 0..127 / 0..63 ranges.

## 14. Binding diagnostics (Home → right panel top)

The hero state panel shows a **Binding** block so the resolution can be checked by eye:

| Row | Content |
|---|---|
| Type | `mini_type 31 (TSTAT11) · fw 6.3 · max_in / max_out` when the settings block was read; otherwise `settings failed · class 88 PM_ESP32_T3_SERIES · name "T3Controller"` |
| Model | `TSTAT11 · 10 UI / 5 DO / 2 AO`; or `unresolved → default T3-BB · 32 UI / 12 DO / 12 AO` |
| Map | `UI1..UI10 → IN1..IN10 · DO1..DO5 → OUT1..OUT5 · AO1..AO2 → OUT6..OUT7` |
| Points | `IN 64 rows (0..63) · OUT 64 rows (0..63) · matched 17/17` |
| Why | the resolution detail: which rule matched, or what was read and why nothing matched → default T3-BB layout |
| Read | last update time, offline / reading / loading flags, read error |

**Resolution rules** (in order): `mini_type` from settings → `product_class_id` (`PM_*`) → product-name pattern → **default T3-BB counts** (`isFallback`).
When the type is unresolved the faceplate still draws the default T3-BB layout (32 UI / 12 DO / 12 AO)
and binds whatever rows exist; the chip reads `Unresolved` and the Channels tile says `default layout`.

**Hover (`title`) on each row** shows the raw evidence:
- Type: `productName`, `productClassId` (+ `PM_*` constant and family note), `nameShowOnTree`,
  `showLabelName`, the settings-read target (`panel` / `object`) and result, then
  `mini_type`, `fw`, `max_in` / `max_out` when read.
- Model / Why: the rule and its detail (`class 88 PM_ESP32_T3_SERIES (ESP32 T3 series — several
  sub-models...)`, `name "T3Controller" matched no pattern` …).
- Points: rows + index ranges + matched channels; `—` means no reading / no point row.
- Read: last update, online/loading/reading flags and the full error text.

Fields come from `useDeviceFaceplate().diagnostics` (`FaceplateDiagnostics`).
