/*
  VKF Hagelschutz API client for Adafruit ESP32 Feather V2.

  Hardware:
  - ESP32 Arduino core 3.x
  - Adafruit Ethernet FeatherWing with W5500
  - Ethernet CS: GPIO33 (ESP32 Feather D33 header / Ethernet FeatherWing CS)
  - Relay D6: GPIO14 (ESP32 Feather A6/D14 position)

  Required libraries:
  - Built-in ESP32 Ethernet library
  - ArduinoJson 7.x

  TLS is intentionally insecure: setInsecure() skips server certificate and
  hostname verification. The transport is encrypted, but an attacker may be
  able to impersonate the API server.
*/

#include <Arduino.h>
#include <SPI.h>
#include <ETH.h>
#include <NetworkClientSecure.h>
#include <ArduinoJson.h>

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

#define relayPin A6
#define ledPowerPin LED_BUILTIN
#define ledConnectionPin A10
#define ledErrorPin A11
#define ledAlarmPin A1

static const uint32_t pollIntervalMs = 120000UL;
static const uint32_t relayIntervalMs = 30000UL;
static const uint32_t dhcpRetryMs = 60000UL;
static const uint32_t httpTimeoutMs = 15000UL;

enum ApiState : int
{
  NoHailAlarm = 0,
  HailAlarm = 1,
  HailAlarmTest = 2,
  ErrorHailAPI = 3
};

SPIClass ethernetSPI(VSPI);
unsigned long previousPollMs = 0;
unsigned long relayStartMs = 0;
unsigned long lastDhcpRetryMs = 0;
bool hasPolled = false;
bool relayOn = false;
bool ethernetStarted = false;

bool startEthernet()
{
  ethernetStarted = ETH.begin(ETH_PHY_W5500, 1, W5500_CS,
                              W5500_IRQ, W5500_RST, ethernetSPI);
  if (!ethernetStarted)
  {
    Serial.println(F("W5500 initialization failed"));
  }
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
  else if (response == ErrorHailAPI)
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
  unsigned long now = millis();
  if (!hasPolled || (uint32_t)(now - previousPollMs) >= pollIntervalMs)
  {
    previousPollMs = now;
    hasPolled = true;
    return true;
  }
  return false;
}

bool ethernetReady()
{
  return ETH.linkUp() && ETH.localIP() != IPAddress(0, 0, 0, 0);
}

int makeRequest()
{
  NetworkClientSecure client;
  client.setInsecure();
  client.setTimeout(httpTimeoutMs);

  if (!client.connect(API_HOST, API_PORT))
  {
    Serial.println(F("HTTPS connection failed"));
    client.stop();
    return ErrorHailAPI;
  }

  client.print(F("GET "));
  client.print(API_PATH);
  client.println(F(" HTTP/1.1"));
  client.print(F("Host: "));
  client.println(API_HOST);
  client.println(F("Connection: close"));
  client.println();

  unsigned long responseStart = millis();
  while (client.connected() &&
         (uint32_t)(millis() - responseStart) < httpTimeoutMs)
  {
    if (client.available())
      break;
    delay(1);
  }

  if (!client.available())
  {
    Serial.println(F("No HTTP response"));
    client.stop();
    return ErrorHailAPI;
  }

  String statusLine = client.readStringUntil('\n');
  statusLine.trim();
  if (!statusLine.endsWith(F(" 200 OK")) &&
      !statusLine.equals(F("HTTP/1.1 200 OK")))
  {
    Serial.print(F("Unexpected HTTP status: "));
    Serial.println(statusLine);
    client.stop();
    return ErrorHailAPI;
  }

  while (client.connected() || client.available())
  {
    String line = client.readStringUntil('\n');
    if (line == "\r" || line.length() == 0)
      break;
  }

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, client);
  client.stop();

  if (error)
  {
    Serial.print(F("JSON error: "));
    Serial.println(error.c_str());
    return ErrorHailAPI;
  }

  if (doc["currentState"].isNull())
  {
    Serial.println(F("Missing currentState"));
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

  pinMode(relayPin, OUTPUT);
  pinMode(ledPowerPin, OUTPUT);
  pinMode(ledConnectionPin, OUTPUT);
  pinMode(ledErrorPin, OUTPUT);
  pinMode(ledAlarmPin, OUTPUT);

  digitalWrite(relayPin, LOW);
  digitalWrite(ledPowerPin, HIGH);
  digitalWrite(ledConnectionPin, LOW);
  digitalWrite(ledErrorPin, LOW);
  digitalWrite(ledAlarmPin, LOW);

  ethernetSPI.begin(W5500_SCK, W5500_MISO, W5500_MOSI, W5500_CS);
  startEthernet();

  Serial.println(F("V2 HTTPS client ready"));
  Serial.println(F("Device ID and hwtypeId must be set before use"));
}

void loop()
{
  handleRelay(false);

  if (!ethernetStarted)
  {
    unsigned long now = millis();
    if ((uint32_t)(now - lastDhcpRetryMs) >= dhcpRetryMs)
    {
      lastDhcpRetryMs = now;
      startEthernet();
    }
    setStatusLeds(ErrorHailAPI);
    delay(100);
    return;
  }

  if (!ethernetReady())
  {
    setStatusLeds(ErrorHailAPI);
    delay(100);
    return;
  }

  if (pollDue())
  {
    int response = makeRequest();
    setStatusLeds(response);
    handleRelay(response == HailAlarm || response == HailAlarmTest);
  }

  delay(100);
}
