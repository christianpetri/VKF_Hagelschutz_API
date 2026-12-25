#include <SPI.h>
#include "src/Ethernet/Ethernet.h"
#include "src/Ethernet/Dns.h"

// Choose a unique locally administered MAC address for your network.
byte mac[] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01};
const char server[] = "meteo.netitservices.com";
const unsigned long retryInterval = 60000UL;
const unsigned long testInterval = 120000UL;

bool dhcpConfigured = false;
bool diagnosticOmitClientId = false;
unsigned long lastAttempt = 0;
unsigned long lastTest = 0;

void printLinkStatus()
{
  Serial.print(F("Ethernet link: "));
  switch (Ethernet.linkStatus())
  {
    case LinkON: Serial.println(F("ON")); break;
    case LinkOFF: Serial.println(F("OFF (check cable, switch and power)")); break;
    default: Serial.println(F("unknown")); break;
  }
}

void printHardwareStatus()
{
  Serial.print(F("Ethernet hardware: "));
  switch (Ethernet.hardwareStatus())
  {
    case EthernetW5100: Serial.println(F("W5100")); break;
    case EthernetW5200: Serial.println(F("W5200")); break;
    case EthernetW5500: Serial.println(F("W5500")); break;
    default: Serial.println(F("not detected (check power, SPI and CS pin 10)")); break;
  }
}

void printNetworkSettings()
{
  Serial.print(F("IP: ")); Serial.println(Ethernet.localIP());
  Serial.print(F("Subnet: ")); Serial.println(Ethernet.subnetMask());
  Serial.print(F("Gateway: ")); Serial.println(Ethernet.gatewayIP());
  Serial.print(F("DNS server: ")); Serial.println(Ethernet.dnsServerIP());
}

void connectDhcp()
{
  Serial.println(F("\nDHCP test 1: normal request (up to 60 seconds)..."));
  unsigned long started = millis();
  diagnosticOmitClientId = false;
  int result = Ethernet.begin(mac);
  if (result != 1)
  {
    Serial.println(F("\nDHCP test 2: omit client identifier (up to 60 seconds)..."));
    diagnosticOmitClientId = true;
    result = Ethernet.begin(mac);
  }
  lastAttempt = millis();
  dhcpConfigured = result == 1;
  Serial.print(F("DHCP result: ")); Serial.println(result);
  Serial.print(F("Total DHCP test duration (ms): ")); Serial.println(lastAttempt - started);
  printHardwareStatus();
  printLinkStatus();

  if (!dhcpConfigured)
  {
    Serial.println(F("DHCP failed; inspect DHCP trace above for the last stage."));
    Serial.println(F("Check cable, power, router DHCP and MAC filtering; retry in 60 seconds."));
    return;
  }

  Serial.println(F("DHCP succeeded."));
  Serial.print(F("Successful profile: "));
  Serial.println(diagnosticOmitClientId ? F("without client identifier") : F("normal"));
  printNetworkSettings();
}

void testServer()
{
  Serial.println(F("\nTesting DNS and TCP; no API request is sent."));
  printLinkStatus();
  DNSClient dns;
  IPAddress address;
  dns.begin(Ethernet.dnsServerIP());
  Serial.print(F("Resolving: ")); Serial.println(server);
  int result = dns.getHostByName(server, address);
  if (result != 1)
  {
    Serial.print(F("DNS failed; library result: ")); Serial.println(result);
    return;
  }

  Serial.print(F("Resolved address: ")); Serial.println(address);
  EthernetClient client;
  client.setConnectionTimeout(10000);
  Serial.println(F("Connecting to TCP port 80..."));
  if (client.connect(address, 80))
    Serial.println(F("TCP connected; HTTP/API response not tested."));
  else
    Serial.println(F("TCP failed; check routing, firewall and server availability."));
  client.stop();
}

void setup()
{
  digitalWrite(6, LOW);
  pinMode(6, OUTPUT);
  Serial.begin(9600);
  unsigned long started = millis();
  while (!Serial && millis() - started < 10000UL) {}
  Serial.println(F("\nEthernet diagnostics; relay pin D6 is held LOW."));
  Serial.println(F("Uses local Ethernet 2.0.2 with DHCP tracing."));
  Serial.println(F("Serial: 9600 baud; Ethernet CS: D10."));
  Serial.print(F("MAC: "));
  for (int i = 0; i < 6; ++i)
  {
    if (i) Serial.print(':');
    if (mac[i] < 16) Serial.print('0');
    Serial.print(mac[i], HEX);
  }
  Serial.println();
  Ethernet.init(10);
  connectDhcp();
  if (dhcpConfigured)
  {
    testServer();
    lastTest = millis();
  }
}

void loop()
{
  if (!dhcpConfigured && millis() - lastAttempt >= retryInterval)
  {
    connectDhcp();
    if (dhcpConfigured)
    {
      testServer();
      lastTest = millis();
    }
  }

  if (dhcpConfigured)
  {
    int result = Ethernet.maintain();
    if (result != 0)
    {
      Serial.print(F("DHCP maintenance: "));
      switch (result)
      {
        case 1: Serial.println(F("renewal failed")); break;
        case 2: Serial.println(F("renewal succeeded")); printNetworkSettings(); break;
        case 3: Serial.println(F("rebind failed")); break;
        case 4: Serial.println(F("rebind succeeded")); printNetworkSettings(); break;
        default: Serial.println(result); break;
      }
    }
    if (millis() - lastTest >= testInterval)
    {
      testServer();
      lastTest = millis();
    }
  }
  delay(1000);
}
