# Smart Faculty Door

An AI-enhanced e-paper office availability system: a battery-powered e-paper door sign that instructors update from a mobile app, with status suggestions from their opt-in calendar that are shown only after the instructor approves them.

Capstone project, Faculty of Engineering and Natural Sciences.

## System

- **Door unit:** ESP32 (FireBeetle 2 ESP32-E), Waveshare 7.5" e-paper (800 x 480), 18650 Li-ion cell, 3D-printed case with an over-door hook or wall plate. Wakes every 35 s on weekdays (08:30-17:30) and refreshes only when the content changes.
- **Backend:** FastAPI, PostgreSQL, Eclipse Mosquitto (MQTT over TLS), server-side image rendering.
- **AI module:** calendar parser and anonymiser, rules-only baseline, hybrid rules + ML suggestion model.
- **Mobile app:** Flutter app for instructors; minimal QR web page for students.

![Architecture](docs/figures/fig1_architecture.png)

## Repository layout

```
smart-faculty-door/
├── firmware-esp32/    # deep sleep, Wi-Fi timeout, MQTT over TLS, GxEPD2
├── hardware-cad/      # schematic, BOM, print files (hook + wall plate)
├── backend-api/       # FastAPI, OAuth 2.0, renderer, Mosquitto config
├── ai-availability/   # parser, anonymiser, generator, model, scenarios
├── mobile-app/        # Flutter application and QR page
└── docs/              # demo script, test logs, user guide, figures
```

## Targets

| Metric | Target |
|---|---|
| Update latency (95th percentile) | < 60 s |
| Battery life per charge | >= 28 days |
| Suggestion accuracy | >= 80% |
| Usability (SUS) | > 70 |
