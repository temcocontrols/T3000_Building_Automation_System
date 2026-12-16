# 01 — Requirements

Source: issue [#508](https://github.com/temcocontrols/T3000_Building_Automation_System/issues/508)
"Home: draw the T3 controller faceplate, every channel labelled", plus the notes appended to
the issue.

## 1. Scope

Home (`/t3000/dashboard`) shows the device selected in the device tree as a faceplate
("virtual device") driven by that device's point data. Every channel on the drawing carries
its label, terminal and lamp.

| Block | Content |
|---|---|
| Left | UI1 – UI32 — terminal block + status lamp per input, numbered as the hardware |
| Right | DO1 – DO12 — two-position rocker + lamp per relay output; AO1 – AO12 below with the 0-10 V marking |
| Middle | two write-on tag columns (the user's channel labels), LCD and keypad |
| Ports | ETH1, COM1 (RS485 main), COM2 (RS485 sub), COM3 (RS232), USB — each with TX/RX lamps |
| Status | PWR, RUN, ERR |
| Style | house blue `#336699` |

Channel counts come from the device type's C++ constants (`02-analysis.md §3.2`). The
T3-BB sheet is 56 channels — 32 UI, 12 DO, 12 AO.

## 2. Functional requirements

| # | Requirement |
|---|---|
| R1 | Draw the faceplate for the device selected in the device tree. |
| R2 | Resolve the hardware model from the device settings (`mini_type`), falling back to the device record (`product_class_id`, product name). |
| R3 | Bind every lamp and rocker to its point row so a change made by another client shows on the next poll. Lamp colour and blink follow the hardware, not the theme. |
| R4 | A rocker click writes the same output point the Outputs page writes, and shows a read-only state when the point is not writable or the panel is locked. |
| R5 | Tag columns show the user's channel labels from the point rows. |
| R6 | Every model draws the same layout with its own channel counts; the drawing height follows the row count. |
| R7 | Works for every device in the list, real and virtual. |
| R8 | An unresolved device type, or a type with no channels, shows an explanatory bar instead of an empty drawing. |
| R9 | Port TX/RX lamps reflect the device's communication state. |
| R10 | Device read failures are surfaced in the status bar; the panel-mismatch error links to the steps that load the device in T3000. |

## 3. Acceptance criteria

- A user who knows the hardware reads "DO3 is on, COM1 is receiving" from Home without
  opening Outputs or Variables.
- Every channel on the drawing is labelled and lines up with its terminal.
- Clicking a rocker writes the output point through the same path as an Outputs edit and
  the state persists through the device poll.
- A change from another client or from the device keypad appears within the poll interval.

## 4. Layout reference artwork

| Asset | Content |
|---|---|
| `Documentation/T3BB-panel-artwork.md` + `Documentation/images/t3bb-panel-artwork/` | Screenshot, posterized PNG, SVG wrapper, trace and capture scripts |
| `T3-BB-faceplate-Rev1.svg` (T3Copilot requirement folder) | 1040×1900 vector reference of the terminal faceplate |

The faceplate is drawn natively in DOM/CSS (`03-ui-design.md`); the artwork is the layout
and colour reference.
