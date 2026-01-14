// команда для передачи файлов из папки data в SPIFFS  ESP8266
// pio run --target uploadfs



void initSPIFS() {
  // Инициализация SPIFFS
  if (!LittleFS.begin()) {
    Serial.println("Ошибка инициализации SPIFFS");
    return;
  }
}

void saveValues() {
  File file = LittleFS.open("/config.txt", "w");
  if (file) {
    file.println("setpoint");                                                   // 0
    file.println(setpoint == -500.0 ? defsetpoint : setpoint);                  // 1 уставка
    file.println("hysteresis");
    file.println(hysteresis == -500.0 ? defhysteresis : hysteresis);            // 3 гистерезис
    file.println("valueOffset");
    file.println(valueOffset == -500.0 ? defValueOffset : valueOffset);         // 5 смещение
    file.println("bDisplayOn");
    file.println(bDisplayOn ? "1" : "0");                                       // 7 вкл/выкл дисплей
    file.println("ignorTrevoga");
    file.println(ignorTrevoga ? "1" : "0");                                     // 9 сообщение о срабтывании защиты
    file.println("ignorPovestka");
    file.println(ignorPovestka ? "1" : "0");                                    // 11 сообщенеи о включении ESP
    file.println("bLedState");
    file.println(bLedState ? "1" : "0");                                        // 13 состояние светодиода
    file.println("flag_reboot");
    file.println(flag_reboot ? "1" : "0");                                      // 15 периодическая перезагрузка ESP вкл/выкл
    file.println("timeZoneX");
    file.println(timeZoneX == -500 ? deftimeZoneX : timeZoneX);                 // 17 часовой пояс
    file.println("rebootInterval");
    file.println(rebootInterval == -500 ? defValuerebootInt : rebootInterval);  // 19 количество дней между перезагрузками
    file.println("ignorFault");
    file.println(ignorFault ? "1" : "0");                                       // 21 сообщение о срабтывании защиты

    file.close();
    Serial.println("Значения сохранены в файл");
  } else {
    Serial.println("Не удалось открыть файл для записи");
  }
}

void clearSettingsInFile() {
  File file = LittleFS.open("/config.txt", "w");
  if (file) {
    file.println("");
    file.close();
    Serial.println("Файл очищен!");
  } else {
    Serial.println("Не удалось открыть файл для записи");
  }
}

void loadValues() {
  File file = LittleFS.open("/config.txt", "r");
  if (file) {
    String line;
    int lineNumber = 0;
    while (file.available()) {
      line = file.readStringUntil('\n');
      switch (lineNumber) {
        case 1:
          setpoint = isFloat(line) ? line.toFloat() : defsetpoint;
          break;
        case 3:
          hysteresis = isFloat(line) ? line.toFloat() : defhysteresis;
          break;
        case 5:
          valueOffset = isFloat(line) ? line.toFloat() : defValueOffset;
          break;
        case 7:
          bDisplayOn = line != "" ? line.toInt() : false;
          break;
        case 9:
          ignorTrevoga = line != "" ? line.toInt() : false;
          break;
        case 11:
          ignorPovestka = line != "" ? line.toInt() : false;
          break;
        case 13:
          bLedState = line != "" ? line.toInt() : false;
          break;
        case 15:
          flag_reboot = line != "" ? line.toInt() : true;
          break;
        case 17:
          timeZoneX = isInteger(line) ? line.toInt() : deftimeZoneX;
          break;
        case 19:
          rebootInterval = isInteger(line) ? fabs(line.toInt()) : defValuerebootInt;
          break;
        case 21:
          ignorTrevoga = line != "" ? line.toInt() : false;
          break;
        // case 4:
        //   user_ssid = (line == "") ? def_ssid : line;
        //   break;
        // case 5:
        //   user_password = (line == "") ? def_password : line;
        //   break;
        // case 4:
        //   charValue = line.charAt(0);
        //   break;
      }
      lineNumber++;
    }
    file.close();
  } else {
    Serial.println("Не удалось открыть файл для чтения");
  }
}

// void saveCredentials(String ssid, String password) {
//     File file = LittleFS.open("/credentials.txt", "w");
//     if (!file) {
//         Serial.println("Failed to open file for writing");
//         return;
//     }
//     file.println(user_ssid);
//     file.println(user_password);
//     file.close();
//     Serial.println("Credentials saved to SPIFFS");
// }

// void loadCredentials() {
//     File file = LittleFS.open("/credentials.txt", "r");
//     if (!file) {
//         Serial.println("No credentials found, starting in AP mode.");
//         return;
//     }
//     user_ssid = file.readStringUntil('\n');
//     user_password = file.readStringUntil('\n');
//     file.close();
// }