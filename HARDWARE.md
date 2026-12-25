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

The existing v1 sketch uses DHCP and plain HTTP on port 80, but the API currently
redirects this request to HTTPS with `301 Moved Permanently`. Port 80 is therefore
not usable for normal operation. It rejects a missing, non-integer, or out-of-range
`currentState` instead of treating it as no alarm. The relay and new HTTPS path still
need hardware testing before unattended use. Test with the relay load disconnected
first.

## Geplante Nachfolgehardware

- Adafruit ESP32 Feather V2
- 8 MB Flash und 2 MB PSRAM
- Beibehaltung des Ethernet FeatherWing (W5500) und der Relaislogik auf D6
- ESP32 Feather V2: Ethernet-CS GPIO33; Relais D6 GPIO14
- HTTPS-Abfrage mit mindestens 120 Sekunden Polling-Intervall
- Geplanter TLS-Modus: `setInsecure`, da Zertifikatserneuerungen den Betrieb nicht
  unterbrechen sollen

Die ESP32-Umstellung steht aus. Die Verwendung von `setInsecure` verzichtet auf
die TLS-Zertifikatsprüfung.
