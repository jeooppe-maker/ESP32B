/*
  ESP32 + E32-433T30D receiver (Serial2)
  Підключення:
    E32 TX  -> ESP32 RX2 (за замовчуванням GPIO16)
    E32 RX  <- ESP32 TX2 (за замовчуванням GPIO17)
    E32 VCC -> 3.3V (або 5V якщо ваша плата має вбудований регулятор)
    E32 GND -> GND
    E32 M0  -> GND
    E32 M1  -> GND
    (AUX опціонально -> будь-який вхідний GPIO, якщо потрібно)

  Налаштування:
    - Змініть E32_BAUD якщо модуль має інший БОД (типово 9600).
    - Змініть RX_PIN / TX_PIN якщо хочете інші UART піни.
*/

#include <Arduino.h>

// UART і піни
HardwareSerial E32Serial(2); // Serial2
const int E32_RX_PIN = 16;   // підключити сюди TX модуля (ESP32 RX2)
const int E32_TX_PIN = 17;   // підключити сюди RX модуля (ESP32 TX2)

// (опціонально) AUX пін — якщо хочете перевіряти готовність модуля
const int AUX_PIN = 4;       // або -1 якщо не використовуєте

// Швидкості
const unsigned long E32_BAUD = 9600;    // швидкість E32
const unsigned long USB_BAUD = 9600;  // монітор порту

// Буфер і таймаут
String line = "";
const unsigned long LINE_TIMEOUT = 2000UL; // ms
unsigned long lastReceiveMillis = 0UL;



// Функція обробки рядка
void processLine(const String &s) {
  Serial.print("Received: ");
  Serial.println(s);

  // Приклад простого парсингу: "TEMP:25.3;H:60"
  if (s.startsWith("TEMP:")) {
    int sep = s.indexOf(';');
    String tempStr = (sep == -1) ? s.substring(5) : s.substring(5, sep);
    float temp = tempStr.toFloat();
    Serial.print("Parsed temperature: ");
    Serial.println(temp);
  }
  // Приклад парсингу CSV: "VAL1,VAL2,VAL3"
  else if (s.indexOf(',') >= 0) {
    Serial.println("CSV parts:");
    int start = 0;
    int idx;
    int part = 0;
    String token;
    while ((idx = s.indexOf(',', start)) >= 0) {
      token = s.substring(start, idx);
      token.trim();
      Serial.print("  part ");
      Serial.print(part++);
      Serial.print(": ");
      Serial.println(token);
      start = idx + 1;
    }
    // останній токен
    token = s.substring(start);
    token.trim();
    Serial.print("  part ");
    Serial.print(part++);
    Serial.print(": ");
    Serial.println(token);
  }
  else {
    // Загальна обробка: просто вивести або реалізувати власну логіку
    Serial.println("Unhandled format (raw):");
    Serial.println(s);
  }
}

void setup() {
  // Запускаємо USB серіал для монітора
  Serial.begin(USB_BAUD);
  while (!Serial) { delay(10); } // коротка затримка для стабільності

  // Налаштуємо AUX пін якщо використовується
  if (AUX_PIN >= 0) {
    pinMode(AUX_PIN, INPUT);
  }

  // Запуск Serial2 для E32
  E32Serial.begin(E32_BAUD, SERIAL_8N1, E32_RX_PIN, E32_TX_PIN);

  Serial.println();
  Serial.println("ESP32 + E32 receiver ready");
  Serial.print("E32 baud: ");
  Serial.println(E32_BAUD);
  Serial.print("E32 RX pin: ");
  Serial.println(E32_RX_PIN);
  Serial.print("E32 TX pin: ");
  Serial.println(E32_TX_PIN);
  if (AUX_PIN >= 0) {
    Serial.print("AUX pin: ");
    Serial.println(AUX_PIN);
  }
}

void loop() {
  // Якщо використовується AUX — можна контролювати стан модуля
  if (AUX_PIN >= 0) {
    int aux = digitalRead(AUX_PIN);
    // AUX == HIGH зазвичай означає що модуль вільний/готовий
    // Виводимо тільки при зміні стану або за потреби (щоб не засмічувати)
    // (Залишено закоментованим; при потребі розкоментуйте)
    // Serial.print("AUX: "); Serial.println(aux);
  }

  // Читання потоку байтів з E32
  while (E32Serial.available()) {
    char c = (char)E32Serial.read();
    lastReceiveMillis = millis();

    if (c == '\n') {
      line.trim(); // прибираємо \r та зайві пробіли
      if (line.length() > 0) {
        processLine(line);
      }
      line = "";
    } else {
      line += c;
      // Захист від надто довгих рядків
      if (line.length() > 2048) {
        line = line.substring(line.length() - 2048);
      }
    }
  }

  // Якщо дані перестали надходити і є частковий фрагмент — обробити по таймауту
  if (line.length() > 0 && (millis() - lastReceiveMillis) > LINE_TIMEOUT) {
    line.trim();
    if (line.length() > 0) {
      processLine(line);
    }
    line = "";
  }

  // Опціонально: пересилати текст з USB монітора до E32
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    if (s.length() > 0) {
      s += '\n';
      E32Serial.print(s);
      Serial.print("Sent to E32: ");
      Serial.println(s);
    }
  }

  // Коротка затримка, щоб не навантажувати CPU занадто сильно
  delay(1);
}


