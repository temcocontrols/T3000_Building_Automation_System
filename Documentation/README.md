# Documentation

Technical plans, integration guides, and reference material for the T3000 Building Automation System.

## Strategic plans

- [OpenBIM & Haystack integration plan](t3000_openbim_haystack_plan.md) — Roadmap for OpenBIM (IFC/Bonsai/thatOpen) and Project Haystack semantic tagging across T3000, T3000Webview, and firmware.

## Technical reference

- [T3000 CCTV user manual](cctv/t3000-cctv/T3000_CCTV_User_Manual.md) — operator book (Tools → CCTV, first run, ONVIF/RTSP, live view, coming-next).
- [CCTV Windows demo](../DEMO.md) — checkout, build, drop go2rtc, open Tools → CCTV, ONVIF/RTSP.
- [CCTV first slice](nvr.md) — go2rtc + MediaMTX sidecars, ports, CCTV WebView, installer notes.
- [CCTV docs index](cctv/README.md) — T3000 product book plus UniFi / Reolink / Synology inspiration (internal only).
- [Psychometric chart findings](psychometric-chart/FINDINGS.md) — Tools → Psychrometry (`WFA_psychometric_chart.exe`): what works today, defects, and what is left to do. Mock-ups are labelled MOCK-UP.
- [Psychrometric chart storage](../Database/psychrometric/schema.sql) — prog file version 9, plus the Postgres schema for 192.168.0.3 and the local pending copy.
- [WireGuard Modbus Register Map](WireGuard%20Modbus%20Register%20Map.md) — Modbus register interface for WireGuard VPN configuration on T3 ESP32 controllers.
- [Rebrand guide](rebrand.md) — How to extract custom names into `AppConfig.props` for software rebranding.
