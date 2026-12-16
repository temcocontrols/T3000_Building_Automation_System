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

- [ ] Virtual Device hero shows the T3-BB faceplate (built on the 1040×1900 design grid).
- [ ] Device picker (icon beside the device name) lists devices; selecting another device updates the faceplate.
- [ ] Selecting a device in the left device tree updates the hero faceplate.
- [ ] Online/Offline pill matches the device status; offline device dims the drawing.
- [ ] Hero identity shows name, model chip, SN, panel, protocol, IP; refresh button re-reads the device.
- [ ] Device state card: Alarms live; Channels `32 UI / 12 DO · 12 AO` for T3-BB; Outputs ON and
      Inputs lit counts match the lamps.
- [ ] Attention chip appears only when a condition is true (mode restart pending, shared DB
      disconnected, writes blocked, sampling paused).
- [ ] No device list is shown on Home (device tree only).
- [ ] Non-T3-BB model draws the same default layout with its own channel counts; an unresolved
      device shows the `Unresolved` chip and the default T3-BB counts.
- [ ] Faceplate panel splitter drags and the width is remembered after a reload.

### 2.2 Regression

- [ ] Inputs / Outputs / Variables pages unchanged.
- [ ] Settings page still reads the 400-byte block and shows hardware info.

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

## 4. Test cases for the Home faceplate interaction (latest UI pass)

| ID | Case | Expected |
|---|---|---|
| U1 | Hover over a UI / DO / AO row or a TAG cell | pointer cursor; row gets a hover highlight; label brightens |
| U2 | Click UI1 (or any UI / DO / AO row, or its TAG cell) | row stays highlighted (blue outline / blue tag cell); a **channel info card** opens in the right panel directly below the Binding card |
| U3 | Info card content for UI1 | header `UI1` + `Universal input` + ✕; rows Name, Point (`input row 0 · UI1 · IN1`), Value (`1.00 · raw 1000`), Signal, Lamp, Mode, Write, Row (all non-empty point fields) |
| U4 | Info card for a DO with no point row | `Write: read-only — No point data for this channel`; `Row: no point row cached for this channel` |
| U5 | Click a DO rocker | output toggles (same write as the Outputs page) **and** that DO’s info card opens |
| U6 | Info card close (✕) | card closes; row highlight clears |
| U7 | Switch device with an info card open | card resets; selecting a channel on the new device works the same |
| U8 | Info card style | same card style as Binding / Device state (white body, `#edebe9` border, `#f5f5f5` header, dark title) — no blue tint |
| U9 | DO rocker positions | only two positions: knob left (grey) = OFF, knob right (green) = ON. Auto / Manual / MAN-ON / MAN-OFF are in the tooltip and info card, not a knob position |
| U10 | DO rocker after click (manual write) | value ON → knob right; value OFF → knob left; no middle position and no dark-red knob |
| U11 | Tag strip alignment | left TAG strip = UI1…UI32 (one cell per input row, cell = row pitch 41 px); right TAG strip = DO1…DO12 then AO1…AO12 (one cell per output row); every tag sits level with its row |
| U12 | Lower block position | LCD + keypad, `BACNET / MODBUS` and the ports panel sit **below** the input tag strip (LCD top 1530, BACNET 1754, ports 1396); brand / model / channel lines and PWR/RUN/ERR LEDs are on the left at x 122 with the 46 px brand font — nothing overlaps |
| U13 | Non-T3-BB model (e.g. TSTAT11, 10 UI / 5 DO / 2 AO) | tag strips shrink to 10 and 7 cells and still line up with their rows; LCD/ports stay below them |
| U14 | Model with more than 32 inputs (e.g. T3-RMC-1232, 37 UI) | rows tighten (gap < 11 px) and the tag cells shrink by the same pitch so they still align |
| U15 | Rocker write failure (device offline / DB read-only) | no write; status bar shows the read-only reason; clicking the row still opens the info card (card shows `read-only — …`) |

## 5. Automated checks (vitest)

`test/vitest/__tests__/T3000/faceplate.test.ts` covers the pure logic behind B1–B4, B6, B7, B12,
B14, B15, B17 (device model resolution, channel map, row → channel state, packed fault decode,
mode/rocker rules, value/mode formatting, MISC health block parsing). Run:

```
npx vitest run test/vitest/__tests__/T3000/faceplate.test.ts
```

Everything that needs the live drawing (U1–U15, B5, B8–B11, B13, B16, B18, B19) stays manual —
see §3 and §4.
