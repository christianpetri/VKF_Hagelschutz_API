# VKF_Hagelschutz_API

## Arduino Projekt

Das Projekt nutzt die Schweizer Vereinigung Kantonaler Gebäudeversicherungen (VKG) API

### Archivstatus

Die Ordner `FeatherWebserverClient_v0` und `FeatherWebserverClient_v1` sind
archivierte HTTP-Implementierungen. Sie verwenden Port 80 und werden nicht mehr
für neue Installationen verwendet. v0 nutzt die alte `/devservice/poll`-Schnittstelle;
v1 nutzt `/api/v1/devices/.../poll`, erhält aber von der API eine Weiterleitung auf HTTPS.
Die vorbereitete Nachfolgeimplementierung befindet sich in
`FeatherWebserverClient_v2`.

Die Version v1 benötigt die Arduino-Bibliothek **Ethernet** (Version 2.0.2,
über den Bibliotheksverwalter installierbar) und ArduinoJson Version 6.
Sie verwendet ausschliesslich DHCP und erneuert DHCP-Leases automatisch. Falls
DHCP beim Start fehlschlägt, leuchtet die Fehler-LED und der Verbindungsversuch
wird nach 60 Sekunden wiederholt. Bis eine Verbindung besteht, werden keine
API-Anfragen gesendet.

Hardware und Pinbelegung: [HARDWARE.md](HARDWARE.md).
Projektstatus und geplante Hardwareumstellung: [STATUS.md](STATUS.md).
Vorbereitete ESP32-v2-Firmware: [FeatherWebserverClient_v2](FeatherWebserverClient_v2).

### Hagelschutz

- [Aktuelle Naturgefahren-Seite](https://www.vkg.ch/de/praevention/naturgefahren) (geprüft 25.12.2026)
- [Hagelschutz-Präventionsangebote](https://www.vkg.ch/de/praevention/naturgefahren/praeventionsangebote) (geprüft 25.12.2026)
- [Hagelschutz einfach automatisch - Eigentümerinformation (PDF)](https://cms.vkg.ch/media/bpxmprji/hagelschutz-eigentuemer.pdf) (geprüft 25.12.2026)
- [REST-API-Schnittstelle / Anleitung (lokale PDF)](docs/pdf/hagelschutz-einfach-automatisch-anleitung-schnittstelle-api.pdf)
- [REST-API-Schnittstelle / Anleitung (Originalquelle)](https://www.dev.hagelschutz-einfach-automatisch.ch/files/media/hagelschutz-einfach-automatisch/hagelschutz-einfach-automatisch-anleitung-schnittstelle-api.pdf) (geprüft 25.12.2026)

Die bisherige Dokumentations-URL
`https://www.vkg.ch/de/naturgefahren/praevention/dokumente-hagelschutz/`
ist nicht mehr unter ihrem bisherigen Pfad erreichbar.

![Screen Capture der API-Dokumentation](docs/assets/API_v0.PNG)
