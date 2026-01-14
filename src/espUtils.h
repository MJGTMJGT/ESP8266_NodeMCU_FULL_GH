

unsigned long currentMillisReboot;
unsigned long previousMillisReboot = 0;


void rebootESP8266() {
  if (shouldRestart() && flag_reboot) {
        Serial.println("Прошло 30 дней. Перезагрузка...");
        ESP.restart();
    }
}


// void rebootESP8266() {
//   currentMillisReboot = millis();
//   if ( (currentMillisReboot - previousMillisReboot) >= 604800000UL && flag_reboot ) {       // rebootInterval в сутках, переводим в мс 1000*60*60*24 (86400000)
//     previousMillisReboot = currentMillisReboot;
//     Serial.println("ESP restart!!!");
//     ESP.restart();
//   }
// }

// void rebootESP8266() {
//   currentMillisReboot = millis();
//   if ( (currentMillisReboot - previousMillisReboot) >= static_cast<long unsigned int>(rebootInterval*double(86400000)) && flag_reboot ) {       // rebootInterval в сутках, переводим в мс 1000*60*60*24
//     previousMillisReboot = currentMillisReboot;
//     Serial.println("ESP restart!!!");
//     ESP.restart();
//   }
// }

