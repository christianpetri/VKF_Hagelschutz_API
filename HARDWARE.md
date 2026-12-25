# Hardware

## Archivierte Hardware: v0/v1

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

## Pin comparison for v0/v1 and v2

| Function | v0/v1 on Feather 32u4 | v2 on ESP32 Feather V2 |
| --- | --- | --- |
| Relay | D6 | D6 / GPIO14 |
| Ethernet chip select | D10 | D33 / GPIO33 |
| Power LED | A4 / GPIO22 | GPIO13 / D13 |
| Connection LED | A3 / GPIO21 | GPIO27 / D27 |
| Error LED | A2 / GPIO20 | GPIO12 / D12 |
| Alarm LED | A1 / GPIO19 | GPIO25 / A1 |

The relay uses the same logical Feather header name D6. The Ethernet
chip-select pin changes from D10 to D33. The LED wiring must be checked:
on v0/v1, A4/A3/A2/A1 are output pins, while ESP32 Feather V2 GPIO34/39/36
for A2/A3/A4 are input-only.

## Archivierte Software: v0/v1

Install the Adafruit AVR board package, Arduino Ethernet 2.0.2 and ArduinoJson 6.
Select **Adafruit Feather 32u4** in the Arduino IDE.

The existing v1 sketch uses DHCP and plain HTTP on port 80, but the API currently
redirects this request to HTTPS with `301 Moved Permanently`. Port 80 is therefore
not usable for normal operation. It rejects a missing, non-integer, or out-of-range
`currentState` instead of treating it as no alarm. v0 and v1 are not suitable for
new installations.

## Geplante Nachfolgehardware

- Adafruit ESP32 Feather V2
- 8 MB Flash und 2 MB PSRAM
- Beibehaltung des Ethernet FeatherWing (W5500) und der Relaislogik auf D6
- ESP32 Feather V2: Ethernet-CS GPIO33; Relais D6 GPIO14
- ESP32 status LEDs: GPIO13/D13 power, GPIO27/D27 connection, GPIO12/D12 error,
  GPIO25/A1 alarm
- HTTPS-Abfrage mit mindestens 120 Sekunden Polling-Intervall
- Geplanter TLS-Modus: `setInsecure`, da Zertifikatserneuerungen den Betrieb nicht
  unterbrechen sollen

Die ESP32-Umstellung steht aus. Die vorbereitete v2-Firmware ist noch nicht auf
der Zielhardware getestet. Die Verwendung von `setInsecure` verzichtet auf die
TLS-Zertifikatsprüfung.
