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

The sketch uses DHCP and sends HTTP requests on port 80. HTTP connectivity to
the API has not been verified. A missing `currentState` can currently be
interpreted as no alarm; do not rely on the system unattended until this is
fixed and the API and relay have been tested. Test with the relay load
disconnected first.
