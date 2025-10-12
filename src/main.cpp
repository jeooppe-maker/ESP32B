#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "DS18B20Sensor.h"
#include <config.h>
#include <certificates.h>

// WiFiClient espClient;
WiFiClientSecure espClient;
PubSubClient client(espClient);

// --- DS18B20 ---
DS18B20Sensor sensor(SENSOR_PIN);

// --- Callback MQTT ---
// void callback(char *topic, byte *message, unsigned int length)
// {
//     String msg;
//     for (int i = 0; i < length; i++)
//         msg += (char)message[i];

//     if (String(topic) == ledTopic)
//     {
//         if (msg == "ON")
//             digitalWrite(LED_BUILTIN, HIGH);
//         else if (msg == "OFF")
//             digitalWrite(LED_BUILTIN, LOW);
//     }
//     Serial.println(msg);

// }

void callback(char *topic, byte *message, unsigned int length)
{
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  String msg;
  for (int i = 0; i < length; i++)
  {
    msg += (char)message[i];
  }
  Serial.println(msg);

  if (String(topic) == ledTopic)
  {
    if (msg == "ona")
    {
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("LED ON");
    }
    else if (msg == "off")
    {
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("LED OFF");
    }
  }
}

void setup_wifi()
{
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
    delay(500);
  Serial.println("WiFi connected");
}

void reconnect()
{
  while (!client.connected())
  {
    if (client.connect("ESP32ClientPinka", mqtt_user, mqtt_password))
    {
      client.subscribe(ledTopic);
      Serial.println("Subscribed to LED topic");
    }
    else
    {
      delay(2000);
    }
  }
}

void setup()
{
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); // Disable brownout detector
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Brownout detector disabled.");
  Serial.println("Пошук датчиків...");

  sensor.findSensors();

  setup_wifi();
  // Налаштування root CA для TLS
  espClient.setCACert(root_ca);
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

unsigned long lastMsg = 0;
bool isOn = false;
void loop()
{
  if (!client.connected())
    reconnect();
  client.loop();

  for (int i = 0; i < sensor.getSensorCount(); i++)
  {
    float tempC = sensor.readTemperature(i);
    if (!isnan(tempC))
    {
      String payload = "Sensor " + String(i + 1) + ": " + String(tempC);
      client.publish(temperatureTopic, payload.c_str());
      Serial.println(payload);
    }
  }
  unsigned long now = millis();
  if (now - lastMsg > 2000)
  {
    lastMsg = now;

    float tempC = sensor.readTemperature(0);
    if (!isnan(tempC))
    {
      String payload = "Sensor 1: " + String(tempC);
      // client.publish(temperatureTopic, payload.c_str());
      Serial.println(payload);
    }
  }
}
