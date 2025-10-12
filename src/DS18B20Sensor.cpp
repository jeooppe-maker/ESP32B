#include "DS18B20Sensor.h"

DS18B20Sensor::DS18B20Sensor(uint8_t pin) : oneWire(pin) {
  sensorCount = 0;
}

void DS18B20Sensor::printAddress(byte addr[8]) {
  for (byte i = 0; i < 8; i++) {
    if (addr[i] < 16) Serial.print("0");
    Serial.print(addr[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}

bool DS18B20Sensor::findSensors() {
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

float DS18B20Sensor::readTemperature(uint8_t index) {
  if (index >= sensorCount) return NAN;

  byte data[9];
  oneWire.reset();
  oneWire.select(sensorAddr[index]);
  oneWire.write(0x44, 1); // Convert T
  delay(750);

  oneWire.reset();
  oneWire.select(sensorAddr[index]);
  oneWire.write(0xBE); // Read Scratchpad

  for (byte i = 0; i < 9; i++) {
    data[i] = oneWire.read();
  }

  int16_t raw = (data[1] << 8) | data[0];
  return (float)raw / 16.0;
}

int DS18B20Sensor::getSensorCount() {
  return sensorCount;
}
