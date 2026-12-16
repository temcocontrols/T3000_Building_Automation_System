# 06 — Test Plan

## 1. Acceptance criteria

- A user who knows the hardware reads "DO3 is on, COM1 is receiving" from Home without
  opening Outputs or Variables.
- Every channel on the drawing is labelled and lines up with its terminal.
- Clicking a rocker writes the output point through the same path as an Outputs edit and
  the state persists through the device poll.
- A change from another client or from the device keypad appears within the poll interval.

## 2. Binding test cases

| ID | Case | Expected |
|---|---|---|
| B1 | Select T3-BB (`mini_type` 1 / 5) | model T3-BB, 32 UI / 12 DO / 12 AO; drawing at design height 1900 |
| B2 | Select T3-LB (2 / 6) | 16 UI / 6 DO / 4 AO |
| B3 | Unresolved device type | error bar `Device type not loaded` with the reason; no drawing |
| B4 | Settings read fails (timeout) on an ESP32 T3 (`class 88`, name `T3Controller`) | error bar with `settings read failed: <error>`; DB values stay in the side panels |
| B5 | UI point changes on device | UI lamp updates within the 10 s poll |
| B6 | DO3 value 1 / 0 | DO3 lamp on / off; rocker knob right / left |
| B7 | AO1..AO12 | AO rows bind OUT13..OUT24 |
| B8 | Tag column | shows `fullLabel` → `label` → channel id |
| B9 | Rocker click | `PUT /outputs/{sn}/{index}` (Action 16 + DB), then `/db` with × 1000 |
| B10 | Device offline | canvas dimmed, last values kept, timestamp shown |
| B11 | Switch device | in-flight responses discarded; new device state shown |
| B12 | Counts vs settings `max_in` / `max_out` | counts from the constants tables; `max_in` / `max_out` ignored (T3-Nano SN 444 `max_in 80 / max_out 70` → 0 UI / 0 DO / 0 AO; T3-TSTAT11-ESP `mini_type 29` → 32 / 4 / 0) |
| B13 | Virtual device `(VD)` | same path as a real device |
| B14 | COM traffic on COM1 / COM2 | TX / RX lamp lights for one poll interval (30 s) after the counter rises; tooltip shows RX/TX/err/timeout/collision |
| B15 | Device that does not report the MISC health block | COM lamps dark; tooltip `traffic counters not reported by this device`; retried every 60 s |
| B16 | ETH1 | TX / RX lamps lit while the device is online, dark offline |
| B17 | Fault status on an input / output | lamp red with 1 s blink; ERR LED on the footer lit; tooltip `fault: Open` / `Shorted` / `Alarm` |
| B18 | Poll range | Action 17 payload shows IN 0..inCount-1 and OUT 0..doCount+aoCount-1 (T3-BB: 0..31 / 0..23) |
| B19 | Brand area | unit label (`T3-BB`), not `T3000`; long labels shrink |
| B20 | DO write payload | digital output write carries `control` 1 (ON) / 0 (OFF) with `value` 1 / 0; device read after the write returns `value 1000 / control 1` (ON) or `value 0 / control 0` (OFF) and the faceplate keeps the state through the poll |
| B21 | Model with 0 channels (T3-Nano, `mini_type 8`) | info bar `<model> has no input or output channels` with meta `… · 0 UI / 0 DO / 0 AO`; no drawing |
| B22 | Faceplate height | T3-BB 1900 design px; TSTAT11 (10 / 5 / 2) 998 design px; bottom block (LCD, ports, brand, LEDs) moves up by the unused rows |
| B23 | Outputs page value edit | Action 16 carries `control` matching the new value; DB row holds the × 1000 value; device value follows |

## 3. Home interaction test cases

| ID | Case | Expected |
|---|---|---|
| U1 | Hover a UI / DO / AO row or a TAG cell | pointer cursor, row highlight, label brightens |
| U2 | Click any channel row or its TAG cell | row stays highlighted; channel info card opens below the Binding card |
| U3 | Info card for UI1 | header `UI1` + kind label + ✕; rows Name, Point, Value (`1.00 · raw 1000`), Signal, Lamp, Mode, Write, Row |
| U4 | Info card for a channel without a point row | `Write: read-only — No point data for this channel`; `Row: no point row cached for this channel` |
| U5 | Click a DO rocker | output toggles and the DO's info card opens |
| U6 | Close (✕) the info card | card closes; highlight clears |
| U7 | Switch device with an info card open | card resets; selection works on the new device |
| U8 | Info card style | white body, `#edebe9` border, `#f5f5f5` header, dark title |
| U9 | DO rocker positions | two positions only: knob left grey = OFF, knob right green = ON; Auto/Manual/MAN-ON/MAN-OFF in tooltip and info card |
| U10 | DO rocker after click | value ON → knob right; value OFF → knob left |
| U11 | Tag strip alignment | left strip = one cell per UI row, right strip = DO then AO, one cell per output row; cell height = row pitch (41 px at gap 11) |
| U12 | Lower block position (T3-BB) | LCD top 1530, `BACNET / MODBUS` 1754, ports 1396; brand / model / channel lines and PWR/RUN/ERR at x 122; nothing overlaps |
| U13 | Non-T3-BB model (TSTAT11) | tag strips 10 and 7 cells, aligned with their rows; bottom block shifted up 902 px (LCD top 628) |
| U14 | Model with more than 32 inputs | row gap tightens; tag cell height follows the reduced pitch |
| U15 | Rocker write blocked (offline / DB read-only) | no write; status bar shows the read-only reason; info card shows `read-only — …` |
| U16 | Unresolved type notice | red bar, `ErrorCircleRegular`, title `Device type not loaded`, text + reason line; tooltip shows the full resolution detail; pushing Refresh re-reads and clears it when a model resolves |
| U17 | No-channel notice | blue bar, `InfoRegular`, title `<model> has no input or output channels`, meta on the right |
| U18 | Faceplate height with few rows | TSTAT11 plate 557 px for a 604 px panel column (was 1080 px) |
| U19 | Status bar mismatch error | `The serial number does not match the panel. T3000 hasn't loaded this device yet.` with a `How to refresh` link; drawer opens with the T3000 steps, `Try refresh again` triggers the page refresh; drawer closes when the message is replaced |

## 4. Regression

- Inputs / Outputs / Variables pages unchanged (Outputs value edit follows B23).
- Settings page still reads the 400-byte block and shows hardware info.
- Trend Logs page layout independent of the faceplate components.

## 5. Automated checks

`test/vitest/__tests__/T3000/faceplate.test.ts` covers the pure logic behind B1–B4, B6, B7,
B12, B14, B15, B17 (model resolution, constants counts, channel map, row → channel state,
fault decode, mode/rocker rules, value/mode formatting, MISC health block parsing).

```
npx vitest run test/vitest/__tests__/T3000/faceplate.test.ts
```

Drawing, notice bars, poll, writes and the status bar drawer (U1–U19, B5, B8–B11, B13,
B16, B18–B23) are verified against a live device.
