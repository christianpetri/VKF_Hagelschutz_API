# Netzwerkdiagnose

Diese Diagnose-Sketches sind für **Adafruit Feather 32u4** mit Ethernet
FeatherWing W5500 (CS D10), nicht für die geplante ESP32-Hardware. Sie ersetzen
beim Hochladen die laufende Firmware. Relaislast vor dem Test abklemmen; D6
wird im Sketch auf LOW gesetzt. Anschliessend die gewünschte Firmware erneut
hochladen. Die archivierten HTTP-Clients v0/v1 sind nicht für den Betrieb geeignet.

## DHCP testen

1. In `EthernetDiagnostics/EthernetDiagnostics.ino` eine im Netzwerk eindeutige,
   lokal verwaltete MAC-Adresse eintragen. Das Beispiel darf nicht gleichzeitig
   auf mehreren Geräten verwendet werden.
2. In der Arduino IDE Board **Adafruit Feather 32u4** und den seriellen Port
   auswählen, den Sketch hochladen und den seriellen Monitor auf 9600 Baud öffnen.
   Falls nötig Reset drücken. Beide DHCP-Versuche können zusammen über zwei
   Minuten dauern; der zweite folgt nur bei Fehlschlag des ersten.
3. Der Sketch protokolliert DHCP und testet nach Erfolg DNS und eine TCP-Verbindung
   auf Port 80; er sendet **keine API-Abfrage**. Die beiliegende, instrumentierte
   Version von Arduino Ethernet 2.0.2 bleibt im Sketch-Ordner und verändert die
   installierte Bibliothek nicht. Serielle Ausgabe kann das Timing beeinflussen.

### DHCP ACK am Laptop beobachten

1. Laptop und Feather mit demselben LAN und VLAN verbinden. Am Laptop in
   Wireshark die **aktive LAN-Schnittstelle** auswählen; Capture-Filter:
   `udp port 67 or udp port 68`. Aufnahme vor dem Reset des Feather starten.
2. Nach `DHCP Discover`, `Offer`, `Request` und `ACK` suchen. Zur Zuordnung
   im DHCP-Paket die Client-MAC und die Transaktions-ID mit dem seriellen
   Protokoll vergleichen. Ein ACK ist eine Antwort des DHCP-Servers; die
   serielle Meldung `DHCP succeeded` bestätigt, dass der Sketch eine Adresse
   übernommen hat.
3. Ein gewöhnlicher Switch leitet nicht jeden Unicast an den Laptop weiter;
   über WLAN können ebenfalls Pakete fehlen. Ein fehlendes ACK in der Aufnahme
   beweist deshalb nicht, dass es nicht gesendet wurde. Für eine zuverlässigere
   Sicht den Feather-Port an einen Monitoring-Port spiegeln oder einen Netzwerk-TAP
   verwenden. Auch ein am Laptop sichtbares ACK beweist nicht, dass es der Feather
   empfangen hat.

Alternativ unter macOS: aktive Schnittstelle z. B. mit `networksetup -listallhardwareports`
ermitteln und `sudo tcpdump -ni en0 -e -vvv 'udp port 67 or udp port 68'`
starten; `en0` durch die tatsächliche Schnittstelle ersetzen. Mit Ctrl-C beenden.
Paketmitschnitte und serielle Ausgaben können MAC- und IP-Adressen enthalten:
vor dem Teilen prüfen und schwärzen.

## HTTP-Weiterleitung nachvollziehen

`HttpRedirectTrace/HttpRedirectTrace.ino` benötigt Arduino Ethernet 2.0.x.
MAC-Adresse und API-Identifikatoren lokal eintragen, Sketch für den Feather 32u4
hochladen und den seriellen Monitor auf 9600 Baud öffnen. Er sendet einmalig eine
HTTP-Anfrage auf Port 80 und zeigt Status und Header, folgt aber keiner
Weiterleitung und testet kein HTTPS. Die `Location` kann die Geräte-ID enthalten;
vor dem Teilen schwärzen. Zwischen **allen** API-Abfragen mindestens 120 Sekunden
warten, auch vor einem erneuten Reset oder Upload; der Sketch erzwingt diese Pause
nicht über Neustarts hinweg.
