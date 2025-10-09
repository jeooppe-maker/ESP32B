#include <Arduino.h>

const int buttonPinOne = 4;  // GPIO для кнопки 1
const int buttonPinTwo = 14; // GPIO для кнопки 2
const int ledPin = 2;        // GPIO для вбудованого світлодіода

void actionNone()
{
  Serial.println("Жодна");
  digitalWrite(ledPin, LOW);
}
void actionOne() { Serial.println("Кнопка 1"); }
void actionTwo()
{
  Serial.println("Кнопка 2");
  digitalWrite(ledPin, HIGH);
}
void actionBoth() { Serial.println("Обидві"); }

void (*actions[])() = {actionNone, actionOne, actionTwo, actionBoth};

void setup()
{
  Serial.begin(9600);
  Serial.println("Setup");
  pinMode(buttonPinOne, INPUT_PULLUP); // кнопка з внутрішнім підтягуванням
  pinMode(buttonPinTwo, INPUT_PULLUP); // кнопка з внутрішнім підтягуванням
  pinMode(ledPin, OUTPUT);
}


void loop()
{
  int stateOne, stateTwo;
  int stableOne, stableTwo;

  do
  {
    stateOne = (digitalRead(buttonPinOne) == LOW);
    Serial.println("....1");
    delay(5);
    stableOne = (digitalRead(buttonPinOne) == LOW);
  } while (stateOne != stableOne);

  do
  {
    stateTwo = (digitalRead(buttonPinTwo) == LOW);
    Serial.println("....2");
    delay(5);
    stableTwo = (digitalRead(buttonPinTwo) == LOW);
  } while (stateTwo != stableTwo);

  // код: 0 = жодна, 1 = кнопка1, 2 = кнопка2, 3 = обидві
  int code = stableOne + (stableTwo << 1);
  actions[code]();
  delay(500);
  millis();
}
