# FeatherWebserverClient_v2

Prepared HTTPS client for the Adafruit ESP32 Feather V2:

- ESP32 Arduino core 3.x
- 8 MB Flash and 2 MB PSRAM
- Adafruit Ethernet FeatherWing with W5500
- W5500 CS: GPIO33
- Relay D6: GPIO14
- Initial LED defaults: power GPIO13, connection GPIO27, error GPIO12,
  alarm GPIO32

Required Arduino libraries and configuration:

- ESP32 Arduino core 3.x
- ArduinoJson 7.x

Set `deviceId` and `hwtypeId` in the sketch before use.

The sketch uses native ESP32 Ethernet and `NetworkClientSecure`.
`setInsecure()` is intentional: certificate and hostname verification are
disabled. The transport is encrypted, but server impersonation is not detected.

The ESP32 Feather V2 should use a board package based on ESP32 Arduino core
3.x. The W5500 wiring and the LED defaults must be confirmed against the
physical board and FeatherWing before operation.
