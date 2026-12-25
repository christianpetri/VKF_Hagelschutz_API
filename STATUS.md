# Projektstatus

Stand: 25.12.2026

Der bisherige VKF-Client auf einem Adafruit Feather 32u4 mit Ethernet
FeatherWing (W5500) verwendete HTTP auf Port 80. Die API unter
`meteo.netitservices.com` antwortet mit `301 Moved Permanently` und verlangt
eine Weiterleitung zur HTTPS-Adresse. Die bestehende Firmware kann diesen
Wechsel nicht verarbeiten.

Das ATmega32u4 ist aufgrund seines begrenzten SRAM nicht für eine zuverlässige
TLS-Verbindung geeignet. Deshalb wird Port 80 nicht weiter genutzt.

Als Nachfolger wird ein Adafruit ESP32 Feather V2 mit 8 MB Flash und 2 MB PSRAM
eingesetzt. Ethernet FeatherWing und Relaislogik auf Pin D6 bleiben erhalten;
weiterhin gilt ein Abfrageintervall von mindestens 120 Sekunden. Für die
HTTPS-Verbindung ist der unsichere TLS-Modus `setInsecure` geplant, damit
Zertifikatserneuerungen den Betrieb nicht unterbrechen. Diese Einstellung
verzichtet auf die TLS-Zertifikatsprüfung.

Die lokale API-Schnittstellendokumentation befindet sich unter
[docs/pdf/hagelschutz-einfach-automatisch-anleitung-schnittstelle-api.pdf](docs/pdf/hagelschutz-einfach-automatisch-anleitung-schnittstelle-api.pdf).
Sie bestätigt die HTTPS-Polling-Adresse, das Mindestintervall von 120 Sekunden
und die Zustände `0`, `1` und `2` für `currentState` (lokale PDF geprüft 25.12.2026).

Die ESP32-V2-Firmware ist in
[FeatherWebserverClient_v2](FeatherWebserverClient_v2) vorbereitet. Sie enthält
das HTTPS- und DHCP-Gerüst, die HTTPS-Verbindung mit `setInsecure`, die
JSON-Auswertung sowie die Relais- und LED-Ansteuerung. Die Hardwarefunktion
steht vor der ESP32-Installation noch aus.

Die bisherigen Ordner `FeatherWebserverClient_v0` und
`FeatherWebserverClient_v1` sind als archivierte HTTP-Versionen gekennzeichnet
und werden nicht weiter eingesetzt.
