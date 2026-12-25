#include <SPI.h>
#include <Ethernet.h>

// Enter your VKF identifiers locally. Do not share them in logs or commits.
#define deviceId ""
#define hwtypeId ""

#define SERVER "meteo.netitservices.com"
#define REQUEST_PATH "/api/v1/devices/" deviceId "/poll?hwtypeId=" hwtypeId

// Choose a unique locally administered MAC address for your network.
byte mac[] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01};
EthernetClient client;

void setup()
{
  digitalWrite(6, LOW);
  pinMode(6, OUTPUT);

  Serial.begin(9600);
  unsigned long serialStart = millis();
  while (!Serial && millis() - serialStart < 10000UL) {}

  Serial.println(F("\nHTTP redirect trace; relay D6 held LOW."));
  Serial.println(F("One request only; no redirects are followed."));
  if (sizeof(deviceId) == 1 || sizeof(hwtypeId) == 1)
  {
    Serial.println(F("ERROR: Fill in deviceId and hwtypeId before uploading."));
    return;
  }

  Ethernet.init(10);
  Serial.println(F("Starting DHCP (may take over 60 seconds)..."));
  if (Ethernet.begin(mac) != 1)
  {
    Serial.println(F("ERROR: DHCP failed."));
    return;
  }
  Serial.print(F("DHCP IP: "));
  Serial.println(Ethernet.localIP());

  client.setTimeout(10000);
  client.setConnectionTimeout(10000);
  Serial.println(F("Connecting to HTTP port 80..."));
  if (!client.connect(SERVER, 80))
  {
    Serial.println(F("ERROR: DNS lookup or TCP connection failed."));
    client.stop();
    return;
  }

  if (client.println(F("GET " REQUEST_PATH " HTTP/1.1")) == 0 ||
      client.println(F("Host: " SERVER)) == 0 ||
      client.println(F("Connection: close")) == 0 ||
      client.println() == 0)
  {
    Serial.println(F("ERROR: Failed to send HTTP request."));
    client.stop();
    return;
  }

  Serial.println(F("--- Response status and headers ---"));
  unsigned long started = millis();
  unsigned int bytesRead = 0;
  unsigned char matched = 0;
  const char endOfHeaders[] = "\r\n\r\n";

  while (millis() - started < 20000UL && bytesRead < 4096)
  {
    if (client.available())
    {
      char c = client.read();
      Serial.write(c);
      ++bytesRead;
      if (c == endOfHeaders[matched])
        ++matched;
      else
        matched = c == '\r' ? 1 : 0;
      if (matched == 4)
        break;
    }
    else if (!client.connected())
    {
      break;
    }
    else
    {
      delay(1);
    }
  }

  client.stop();
  Serial.println(F("\n--- End of headers ---"));
  if (matched != 4)
    Serial.println(F("ERROR: Headers incomplete (timeout, disconnect or size limit)."));
  Serial.println(F("Location may contain your device ID; redact it before sharing."));
  Serial.println(F("Wait at least 120 seconds before another API request."));
}

void loop()
{
  delay(1000);
}
