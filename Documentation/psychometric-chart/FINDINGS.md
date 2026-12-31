# T3000 Psychrometric Chart: current state, gaps, and test checklist

Prepared 2026-12-09 (Asia/Shanghai) for Maurice / CEO. Scope covers the ASHRAE HVAC process reference (OA / MA / RA / cooling curve), chart editing (add, subtract, move points, annotations, titles per mode and step), HVAC modes (free cooling, cooling, dehumidification, heating), equipment cues (damper, compressor, reversing valve, reheat/dehum), and a toggleable operating-history heatmap.

**Evidence used**
- Source: local T3000 tree on the box, `/workspace/jobpost/repos/T3000_Building_Automation_System/` (branch `master`, commit 4618827, 2026-09-01).
- Shipped exe: `T3000InstallShield/Psychrometry/WFA_psychometric_chart.exe` (DB version 7/18/2017), run on the box under Wine + Wine Mono. Its screenshots are labelled **LIVE**.
- Manual: `HelpDocs/Psychrometry/Psychro Manual/Psychrometric Manual.pdf` (Temco Nepal, 2017). Its screenshots are labelled **MANUAL**.
- Mock-ups of wanted features are labelled **MOCK-UP**. They are drawn on top of the live chart and are not app output.

**Limits of this review**
- Every MAURICE machine is offline.
- The CCTV PC (2227248f) is connected, but I found no T3000 or `WFA_psychometric_chart.exe` on its C: drive.
- So there is no native-Windows run. Nothing touched any controller, SoftEther, or BlueIris.

---

## 1. Where the psych chart lives in T3000

![T3000 menu path evidence](annotated/A00_t3000_menu_path_evidence.png)

- **UI path:** T3000 main menu, **Tools > Psychrometry**. The tool is a separate WinForms program, `Psychrometry\WFA_psychometric_chart.exe`, that T3000 launches in its own window.
- **Evidence:**
  - `T3000/T3000.rc` line 11533: `MENUITEM "Psychrometry", ID_TOOLS_PSYCHROMETRY`, inside `POPUP "&Tools"`.
  - `T3000/MainFrm.cpp` line 375: `ON_COMMAND(ID_TOOLS_PSYCHROMETRY, &CMainFrame::OnToolsPsychrometry)`.
  - `MainFrm.cpp` lines 15697-15701: `ShellExecute(... g_strExePth + "Psychrometry\\WFA_psychometric_chart.exe" ...)`.
  - The manual (p.40) says the same: "click on 'Psychrometric' under Tools in T3000".
- **Psych tool menus (live):**
  - **File:** Print, Save As (image), Save Configuration, Load Configuration (.s3db SQLite), Exit.
  - **Option:** Weather Services, Psychometric Calculator, Export Data, Trash Box, Grid View, Excel Export, Heat Map, Historical Plot.
  - **Help.**
  - **Right-click on chart:** the context menu `CMSinsertNode`.
  - **Lock icon:** locked = Real Time (editing off), unlocked = Edit.

![Live File and Option menus](annotated/A09_live_file_option_menus.png)

![Live main window annotated](annotated/A01_live_main_annotated.png)

---

## 2. What the tool can do today vs what Maurice wants

| Area | Today (source + manual + live) | Maurice's requirement | Status |
|---|---|---|---|
| Chart background | SI chart: DBT 0-50 °C on X, humidity ratio 0-30 g/kg on Y (axis says "unitless"). Shows RH, wet-bulb, enthalpy and specific-volume lines, plus the comfort zone. | Same, plus °F option | Works (SI only) |
| Nodes (points) | Add via right-click > Quick Node Insert / Insert Node. Name, colour, size. Temp and humidity source can be Manual, Web (weather) or Device (T3000 BACnet). | Add points | Exists (manual). Could not exercise live: menu greyed |
| Delete node | Right-click node > Delete Node. Removes the node and its lines from the DB. | Subtract points | Exists (manual/source). Not exercised live |
| Move node | Click node, move, click to drop. Shift = horizontal only (constant humidity ratio). Alt = vertical only (constant DBT). | Move points | Exists (manual/source). Not exercised live |
| Process lines | Straight lines between consecutive nodes. Disconnect Line / reconnect to another node. Line name, colour, thickness, Show Name. | Process lines incl. cooling curve | Straight lines only. **No curves** |
| Mixed air | Right-click line > Add Mix Node. Places a Mix node on the line, weighted by the two nodes' Air Flow values. | MA point from OA/RA ratio | Partial: manual placement, no OA-damper link |
| OA / MA / RA roles | None. Nodes are named Node1, Node2, Mix1… and the user renames them. | Labelled OA, MA, RA | **Missing** (naming only) |
| Annotations | Hover tooltip on a node (source, name). Optional node/line name label. | Free annotations | **Missing** |
| Titles | `lb_title_display` is set to "" in code (Form1_main.cs lines 530, 584, 809). No title control. | Title per mode and per process step | **Missing** |
| HVAC modes | No mode concept. "Mode" in the status bar only means Edit vs Real Time. No "free cool", "economizer" or "dehumid" in the psych source. | Free cooling, cooling, dehumidification, heating, chosen from OA/IA + system state | **Missing** |
| Equipment cues | None. No damper, compressor, reversing valve, reheat or equipment strings in the psych source. | Damper %, compressor on/off, reversing valve, reheat/dehum | **Missing** |
| Heatmap | Option > Heat Map plots **outdoor weather** history (`tbl_historical_data`) as dots. Colour = temperature (green to red). Refuses if the chart has nodes ("Please chose a empty chart first!"). | Toggleable layer of where the **system** operated over time | **Partial / wrong data**: weather, not system; not an overlay; not density |
| Energy per line | Process Energy Calculation panel: volume/mass flow, enthalpy, total energy flow, heat change. | n/a | Exists (manual) |
| Units | Main chart SI only (manual: "Currently we have only SI unit"). The Psychometric Calculator has an Imperial radio (°F, Btu/lb). | Reference chart is in °F | Gap for the main chart |

---

## 3. Target vs today: ASHRAE HVAC process (OA / MA / RA / cooling curve)

![ASHRAE process mock-up](annotated/A03_target_ashrae_process_mockup.png)

The reference chart shows four things:
- Labelled **Outdoor Air**, **Mixed Air** and **Return Air** points.
- The OA-RA mixing line, with MA placed by airflow ratio.
- A curved **cooling + dehumidification** path from MA to the coil leaving condition.
- Markers 1/2/3.

Today's tool can only draw straight lines between user-placed nodes. Nothing names a node as OA, MA or RA, and MA is only available through the manual "Add Mix Node" weighted by node Air Flow.

Sample values at 101.325 kPa, 25% outdoor air:

| Point | DBT °C | RH % | Humidity ratio g/kg | Enthalpy kJ/kg |
|---|---|---|---|---|
| OA | 35.0 | 60 | 21.4 | 90.1 |
| RA | 24.0 | 50 | 9.28 | 47.8 |
| MA (25% OA) | 26.75 | n/a | 12.31 | 58.3 |
| SA / coil leaving | 13.0 | 90 | 8.37 | 34.2 |

---

## 4. Editing the chart: add / subtract / move / annotations / titles

![Edit interactions](annotated/A08_edit_interactions.png)

![Right-click menu manual vs live](annotated/A07_rightclick_manual_vs_live.png)

![Node move](annotated/A11_manual_node_move.png)

![Grid view](annotated/A10_manual_grid_view.png)

**How to guide the system today (from the manual):**
1. Click the lock icon so it is unlocked (Edit mode).
2. In the Air Handler panel, double-click the blank row, type a name, and press Enter. This creates a chart (one per air handler).
3. **Add:** right-click the chart > **Quick Node Insert**. Or use **Insert Node** to enter values.
4. **Move:** click a node, move the mouse, click to drop. Hold **Shift** to move horizontally only, or **Alt** to move vertically only.
5. **Subtract:** right-click a node > **Delete Node**.
6. **Reconnect lines:** right-click a line > **Disconnect Line From** > pick the node > click the new node.
7. **Mix:** right-click a line > **Add Mix Node**.
8. **Edit values:** right-click > **Edit Node** opens the Edit Node Line grid (sources, values, air flow, line colour and thickness, Show Name).

**Live observation:** the right-click menu showed only three greyed items (Insert Node, Clear Chart, Edit Node). The status bar stayed on "Real Time Mode" even after clicking the lock icon. This may be a Wine limitation. It needs a check on a real Windows install before calling it a bug.

---

## 5. HVAC modes: free cooling, cooling, dehumidification, heating

![HVAC modes mock-up](annotated/A04_hvac_modes_mockup.png)

The tool cannot switch or auto-select modes today, from OA/IA conditions or system state. Each mode needs:
- a mode title
- its own process shape
- OA/MA/RA/SA points
- equipment state

| Mode | Expected chart behaviour | Today |
|---|---|---|
| Free cooling (economizer) | OA cool and dry. OA damper goes to 100%, SA ≈ OA, compressor OFF. Show OA → SA only. | Missing |
| Cooling (mechanical) | OA + RA → MA (damper %), then cooling curve MA → SA. Compressor ON. | Only manual straight lines / mix node |
| Dehumidification | Cooling curve to a cold coil leaving point, then horizontal sensible reheat to SA. Reheat ON. | Missing |
| Heating | Horizontal sensible heating (constant humidity ratio) from MA to SA, or heat-pump reversing valve = HEAT. | Missing (Shift-drag gives a horizontal move, but there is no heating process or label) |

---

## 6. Equipment / system-state cues

![Equipment cues mock-up](annotated/A05_equipment_cues_mockup.png)

The psych tool shows no equipment state today. A wanted "Equipment state" panel next to the chart would show:
- OA damper position (%)
- compressor ON/OFF
- reversing valve HEAT/COOL
- reheat ON/OFF
- dehumidify ON/OFF

These would come from T3000 points (BACnet/Modbus), read-only.

---

## 7. Toggleable operating-history heatmap

![Heatmap mock-up](annotated/A06_heatmap_mockup.png)

Today, Option > Heat Map:
- plots **outdoor weather** history for a date range (`tbl_historical_data`, fed by OpenWeatherMap)
- draws fixed-size dots coloured by temperature
- opens only on an **empty** chart

Wanted: a toggle on the chart that overlays a **density** layer of where the **system** (SA / room / AHU points) operated over a chosen time range, on top of the process lines.

---

## 8. Needs fixing (bugs / defects seen)

| # | Item | Evidence |
|---|---|---|
| F1 | Hover readout shows **RH 121.9%, 277.9%, 419.6%**, with DP above DBT (DP 26.0 °C vs DBT 3.8 °C). The RH formula in `chart1_MouseMove` (Form1_main.cs ~6330-6350) uses a lookup table of integer-rounded DBT for saturation pressure and gives no saturation check. | Live shots A01/A02. Needs confirming on Windows |
| F2 | Humidity-ratio axis labelled "(unitless)", but values are g/kg and tooltips say "Kg/Kg dryair". | Live + designer `AxisY.Title = "Humidity Ratio (unitless)"` |
| F3 | Chart title label always blank (`lb_title_display.Text = ""`). | Source |
| F4 | Right-click edit menu greyed in the live Wine run. Status stayed "Real Time Mode". | Live A07. Verify on Windows |
| F5 | Heat Map blocked when nodes exist, so it cannot overlay a process. | Source `heatMapToolStripMenuItem_Click` |
| F6 | Main chart has no °F / IP option, but the reference is °F. | Manual + source |

![RH bug](annotated/A02_live_rh_bug_annotated.png)

---

## 9. Left to do (feature gaps)

| # | Left to do | Priority |
|---|---|---|
| L1 | OA / MA / RA / SA roles: tag nodes as OA, RA, MA, SA, with standard labels | High |
| L2 | Auto MA from OA damper % / airflow ratio, linked to the damper position | High |
| L3 | Curved cooling + dehumidification process (coil curve) instead of a straight line | High |
| L4 | HVAC mode selector + auto-detect: free cooling, cooling, dehumidification, heating (from OA/IA and system state) | High |
| L5 | Title per mode and per process step (editable) | Medium |
| L6 | Free-text annotations / callouts on points and lines | Medium |
| L7 | Equipment state panel: damper %, compressor, reversing valve, reheat, dehumidify (read-only from T3000) | Medium |
| L8 | Toggleable heatmap overlay of system operating history (density, time range) | Medium |
| L9 | °F / IP unit option on the main chart | Low |
| L10 | Fix hover RH/DP readout (F1), axis unit label (F2) | High |
| L11 | Re-run the smoke test on a native Windows install (MAURICE) to confirm the edit menu / lock behaviour | High |

---

## 10. Test checklist (numbered, with sample inputs and pass/fail)

All values assume 101.325 kPa and SI units unless the °F option is added.

| # | Test | Steps / inputs | Expected | Pass/Fail rule |
|---|---|---|---|---|
| 1 | Open chart | T3000 > Tools > Psychrometry | Psychrometric Chart window opens, chart drawn for current building pressure | Pass if window opens and pressure shown |
| 2 | Edit mode | Click lock icon | Icon unlocks, status Mode = Edit Mode, right-click menu enabled | Pass if menu items enabled |
| 3 | Add points | Right-click > Quick Node Insert ×3 | Node1, Node2, Node3 added, straight lines between consecutive nodes | Pass if 3 nodes + 2 lines |
| 4 | Enter values | Edit Node grid: Node1 = OA 35 °C / 60% RH; Node2 = RA 24 °C / 50% RH | Humidity ratio OA ≈ 21.4 g/kg, RA ≈ 9.3 g/kg | Pass if within ±0.3 g/kg |
| 5 | Move point | Drag node; Shift-drag; Alt-drag | Free move; Shift = horizontal only; Alt = vertical only | Pass if constraints hold |
| 6 | Subtract point | Right-click node > Delete Node | Node and its lines removed | Pass if gone and no orphan lines |
| 7 | Mixed air | Select OA-RA line > Add Mix Node, air flows OA 250 / RA 750 | MA at 26.75 °C, ≈ 12.3 g/kg on the OA-RA line | Pass if within ±0.3 °C / ±0.3 g/kg |
| 8 | Cooling curve | MA → SA (13 °C / 90% RH, ≈ 8.4 g/kg) | Curved cooling + dehumidification path | **Fail today**: straight line only |
| 9 | OA/MA/RA labels | Label nodes OA, MA, RA | Labels shown on chart | Partial: rename node only |
| 10 | Annotations | Add free text near a point | Text callout stays attached | **Fail today**: missing |
| 11 | Titles | Set title "Cooling mode – Step 2: MA → SA" | Title shown at top of chart | **Fail today**: title blank |
| 12 | Free cooling mode | OA 18 °C dry, RA 25 °C, system in economizer | Mode = Free cooling, SA ≈ OA, OA damper 100%, compressor OFF | **Fail today**: missing |
| 13 | Cooling mode | OA 35/60%, RA 24/50%, compressor ON | Mode = Cooling, MA + cooling curve | **Fail today**: missing |
| 14 | Dehumidification | Coil leaving 11 °C / 95% (≈ 7.7 g/kg), reheat to 20 °C | Curve to coil, horizontal reheat to SA | **Fail today**: missing |
| 15 | Heating | Winter OA 0 °C / 80%, SA 32 °C | Horizontal sensible heating line, reversing valve HEAT | **Fail today**: missing |
| 16 | Equipment cues | Read damper / compressor / reversing valve / reheat from T3000 (read-only) | Panel shows live states | **Fail today**: missing |
| 17 | Heatmap toggle | Toggle heatmap, choose a time range | Density overlay of system operating points on top of process | **Fail today**: weather dots, empty chart only |
| 18 | Hover readout | Hover inside chart at several points | RH ≤ 100%, DP ≤ DBT | **Fail (live)**: RH 121.9-419.6% |
| 19 | Units | Switch to °F | Axis in °F | **Fail today**: SI only |
| 20 | Save/Load | File > Save Configuration / Load Configuration | Nodes/lines restored | Not tested |

---

## 11. Smoke test result

- **Live on a native Windows PC:** blocked. All MAURICE ids are offline, and the CCTV PC has no T3000/psych exe on C:.
- **Box run (Wine + Wine Mono) of the shipped exe:**
  - The chart opens and draws: SI, DBT 0-50 °C, humidity ratio 0-30, pressure 101.28 kPa.
  - File and Option menus open.
  - The right-click menu shows 3 greyed items.
  - The hover RH readout is wrong (see F1).
  - No nodes were added, because the edit menu was disabled. No device was contacted (Device Status: disconnected).
- Screenshots are in `/workspace/t3000-psych/shots/` and `/workspace/t3000-psych/annotated/`.

## 12. Files

- `/workspace/t3000-psych/FINDINGS.md` (this report)
- `/workspace/t3000-psych/annotated/A00…A12_*.png` (annotated figures and mock-ups)
- `/workspace/t3000-psych/shots/live_*.png` (raw live screenshots from the Wine run)
- `/workspace/t3000-psych/img/manual_page_*.png` (manual pages)
