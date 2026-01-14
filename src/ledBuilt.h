

void blinkLED(int times, int delayTime) {
  for (int i = 0; i < times; i++) {
    digitalWrite(2, LOW); // Включаем светодиод
    delay(delayTime); // Задержка 250 мс
    digitalWrite(2, HIGH); // Выключаем светодиод
    delay(delayTime); // Задержка 250 мс
  }
}

String ledStateS() {
  if (digitalRead(ledPin)) {
      bLedState = false;
      return "выключен";
  } else {
      bLedState = true;
      return "включен";
  }
}

bool ledStateB() {
  if (digitalRead(ledPin)) {
      bLedState = false;
      return false;
  } else {
      bLedState = true;
      return true;
  }
}


