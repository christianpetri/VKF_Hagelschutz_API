/*
  VKF Hagelschutz API client for Adafruit ESP32 Feather V2.

  W5500 CS: GPIO33
  Relay: GPIO14
  LEDs: power GPIO13, connection GPIO27, error GPIO12, alarm GPIO32

  TLS is intentionally insecure: setInsecure() skips server certificate and
  hostname verification. An attacker may be able to impersonate the API server.

  Verify the wiring and disconnect the relay load during bench testing.
  GPIO12 is a bootstrapping pin; external circuitry can affect startup.
*/

#include <Arduino.h>
#include <SPI.h>
#include <ETH.h>
#include <NetworkClientSecure.h>
#include <ArduinoJson.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define deviceId ""
#define hwtypeId ""

#define API_HOST "meteo.netitservices.com"
#define API_PATH "/api/v1/devices/" deviceId "/poll?hwtypeId=" hwtypeId
#define API_PORT 443

#define W5500_MISO 21
#define W5500_MOSI 19
#define W5500_SCK 5
#define W5500_CS 33
#define W5500_IRQ -1
#define W5500_RST -1

#define relayPin 14
#define ledPowerPin 13
#define ledConnectionPin 27
#define ledErrorPin 12
#define ledAlarmPin 32

// A2, A3 and A4 are input-only on this board; do not use them for LEDs.

static const uint32_t pollIntervalMs = 120000UL;
static const uint32_t relayIntervalMs = 30000UL;
static const uint32_t dhcpRetryMs = 60000UL;
static const uint32_t linkRecoveryMs = 300000UL;
static const uint32_t httpTimeoutMs = 15000UL;
static const size_t maxBodyBytes = 2048;
static const size_t maxHeaderBytes = 8192;

enum ApiState : int
{
  NoHailAlarm = 0,
  HailAlarm = 1,
  HailAlarmTest = 2,
  ErrorHailAPI = 3
};

unsigned long previousPollMs = 0;
unsigned long relayStartMs = 0;
unsigned long lastDhcpRetryMs = 0;
unsigned long linkDownSinceMs = 0;

bool hasPolled = false;
bool relayOn = false;
bool ethernetStarted = false;
bool linkDownTracked = false;
bool identifiersConfigured = false;

bool startEthernet()
{
  ethernetStarted = ETH.begin(ETH_PHY_W5500, 1, W5500_CS,
                              W5500_IRQ, W5500_RST, SPI);
  if (!ethernetStarted)
    Serial.println(F("W5500 initialization failed"));

  return ethernetStarted;
}

void setStatusLeds(int response)
{
  digitalWrite(ledConnectionPin, LOW);
  digitalWrite(ledErrorPin, LOW);
  digitalWrite(ledAlarmPin, LOW);

  if (response == NoHailAlarm)
  {
    digitalWrite(ledConnectionPin, HIGH);
  }
  else if (response == HailAlarm || response == HailAlarmTest)
  {
    digitalWrite(ledConnectionPin, HIGH);
    digitalWrite(ledAlarmPin, HIGH);
  }
  else
  {
    digitalWrite(ledErrorPin, HIGH);
  }
}

void handleRelay(bool raiseBlinds)
{
  unsigned long now = millis();

  if (raiseBlinds)
  {
    relayStartMs = now;
    relayOn = true;
    digitalWrite(relayPin, HIGH);
  }
  else if (relayOn && (uint32_t)(now - relayStartMs) >= relayIntervalMs)
  {
    relayOn = false;
    digitalWrite(relayPin, LOW);
  }
}

bool pollDue()
{
  return !hasPolled ||
         (uint32_t)(millis() - previousPollMs) >= pollIntervalMs;
}

bool ethernetReady()
{
  return ETH.linkUp() && ETH.localIP() != IPAddress(0, 0, 0, 0);
}

// Returns a byte, -1 on disconnect, or -2 on timeout.
int readHttpByte(NetworkClientSecure &client, unsigned long started)
{
  while ((uint32_t)(millis() - started) < httpTimeoutMs)
  {
    if (client.available())
      return client.read();

    if (!client.connected())
      return -1;

    delay(1);
  }

  return -2;
}

// Reads one CRLF-terminated line, excluding CRLF.
bool readHttpLine(NetworkClientSecure &client, unsigned long started,
                  char *line, size_t capacity, size_t &totalBytes)
{
  size_t length = 0;

  while (true)
  {
    int c = readHttpByte(client, started);
    if (c < 0 || ++totalBytes > maxHeaderBytes)
      return false;

    if (c == '\r')
    {
      c = readHttpByte(client, started);
      if (c != '\n' || ++totalBytes > maxHeaderBytes)
        return false;

      line[length] = '\0';
      return true;
    }

    if (c == '\n' || length + 1 >= capacity)
      return false;

    line[length++] = (char)c;
  }
}

bool readBodyBytes(NetworkClientSecure &client, unsigned long started,
                   char *body, size_t &length, size_t count)
{
  if (count > maxBodyBytes - length)
    return false;

  for (size_t i = 0; i < count; ++i)
  {
    int c = readHttpByte(client, started);
    if (c < 0)
      return false;

    body[length++] = (char)c;
  }

  return true;
}

bool readChunkedBody(NetworkClientSecure &client, unsigned long started,
                     char *body, size_t &length)
{
  char line[256];
  size_t framingBytes = 0;

  while (true)
  {
    if (!readHttpLine(client, started, line, sizeof(line), framingBytes))
      return false;

    if (!isxdigit((unsigned char)line[0]))
      return false;

    char *end = nullptr;
    unsigned long chunkSize = strtoul(line, &end, 16);

    if (end == line || (*end != '\0' && *end != ';') ||
        chunkSize > maxBodyBytes - length)
      return false;

    if (chunkSize == 0)
    {
      do
      {
        if (!readHttpLine(client, started, line, sizeof(line), framingBytes))
          return false;
      } while (line[0] != '\0');

      return true;
    }

    if (!readBodyBytes(client, started, body, length, (size_t)chunkSize))
      return false;

    if (readHttpByte(client, started) != '\r' ||
        readHttpByte(client, started) != '\n')
      return false;
  }
}

int makeRequest()
{
  NetworkClientSecure client;
  client.setInsecure(); // Certificate and hostname verification are disabled.
  client.setTimeout(httpTimeoutMs);
  client.setHandshakeTimeout(httpTimeoutMs / 1000);

  if (!client.connect(API_HOST, API_PORT, (int32_t)httpTimeoutMs))
  {
    Serial.println(F("HTTPS connection failed"));
    client.stop();
    return ErrorHailAPI;
  }

  if (client.print(F("GET ")) == 0 ||
      client.print(API_PATH) == 0 ||
      client.println(F(" HTTP/1.1")) == 0 ||
      client.print(F("Host: ")) == 0 ||
      client.println(API_HOST) == 0 ||
      client.println(F("Connection: close")) == 0 ||
      client.println() == 0)
  {
    Serial.println(F("HTTP request send failed"));
    client.stop();
    return ErrorHailAPI;
  }

  unsigned long responseStart = millis();
  char line[256];
  size_t headerBytes = 0;

  if (!readHttpLine(client, responseStart, line, sizeof(line), headerBytes))
  {
    Serial.println(F("HTTP status line timeout or invalid"));
    client.stop();
    return ErrorHailAPI;
  }

  char *space = strchr(line, ' ');
  if (strncmp(line, "HTTP/", 5) != 0 || space == nullptr ||
      strncmp(space + 1, "200", 3) != 0 ||
      (space[4] != '\0' && space[4] != ' '))
  {
    Serial.print(F("Unexpected HTTP status: "));
    Serial.println(line);
    client.stop();
    return ErrorHailAPI;
  }

  bool hasContentLength = false;
  bool chunked = false;
  size_t contentLength = 0;

  while (true)
  {
    if (!readHttpLine(client, responseStart, line, sizeof(line), headerBytes))
    {
      Serial.println(F("HTTP headers timeout or invalid"));
      client.stop();
      return ErrorHailAPI;
    }

    if (line[0] == '\0')
      break;

    char *colon = strchr(line, ':');
    if (colon == nullptr)
    {
      Serial.println(F("Invalid HTTP header"));
      client.stop();
      return ErrorHailAPI;
    }

    *colon = '\0';
    char *value = colon + 1;
    while (*value == ' ' || *value == '\t')
      ++value;

    char *valueEnd = value + strlen(value);
    while (valueEnd > value &&
           (valueEnd[-1] == ' ' || valueEnd[-1] == '\t'))
      *--valueEnd = '\0';

    if (strcasecmp(line, "Content-Length") == 0)
    {
      if (hasContentLength || !isdigit((unsigned char)*value))
      {
        Serial.println(F("Invalid Content-Length"));
        client.stop();
        return ErrorHailAPI;
      }

      char *end = nullptr;
      unsigned long parsed = strtoul(value, &end, 10);
      if (*end != '\0' || parsed > maxBodyBytes)
      {
        Serial.println(F("HTTP body too large or invalid"));
        client.stop();
        return ErrorHailAPI;
      }

      hasContentLength = true;
      contentLength = (size_t)parsed;
    }
    else if (strcasecmp(line, "Transfer-Encoding") == 0)
    {
      if (chunked || strcasecmp(value, "chunked") != 0)
      {
        Serial.println(F("Unsupported Transfer-Encoding"));
        client.stop();
        return ErrorHailAPI;
      }

      chunked = true;
    }
    else if (strcasecmp(line, "Content-Encoding") == 0 &&
             strcasecmp(value, "identity") != 0)
    {
      Serial.println(F("Unsupported Content-Encoding"));
      client.stop();
      return ErrorHailAPI;
    }
  }

  if (chunked && hasContentLength)
  {
    Serial.println(F("Conflicting HTTP body framing"));
    client.stop();
    return ErrorHailAPI;
  }

  static char body[maxBodyBytes + 1];
  size_t bodyLength = 0;
  bool bodyOk = true;

  if (chunked)
  {
    bodyOk = readChunkedBody(client, responseStart, body, bodyLength);
  }
  else if (hasContentLength)
  {
    bodyOk = readBodyBytes(client, responseStart, body, bodyLength,
                           contentLength);
  }
  else
  {
    while (true)
    {
      int c = readHttpByte(client, responseStart);
      if (c == -1)
        break;

      if (c == -2 || bodyLength == maxBodyBytes)
      {
        bodyOk = false;
        break;
      }

      body[bodyLength++] = (char)c;
    }
  }

  client.stop();

  if (!bodyOk)
  {
    Serial.println(F("HTTP body overflow, timeout or incomplete response"));
    return ErrorHailAPI;
  }

  body[bodyLength] = '\0';

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, body, bodyLength);

  if (error)
  {
    Serial.print(F("JSON error: "));
    Serial.println(error.c_str());
    return ErrorHailAPI;
  }

  if (!doc["currentState"].is<int>())
  {
    Serial.println(F("Missing or invalid currentState"));
    return ErrorHailAPI;
  }

  int currentState = doc["currentState"].as<int>();
  if (currentState < NoHailAlarm || currentState > HailAlarmTest)
  {
    Serial.println(F("Invalid currentState"));
    return ErrorHailAPI;
  }

  Serial.print(F("currentState="));
  Serial.println(currentState);
  return currentState;
}

void setup()
{
  Serial.begin(115200);

  digitalWrite(relayPin, LOW);
  pinMode(relayPin, OUTPUT);
  pinMode(ledPowerPin, OUTPUT);
  pinMode(ledConnectionPin, OUTPUT);
  pinMode(ledErrorPin, OUTPUT);
  pinMode(ledAlarmPin, OUTPUT);

  digitalWrite(ledPowerPin, HIGH);
  digitalWrite(ledConnectionPin, LOW);
  digitalWrite(ledErrorPin, LOW);
  digitalWrite(ledAlarmPin, LOW);

  identifiersConfigured = deviceId[0] != '\0' && hwtypeId[0] != '\0';
  if (!identifiersConfigured)
  {
    Serial.println(F("ERROR: Set deviceId and hwtypeId; polling disabled"));
    setStatusLeds(ErrorHailAPI);
    return;
  }

  SPI.begin(W5500_SCK, W5500_MISO, W5500_MOSI, W5500_CS);
  lastDhcpRetryMs = millis();
  startEthernet();

  Serial.println(F("V2 HTTPS client ready"));
}

void loop()
{
  handleRelay(false);

  if (!identifiersConfigured)
  {
    delay(100);
    return;
  }

  // Avoid blocking network operations while the relay timer is running.
  if (relayOn)
  {
    delay(100);
    return;
  }

  unsigned long now = millis();

  if (!ethernetStarted)
  {
    if ((uint32_t)(now - lastDhcpRetryMs) >= dhcpRetryMs)
    {
      lastDhcpRetryMs = now;
      startEthernet();
    }

    setStatusLeds(ErrorHailAPI);
    delay(100);
    return;
  }

  if (!ETH.linkUp())
  {
    if (!linkDownTracked)
    {
      linkDownSinceMs = now;
      linkDownTracked = true;
    }
    else if ((uint32_t)(now - linkDownSinceMs) >= linkRecoveryMs)
    {
      Serial.println(F("Ethernet link down for five minutes; reinitializing"));
      ETH.end();
      ethernetStarted = false;
      lastDhcpRetryMs = millis();
      startEthernet();
      linkDownTracked = false;
    }
  }
  else
  {
    linkDownTracked = false;
  }

  if (!ethernetStarted || !ethernetReady())
  {
    setStatusLeds(ErrorHailAPI);
    delay(100);
    return;
  }

  if (pollDue())
  {
    int response = makeRequest();

    // Measure the next interval from completion, including failed attempts.
    previousPollMs = millis();
    hasPolled = true;

    setStatusLeds(response);
    handleRelay(response == HailAlarm || response == HailAlarmTest);
  }

  delay(100);
}
