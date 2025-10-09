#include <Arduino.h>

const int digitPins[] = {5, 4};   // спільні аноди/катоди для цифр
const bool isCommonCathode = false; // false = CA, true = CC

const int segPins[8] = {
  26, // A V
  17, // B X 
  23, // C V
  14, // D V
  25, // E V
  33, // F V
  22, // G V
  32  // DP
};

// Таблиця цифр (CA: 0=ON, 1=OFF), тільки A–G
const byte numbers[10][7] = {
// A B C D E F G
  {0,0,0,0,0,0,1}, // 0
  {1,0,0,1,1,1,1}, // 1
  {0,0,1,0,0,1,0}, // 2
  {0,0,0,0,1,1,0}, // 3
  {1,0,0,1,1,0,0}, // 4
  {0,1,0,0,1,0,0}, // 5
  {0,1,0,0,0,0,0}, // 6
  {0,0,0,1,1,1,1}, // 7
  {0,0,0,0,0,0,0}, // 8
  {0,0,0,0,1,0,0}  // 9
};
void setDigit(int num, bool dot) {
  for (int i=0; i<7; i++) {
    digitalWrite(segPins[i], numbers[num][i] ? HIGH : LOW);
  }
  // DP 
  digitalWrite(segPins[7], dot ? LOW : HIGH); // LOW = вкл. (для CA)
}

void displayNumber(int num) {
  int tens = (num / 10) % 10;
  int ones = num % 10;

  // десятки з крапкою
  setDigit(tens, true);
  digitalWrite(digitPins[0], HIGH); delay(3); digitalWrite(digitPins[0], LOW);

  // одиниці без крапки
  setDigit(ones, false);
  digitalWrite(digitPins[1], HIGH); delay(3); digitalWrite(digitPins[1], LOW);
}


const int buttonPin = 18;         

int value = 0;
bool lastButtonState = HIGH;
unsigned long pressedTime = 0;
unsigned long holdThreshold = 1000; // 1 секунда
int direction = +1; // +1 = інкремент, -1 = декремент

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 2; i++) {
    pinMode(digitPins[i], OUTPUT);
    digitalWrite(digitPins[i], HIGH);
  }
  for (int i = 0; i < sizeof(segPins)/sizeof(segPins[0]); i++) {
    pinMode(segPins[i], OUTPUT);
    digitalWrite(segPins[i], HIGH);
  }

  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {

  bool buttonState = digitalRead(buttonPin);

  if (lastButtonState == HIGH && buttonState == LOW) {
    // кнопка натиснута
    pressedTime = millis();
  }

  if (lastButtonState == LOW && buttonState == HIGH) {
    // кнопка відпущена
    unsigned long pressDuration = millis() - pressedTime;

    if (pressDuration < holdThreshold) {
      // коротке натискання → змінюємо значення у поточному напрямку
      value += direction;
      if (value > 99) value = 0;
      if (value < 0) value = 99;
      Serial.print("Коротке натискання: ");
      Serial.println(value);
    } else {
      // зміна напряму
      direction = -direction;
      Serial.print("Режим змінено на: ");
      Serial.println(direction > 0 ? "ІНКРЕМЕНТ" : "ДЕКРЕМЕНТ");
    }
  }

  lastButtonState = buttonState;

  displayNumber(value);

}
