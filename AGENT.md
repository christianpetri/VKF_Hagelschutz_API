# Agent instructions

## Repository purpose

This repository contains Arduino firmware for the VKF hail protection API.
The current legacy versions are v0 and v1. v0 is a historical HTTP client;
v1 is also an HTTP implementation and receives a 301 redirect to HTTPS.

Do not use v0 or v1 for new installations.

## Current hardware plan

- New target: Adafruit ESP32 Feather V2
- 8 MB Flash and 2 MB PSRAM
- Adafruit Ethernet FeatherWing with W5500
- ESP32-Arduino core 3.x
- ArduinoJson 7.x
- W5500 CS: GPIO33
- Relay D6: GPIO14
- Initial status LEDs: power GPIO13, connection GPIO27, error GPIO12,
  alarm GPIO32

Confirm the ESP32 Feather V2 and FeatherWing pin wiring before operation.

## Firmware folders

- `FeatherWebserverClient_v0`: archived legacy implementation
- `FeatherWebserverClient_v1`: archived HTTP implementation
- `FeatherWebserverClient_v2`: prepared HTTPS implementation; not yet tested
  on target hardware

## API behavior

- Endpoint:
  `https://meteo.netitservices.com/api/v1/devices/<deviceId>/poll?hwtypeId=<hwtypeId>`
- Polling interval: at least 120 seconds
- `currentState` values: 0 no alarm, 1 alarm, 2 test alarm
- Any missing, invalid or out-of-range `currentState` must be treated as an
  error, not as no alarm
- v2 may use `NetworkClientSecure::setInsecure()` for the planned insecure TLS
  mode; document the security impact and do not present it as certificate
  verification

## Documentation

- Keep `README.md`, `HARDWARE.md`, `STATUS.md` and v2 documentation consistent
- Add verification dates to external links using Swiss-style `25.12.2026`
- Keep the API PDF at `docs/pdf/hagelschutz-einfach-automatisch-anleitung-schnittstelle-api.pdf`
- Keep the API image at `docs/assets/API_v0.PNG`
- Do not store real device IDs, passwords or tokens in source or documentation

## Validation

- Check every Markdown file for broken local links
- Compile v0/v1 for Adafruit Feather 32u4 when modifying them
- Prepare v2 for ESP32-Arduino core 3.x; do not claim a build or hardware
  test until it is actually compiled and run
- Disconnected relay load during bench testing
