#pragma once

// --- WiFi ---
extern const char* ssid;
extern const char* password;

// --- MQTT ---
extern const char* mqtt_server;
extern const int mqtt_port;

extern const char* mqtt_user;
extern const char* mqtt_password;

extern const char* temperatureTopic ;
extern const char* ledTopic;

extern const char root_ca[];

// --- LED ---
constexpr int LED_BUILTIN = 4;

constexpr int SENSOR_PIN = 17;

