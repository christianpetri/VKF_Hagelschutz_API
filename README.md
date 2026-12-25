# VKF_Hagelschutz_API

## Arduino Projekt

Das Projekt nutzt die REST-API der Schweizer Vereinigung Kantonaler
Gebäudeversicherungen (VKG) zur Abfrage der Hagelwarnung.

### Archivstatus

Die Ordner `FeatherWebserverClient_v0` und `FeatherWebserverClient_v1` sind
archivierte HTTP-Implementierungen. Sie verwenden Port 80 und werden nicht mehr
für neue Installationen verwendet. v0 nutzt die alte `/devservice/poll`-Schnittstelle;
v1 nutzt `/api/v1/devices/.../poll`, erhält aber von der API eine Weiterleitung auf HTTPS.
Die vorbereitete Nachfolgeimplementierung befindet sich in
`FeatherWebserverClient_v2`.

Hardware und Pinbelegung: [HARDWARE.md](HARDWARE.md).
Projektstatus und geplante Hardwareumstellung: [STATUS.md](STATUS.md).
Vorbereitete ESP32-v2-Firmware: [FeatherWebserverClient_v2](FeatherWebserverClient_v2).
Netzwerkdiagnose für die bisherige Hardware: [debug](debug/README.md).

### Lizenz

Der eigene Projektcode steht unter der [Unlicense](LICENSE). Eingebundener
Drittcode behält seine eigenen Lizenzbedingungen und Copyright-Hinweise;
dies gilt insbesondere für die instrumentierte Ethernet-Bibliothek unter
`debug/EthernetDiagnostics/src/Ethernet`. Siehe deren
[Lizenzhinweise](debug/EthernetDiagnostics/LICENSES/README.md).
Die Unlicense räumt keine Rechte an den eingebundenen API-Dokumenten und
Bildern Dritter ein; deren Nutzungsrechte sind gesondert zu prüfen.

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
