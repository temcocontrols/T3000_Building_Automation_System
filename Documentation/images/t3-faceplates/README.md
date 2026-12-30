# T3 controller faceplates

One drawing per T3 model. The layout follows the channel counts in
`T3000Webview` `src/t3-react/shared/services/deviceModel.ts` (MINI_TYPE_MODELS),
so a plate cannot drift from the app.

25 models, 544 channels covered.

| Model | UI | DO | AO | CH | mini_type | SVG |
|---|---|---|---|---|---|---|
| T3-BB | 32 | 12 | 12 | 56 | 1,5 | `svg/t3-bb.svg` |
| T3-NG3 | 24 | 8 | 5 | 37 | 22 | `svg/t3-ng3.svg` |
| T3-RMC-1232 | 32 | 4 | 0 | 36 | 29 | `svg/t3-rmc-1232.svg` |
| T332AI | 32 | 0 | 0 | 32 | 53 | `svg/t332ai.svg` |
| T3-AIRLAB | 32 | 0 | 0 | 32 | 15 | `svg/t3-airlab.svg` |
| CM5 | 18 | 10 | 0 | 28 | 0 | `svg/cm5.svg` |
| T36CTA | 24 | 2 | 0 | 26 | 95 | `svg/t36cta.svg` |
| T3-LB | 16 | 6 | 4 | 26 | 2,6 | `svg/t3-lb.svg` |
| T3-RMC | 18 | 7 | 0 | 25 | 19 | `svg/t3-rmc.svg` |
| T3-OEM-12I | 14 | 5 | 4 | 23 | 14 | `svg/t3-oem-12i.svg` |
| T38AI8AO6DO | 8 | 6 | 8 | 22 | 44 | `svg/t38ai8ao6do.svg` |
| T322AI | 22 | 0 | 0 | 22 | 43 | `svg/t322ai.svg` |
| T3-TB-EX | 8 | 8 | 6 | 22 | 4,7 | `svg/t3-tb-ex.svg` |
| T3-TB-11I | 11 | 6 | 5 | 22 | 12 | `svg/t3-tb-11i.svg` |
| T3-OEM | 12 | 5 | 4 | 21 | 11 | `svg/t3-oem.svg` |
| T3-TB | 11 | 6 | 2 | 19 | 3 | `svg/t3-tb.svg` |
| TSTAT11 | 10 | 5 | 2 | 17 | 31 | `svg/tstat11.svg` |
| TSTAT10 | 10 | 5 | 2 | 17 | 9 | `svg/tstat10.svg` |
| Hub | 10 | 5 | 2 | 17 | 30 | `svg/hub.svg` |
| T3-FAN-MODULE | 12 | 0 | 1 | 13 | 13 | `svg/t3-fan-module.svg` |
| T3-3IIC | 10 | 0 | 3 | 13 | 26 | `svg/t3-3iic.svg` |
| T3PT12 | 12 | 0 | 0 | 12 | 46 | `svg/t3pt12.svg` |
| T3-ESP-LW | 0 | 0 | 6 | 6 | 21 | `svg/t3-esp-lw.svg` |
| T3-Nano | 0 | 0 | 0 | 0 | 8 | `svg/t3-nano.svg` |
| T3-BMS | 0 | 0 | 0 | 0 | 10 | `svg/t3-bms.svg` |

Regenerate:

```
python tools/make_faceplates.py
python tools/build_index.py
```

Open `index.html` for the contact sheet.
