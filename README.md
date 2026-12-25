# VKF_Hagelschutz_API

## Arduino Projekt

Das Projekt nutzt die Schweizer Vereinigung Kantonaler Gebäudeversicherungen (VKG) API

Die Version v1 benötigt die Arduino-Bibliothek **Ethernet** (Version 2.0.2,
über den Bibliotheksverwalter installierbar) und ArduinoJson Version 6.
Sie verwendet ausschliesslich DHCP und erneuert DHCP-Leases automatisch. Falls
DHCP beim Start fehlschlägt, leuchtet die Fehler-LED und der Verbindungsversuch
wird nach 60 Sekunden wiederholt. Bis eine Verbindung besteht, werden keine
API-Anfragen gesendet.

Hardware und Pinbelegung: [HARDWARE.md](HARDWARE.md).
Projektstatus und geplante Hardwareumstellung: [STATUS.md](STATUS.md).

### Hagelschutz

<https://www.vkg.ch/de/naturgefahren/>

## Hagelschutz Dokumentation

<https://www.vkg.ch/de/naturgefahren/praevention/dokumente-hagelschutz/>

![Screen Capture of the API documentation](API_v0.PNG)
