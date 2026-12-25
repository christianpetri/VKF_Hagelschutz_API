# FeatherWebserverClient_v2

Status: vorbereitet, nicht für das Zielboard kompiliert oder auf der
Zielhardware getestet. Stand: 25.12.2026.

Prepared HTTPS client for the Adafruit ESP32 Feather V2:

- ESP32 Arduino core 3.x
- 8 MB Flash and 2 MB PSRAM
- Adafruit Ethernet FeatherWing with W5500
- W5500 CS: GPIO33
- Relay D6: GPIO14 / A6
- Initial LED defaults: power GPIO13 / D13, connection GPIO27 / D27,
  error GPIO12 / D12, alarm GPIO32 / A7

These are not the 32u4 header GPIO numbers used by v0/v1. The ESP32 Feather
V2 maps A1 to GPIO25, A2 to GPIO34, A3 to GPIO39 and A4 to GPIO36. A2, A3
and A4 are input-only on this board, so they cannot replace the existing
output LEDs. Rewire the LEDs using the output-capable GPIOs listed above.

Erforderliche Arduino-Bibliotheken und Konfiguration:

- ESP32 Arduino core 3.x
- ArduinoJson 7.x

Set `deviceId` and `hwtypeId` in the sketch before use. If either is empty,
polling is disabled and an error is printed at 115200 baud.
The 120-second interval is measured after each request finishes. It is not
retained across resets: wait at least 120 seconds after an API request before
restarting or reflashing the device.

The sketch uses native ESP32 Ethernet and `NetworkClientSecure`.
`setInsecure()` is intentional: certificate and hostname verification are
disabled. The transport is encrypted, but server impersonation is not detected.

The ESP32 Feather V2 should use a board package based on ESP32 Arduino core
3.x. The W5500 wiring and the LED defaults must be confirmed against the
physical board and FeatherWing before operation.
GPIO12 is a bootstrapping pin; verify that the LED circuit does not prevent
the ESP32 from starting.
