# FeatherWebserverClient_v2

Status: vorbereitet, nicht auf der Zielhardware getestet. Stand: 25.12.2026.

Prepared HTTPS client for the Adafruit ESP32 Feather V2:

- ESP32 Arduino core 3.x
- 8 MB Flash and 2 MB PSRAM
- Adafruit Ethernet FeatherWing with W5500
- W5500 CS: GPIO33
- Relay D6: GPIO14 / A6
- Initial LED defaults: power GPIO13 / D13, connection GPIO27 / D27,
  error GPIO12 / D12, alarm GPIO25 / A1

These are not the 32u4 header GPIO numbers used by v0/v1. The ESP32 Feather
V2 maps A1 to GPIO25, A2 to GPIO34, A3 to GPIO39 and A4 to GPIO36. A2, A3
and A4 are input-only on this board, so they cannot replace the existing
output LEDs. Rewire the LEDs using the output-capable GPIOs listed above.

Erforderliche Arduino-Bibliotheken und Konfiguration:

- ESP32 Arduino core 3.x
- ArduinoJson 7.x

Set `deviceId` and `hwtypeId` in the sketch before use.

The sketch uses native ESP32 Ethernet and `NetworkClientSecure`.
`setInsecure()` is intentional: certificate and hostname verification are
disabled. The transport is encrypted, but server impersonation is not detected.

The ESP32 Feather V2 should use a board package based on ESP32 Arduino core
3.x. The W5500 wiring and the LED defaults must be confirmed against the
physical board and FeatherWing before operation.
