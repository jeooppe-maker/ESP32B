#include <Arduino.h>
#include <OneWire.h>

#define ONE_WIRE_BUS 4
#define MAX_SENSORS 5 

OneWire oneWire(ONE_WIRE_BUS);
byte sensorAddr[MAX_SENSORS][8];  // масив для збереження адрес
int sensorCount = 0;              // кількість знайдених датчиків

void printAddress(byte addr[8]) {
  for (byte i = 0; i < 8; i++) {
    if (addr[i] < 16) Serial.print("0");
    Serial.print(addr[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}

bool findSensors() {
  byte addr[8];
  sensorCount = 0;

  while (oneWire.search(addr)) {
    if (addr[0] == 0x28) { // тільки DS18B20
      memcpy(sensorAddr[sensorCount], addr, 8);
      Serial.print("Знайдено DS18B20: ");
      printAddress(sensorAddr[sensorCount]);
      sensorCount++;
      if (sensorCount >= MAX_SENSORS) break;
    }
  }
  oneWire.reset_search();
  return (sensorCount > 0);
}

float readTemperature(byte addr[8]) {
  byte data[9];

  oneWire.reset();
  oneWire.select(addr);
  oneWire.write(0x44, 1); // Convert T
  delay(750);

  oneWire.reset();
  oneWire.select(addr);
  oneWire.write(0xBE); // Read Scratchpad

  for (byte i = 0; i < 9; i++) {
    data[i] = oneWire.read();
  }

  int16_t raw = (data[1] << 8) | data[0];
  return (float)raw / 16.0;
}

void setup() {
  Serial.begin(9600);
  Serial.println("Пошук датчиків...");
  if (!findSensors()) {
    Serial.println("Жодного датчика не знайдено!");
  }
}

void loop() {
  for (int i = 0; i < sensorCount; i++) {
    float tempC = readTemperature(sensorAddr[i]);
    Serial.print("Датчик ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(tempC);
    Serial.println(" °C");
  }
  delay(1000);
}
