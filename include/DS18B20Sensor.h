#pragma once
#include <Arduino.h>
#include <OneWire.h>

#define MAX_SENSORS 5

class DS18B20Sensor {
  public:
    DS18B20Sensor(uint8_t pin);
    bool findSensors();
    float readTemperature(uint8_t index);
    int getSensorCount();

  private:
    OneWire oneWire;
    byte sensorAddr[MAX_SENSORS][8];
    int sensorCount;
    void printAddress(byte addr[8]);
};
