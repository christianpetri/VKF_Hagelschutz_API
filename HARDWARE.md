# Hardware

The v1 sketch targets:

- Adafruit Feather 32u4 Basic Proto
- Adafruit Ethernet FeatherWing (W5500)
- Adafruit Power Relay FeatherWing

## Pin assignments

| Pin | Purpose |
| --- | --- |
| D6 | Relay control; select D6 with the relay FeatherWing's solder jumper |
| D10 | Ethernet chip select (FeatherWing default) |
| A4 | Power LED |
| A3 | Connection OK LED |
| A2 | Error LED |
| A1 | Hail alarm LED |

## Software and testing

Install the Adafruit AVR board package, Arduino Ethernet 2.0.2 and ArduinoJson 6.
Select **Adafruit Feather 32u4** in the Arduino IDE.

The sketch uses DHCP and sends HTTP requests on port 80. It rejects a missing,
non-integer, or out-of-range `currentState` instead of treating it as no alarm.
HTTP connectivity to the API and relay operation still need to be tested on
the installed hardware before relying on the system unattended. Test with the
relay load disconnected first.

## Geplante Nachfolgehardware

- Adafruit ESP32 Feather V2
- 8 MB Flash und 2 MB PSRAM
- Beibehaltung des Ethernet FeatherWing (W5500) und der Relaislogik auf D6
- HTTPS-Abfrage mit mindestens 120 Sekunden Polling-Intervall
- Geplanter TLS-Modus: `setInsecure`, da Zertifikatserneuerungen den Betrieb nicht
  unterbrechen sollen

Die ESP32-Umstellung steht aus. Die Verwendung von `setInsecure` verzichtet auf
die TLS-Zertifikatsprüfung.
