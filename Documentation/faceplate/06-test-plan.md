# 06 — Test Plan

## 1. Acceptance criteria (from issue #508)

- [ ] Someone who knows the hardware can read "DO3 is on, COM1 is receiving" straight off
      Home without opening Outputs or Variables.
- [ ] Every channel on the picture is labelled and lines up with its terminal; no channel
      of the 56 is missing or unlabelled.
- [ ] Clicking a rocker writes the output point and is audited the same way as an Outputs edit.
- [ ] A change from another client, or from the keypad, is reflected here within the normal
      poll interval.

## 2. Manual checks — implemented UI (layout / IA phase)

### 2.1 Home (`#/t3000/dashboard`)

- [ ] Virtual Device hero shows the T3-BB faceplate (canvas 1040×1900 scaled to 820 px height).
- [ ] Device selector lists devices; selecting another device updates the faceplate.
- [ ] Selecting a device in the left device tree updates the hero faceplate.
- [ ] Online/Offline pill matches the device status; offline device dims the drawing.
- [ ] Hero identity shows name, model chip, SN, panel, protocol, IP.
- [ ] Tiles: Alarms live; Channels `32 UI / 12 DO · 12 AO` for T3-BB; Outputs ON and
      Last update show `—` (binding pending).
- [ ] Quick links navigate to Inputs / Outputs / Variables / Alarms / Trend Logs / Settings.
- [ ] Hero `Trend Dashboard →` opens `/t3000/trend-dashboard`.
- [ ] Attention chip appears only when a condition is true (mode restart pending, shared DB
      disconnected, writes blocked, sampling paused) and links to Trend Dashboard.
- [ ] No device list is shown on Home (device tree only).
- [ ] Non-T3-BB model shows the fallback card.

### 2.2 Trend Dashboard (`#/t3000/trend-dashboard`)

- [ ] Page header `Trend Dashboard`, Refresh + `DB Config →` (opens `#/t3000/database/config`).
- [ ] Mode banner shown and mode switch works as before.
- [ ] Trend & Storage Overview cards: Shared DB / Background Sync (per mode), Last Sync / Last Poll,
      Records Today, DB Size (folder path tooltip).
- [ ] Trend Logs — Last 24 Hours chart renders; Refresh, Storage ⚙, Verify Data, View All,
      Trend Policy links work.
- [ ] Storage ⚙ opens the Trend Log dialog (`#/t3000/trends/chart?mode=full&config=1`).
- [ ] Local Database Health / Sync & Database Health widget: role, backend, SQLite/center DB,
      sync interval edit, Test, Activity Log, Last Sync, Devices Today, Records Today,
      **Trend Storage →** link (opens dialog).
- [ ] Monitoring shows activity + ok/failed/total chips; Refresh works.
- [ ] Network Topology visible only in server/client mode; hidden in standalone.
- [ ] Global toolbar Refresh Data refreshes the page (no full reload).

### 2.3 Trend Log dialog (Config drawer)

- [ ] Auto-opens with `?mode=full&config=1`.
- [ ] Database & Storage card shows Backend, Center DB, DB Size, Records Today
      (in/out/var), DB Folder.
- [ ] Sync Status card shows Last Sync, Devices Today, Sync Interval.
- [ ] Sampling / Rediscover / Splitting / Database Files / Cleanup / Shortcuts still work;
      Save Changes persists.

### 2.4 Regression

- [ ] Inputs / Outputs / Variables pages unchanged.
- [ ] Settings page still reads the 400-byte block and shows hardware info.
- [ ] Trend Logs full page (`/t3000/trendlogs`) unchanged.

## 3. Test cases for binding (after `04-binding-design.md` is coded)

| ID | Case | Expected |
|---|---|---|
| B1 | Select T3-BB (mini_type 1/5) | model T3-BB, counts 32 UI / 12 DO / 12 AO; faceplate drawn |
| B2 | Select T3-LB (2/6) | 16 UI / 6 DO / 4 AO (generic layout until art) |
| B3 | Select unknown model | Generic faceplate with its counts |
| B4 | mini_type read fails (FFI timeout) | fallback productClassId; notice shown; DB values still shown |
| B5 | UI point changes on device | UI lamp updates within poll interval |
| B6 | DO3 value 1 / 0 | DO3 lamp on / off; rocker reflects manual/hand state |
| B7 | AO1..AO12 | AO lamps/values follow OUT13..OUT24 |
| B8 | Tag column | shows fullLabel → label → channel id |
| B9 | Rocker click | writes OUTn via FFI Action 16 + DB PUT (same as Outputs page) |
| B10 | Device offline | canvas dimmed, last values kept, timestamp |
| B11 | Switch device | in-flight requests cancelled, new device state shown |
| B12 | ESP32 T3 fw >= 6.37 | counts from max_in/max_out |
| B13 | Virtual device `(VD)` | faceplate shown per D13 decision |
| B14 | COM traffic on COM1 / COM2 | TX / RX lamp lights for one poll interval (30 s) after the counter rises; tooltip shows RX/TX/err/timeout/collision |
| B15 | Device that does not report the MISC health block | COM lamps dark; tooltip "traffic counters not reported by this device"; retried every 60 s |
| B16 | ETH1 | TX/RX lamps lit while the device is online (link), dark offline |
| B17 | Fault status on an input / output | lamp red with the 1 s blink; ERR LED on the footer lit |
| B18 | Poll range | Action 17 logs show IN 0..31 and OUT 0..23 on a T3-BB (not 0..127 / 0..63) |
| B19 | Brand area | shows the unit label (e.g. `T3-BB`), not `T3000`; long labels shrink instead of overflowing |
