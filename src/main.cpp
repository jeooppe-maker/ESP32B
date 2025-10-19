#include <WiFi.h> 
const char* ssid     = "SSID";        // Назва WiFi мережі
const char* password = "Пароль";      // Пароль від мережі

void setup() {
  Serial.begin(9600);  // Відкриваємо серійну консоль для відладки
  delay(1000);

  Serial.println();
  Serial.print("Підключення до мережі: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  // Очікуємо підключення
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Підключено до WiFi!");
  Serial.print("IP адреса: ");
  Serial.println(WiFi.localIP());
}

void loop() {

}
