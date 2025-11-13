#include <Arduino.h>

// UART і піни
HardwareSerial E32Serial(2); // Serial2
const int E32_RX_PIN = 16;
const int E32_TX_PIN = 17;

// (опціонально) AUX пін — якщо хочете перевіряти готовність модуля
const int AUX_PIN = -1; // -1 якщо не використовуєте

// Швидкості
const unsigned long E32_BAUD = 9600;
const unsigned long USB_BAUD = 9600;

// Буфер і таймаут
const size_t LINE_BUF_SIZE = 1024; // змініть за потреби
char lineBuf[LINE_BUF_SIZE];
size_t lineIdx = 0;
const unsigned long LINE_TIMEOUT = 300UL; // ms (коротший для швидшої відповіді)
unsigned long lastReceiveMillis = 0UL;

// Функція обробки рядка (тепер приймає const char*)
void processLine(const char *s) {
  Serial.print("Received: ");
  Serial.println(s);

  // Приклад простого парсингу: "TEMP:25.3;H:60"
  if (strncmp(s, "TEMP:", 5) == 0) {
    const char *p = strchr(s + 5, ';');
    float temp = 0.0;
    if (p) {
      char tmp[32] = {0};
      size_t len = min((size_t)(p - (s + 5)), sizeof(tmp) - 1);
      memcpy(tmp, s + 5, len);
      tmp[len] = '\0';
      temp = atof(tmp);
    } else {
      temp = atof(s + 5);
    }
    Serial.print("Parsed temperature: ");
    Serial.println(temp);
    return;
  }

  // CSV парсинг "VAL1,VAL2,VAL3"
  if (strchr(s, ',')) {
    Serial.println("CSV parts:");
    int part = 0;
    const char *start = s;
    const char *comma;
    while ((comma = strchr(start, ',')) != NULL) {
      char tok[128];
      size_t len = min((size_t)(comma - start), sizeof(tok) - 1);
      memcpy(tok, start, len);
      tok[len] = '\0';
      Serial.print("  part ");
      Serial.print(part++);
      Serial.print(": ");
      Serial.println(tok);
      start = comma + 1;
    }
    if (*start) {
      Serial.print("  part ");
      Serial.print(part++);
      Serial.print(": ");
      Serial.println(start);
    }
    return;
  }

  // Загальна обробка
  Serial.println("Unhandled format (raw):");
  Serial.println(s);
}

// Скинути буфер
void resetBuffer() {
  lineIdx = 0;
  lineBuf[0] = '\0';
}

void setup() {
  Serial.begin(USB_BAUD);
  while (!Serial) { delay(10); }

  if (AUX_PIN >= 0) pinMode(AUX_PIN, INPUT);

  E32Serial.begin(E32_BAUD, SERIAL_8N1, E32_RX_PIN, E32_TX_PIN);

  Serial.println();
  Serial.println("ESP32 + E32 receiver ready (improved)");
  Serial.print("E32 baud: ");
  Serial.println(E32_BAUD);
  Serial.print("LINE_TIMEOUT ms: ");
  Serial.println(LINE_TIMEOUT);
}

void loop() {
  // Якщо AUX підключено — читати його стан за потреби
  if (AUX_PIN >= 0) {
    // можна перевіряти перед відправкою
    // int auxState = digitalRead(AUX_PIN);
    // Serial.println(auxState);
  }

  // Неперервне читання байтів з E32 (неблокуюче)
  while (E32Serial.available()) {
    char c = (char)E32Serial.read();
    lastReceiveMillis = millis();

    // Ігнорувати нульові байти
    if (c == '\0') continue;

    // Обробляємо CRLF та LF: кінцем вважаємо '\n'
    if (c == '\r') {
      // просто пропускаємо; обробка буде при '\n' або по таймауту
      continue;
    }

    if (c == '\n') {
      // завершити рядок, додати нуль-термінатор
      lineBuf[lineIdx] = '\0';
      if (lineIdx > 0) {
        processLine(lineBuf);
      }
      resetBuffer();
    } else {
      // Записати в буфер, якщо місце є
      if (lineIdx < LINE_BUF_SIZE - 1) {
        lineBuf[lineIdx++] = c;
      } else {
        // Якщо переповнення — зрушити буфер вліво на половину і записати
        size_t half = LINE_BUF_SIZE / 2;
        memmove(lineBuf, lineBuf + half, half);
        lineIdx = half;
        lineBuf[lineIdx++] = c;
        // щоб уникнути нескінченної втрати — можна викликати processLine тут
      }
    }
  }

  // Якщо дані перестали надходити і є частковий фрагмент — обробити по таймауту
  if (lineIdx > 0 && (millis() - lastReceiveMillis) > LINE_TIMEOUT) {
    lineBuf[lineIdx] = '\0';
    processLine(lineBuf);
    resetBuffer();
  }

  // Надіслати текст з USB монітора до E32 (перевіряємо AUX якщо є)
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n'); // короткочасне блокування, але прийнятне для команд
    if (s.length() > 0) {
      if (AUX_PIN >= 0) {
        int aux = digitalRead(AUX_PIN);
        // AUX HIGH зазвичай означає готовність модуля до передачі
        if (aux == LOW) {
          Serial.println("E32 BUSY (AUX LOW) — message not sent");
        } else {
          s += '\n';
          E32Serial.print(s);
          Serial.print("Sent to E32: ");
          Serial.println(s);
        }
      } else {
        s += '\n';
        E32Serial.print(s);
        Serial.print("Sent to E32: ");
        Serial.println(s);
      }
    }
  }

  delay(1);
}
