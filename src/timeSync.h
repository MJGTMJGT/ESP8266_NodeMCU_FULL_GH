// синхронизируем время
//#include "time.h"
#include <NTPClient.h>
//#include <Arduino.h>
int timeZoneX = -500;
int deftimeZoneX = 3;
// Настройки NTP
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 10800, 3600000); // Синхронизация каждые 1 час, 10800 - МСК

// EEPROM адрес для хранения времени последней перезагрузки
const int eepromAddress = 0;

unsigned long lastResetFlags = 0;
bool bResetFlags = true;

// unsigned long getTime() {
//   time_t now;
//   struct tm timeinfo;
//   if (!getLocalTime(&timeinfo)) {
//     return(0);
//   }
//   time(&now);
//   return now;
// }

// Сохранение времени последней перезагрузки в EEPROM
void saveLastRestartTime(unsigned long epochTime) {
    EEPROM.begin(8);
    EEPROM.put(eepromAddress, epochTime);
    EEPROM.commit();
}

// Получение времени последней перезагрузки из EEPROM
unsigned long getLastRestartTime() {
    EEPROM.begin(8);
    unsigned long lastRestartEpoch;
    EEPROM.get(eepromAddress, lastRestartEpoch);
    return lastRestartEpoch;
}

void setupNTP() {
    // Инициализация NTP клиента
    timeClient.setTimeOffset(timeZoneX*3600);
    timeClient.begin();
}

void loopNTP() {
    timeClient.update(); // Обновляем время с сервера NTP
    //delay(1000); // Ваш основной код
    // Проверяем, прошло ли 30 дней
    // if (shouldRestart()) {
    //     Serial.println("Прошло 30 дней. Перезагрузка...");
    //     ESP.restart();
    // }
}

// Функция для проверки, прошло ли 30 дней      
bool shouldRestart() {
    timeClient.update(); // Получаем текущее время
    unsigned long currentEpoch = timeClient.getEpochTime(); // Текущее время в секундах с 1970 года
    unsigned long lastRestartEpoch = getLastRestartTime(); // Время последней перезагрузки

    // Сравниваем разницу в секундах
    unsigned long secondsPassed = currentEpoch - lastRestartEpoch;
    if (secondsPassed >= (unsigned long)(rebootInterval*86400)) { // 30 дней в секундах (30 * 24 * 60 * 60 = 2592000) 30*86400
        saveLastRestartTime(currentEpoch); // Сохраняем текущее время как время последней перезагрузки
        return true;
    }
    return false;
}

// Функция для проверки, прошло ли n секунд
bool resetFlags(unsigned long periodSec) {
    timeClient.update(); // Получаем текущее время
    unsigned long currentEpoch = timeClient.getEpochTime(); // Текущее время в секундах с 1970 года
    if (bResetFlags) {
        lastResetFlags = currentEpoch;
        bResetFlags = false;
    }
    //unsigned long lastRestartEpoch = getLastRestartTime(); // Время последней перезагрузки
    // Сравниваем разницу в секундах
    if (currentEpoch - lastResetFlags >= periodSec) { // 30 дней в секундах (30 * 24 * 60 * 60 = 2592000)
        // saveLastRestartTime(currentEpoch); // Сохраняем текущее время как время последней перезагрузки
        // lastResetFlags = currentEpoch;
        bResetFlags = true;
        return true;
    }
    return false;
}

// Функция для форматирования даты
String formatDate(unsigned long epochTime) {
    time_t timeInSeconds = static_cast<time_t>(epochTime); // Приведение к time_t
    // Преобразование epoch времени в дату
    struct tm *timeinfo;
    timeinfo = localtime(&timeInSeconds);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timeinfo); // Форматирование даты
    return String(buffer);
}

String dateAndTimeNow() {
    timeClient.update(); // Получаем текущее время
    unsigned long epochTime = timeClient.getEpochTime(); // Текущее время в секундах с 1970 года
    String formattedDate = formatDate(epochTime); // Форматирование даты
    Serial.print("Текущая дата: ");
    Serial.println(formattedDate);
    return formattedDate;
}

void timeOffsetESP() {
    timeClient.setTimeOffset(timeZoneX*3600);
}


