/*
  Пеед сдачей оборудования проверить логин и пароль wi-fi, а также телеграм-id!!!

  Проект для ESP8266 NodeMCU v3 (special for You)
  1. Подключние к wi-fi
  2. Опрос датчика температуры
  3. Web-server для обновления прошивки
  4. Отправляем данные на мониторинговый ресурс
  5. Телеграм-бот, через него будем получать информацию о текущем значении с датчика температуры,
     менять некоторые параметры (например, гистерезис или вкл/выкл уведомления),
     уведомления о срабатывании уставки и обновлять прошивку
*/
#include <Arduino.h>
#define VERSION_PO "1.02"           // (!) Версия ПО, будем отображать на вэб сервере и в ТГ боте, для подтверждения успешного обновления
//Секретные данные))
#include <privatSettings.h>



// библиотека для работы Wi-Fi
#include <ESP8266WiFi.h>
// библиотека для работы с HTTP-протоколом
#include <ESP8266HTTPClient.h>      // уже содержит: <Arduino.h, WiFiClient.h, WiFiClientSecure.h, memory, vector>, из-за этих могут быть конфликты!
#include <WiFiManager.h>            // Подключаем библиотеку WiFiManager
//#include <ArduinoOTA.h>
#include "WiFiUdp.h"
#include <WiFiClientSecure.h>

// библиотеки для работы с датчиком температуры DS18B20
#include <OneWire.h>
#include <DallasTemperature.h>
#include <FastBot.h>
#include <SdFat.h>
#include <LittleFS.h>
#include <EEPROM.h>
#include <string.h>
// #include <iostream>
// #include <string>
// #include <cstdlib> // Для функции strtoul
//#include <FS.h>

// Инициализация Telegram BOT
FastBot bot(BOT_TOKEN);
// инициализируем сервер на 80 порту (wi-fi server)
const int httpPort = 80;            //80 (HTTP), 443 (HTTPS)
//WiFiServer server(httpPort);
//WiFiClient client;
WiFiClientSecure clientSec;
//WiFiServer server(httpPort);
WiFiClient espClient;


#include <publicValues.h>           // объявляем публичные переменные (доступ к которым нужен в нескольких местах проекта)

// подключаем наши файлы
#include "timeSync.h"               // синхронизируем время
#include <espUtils.h>
#include <ledBuilt.h>               // мигаем встроенным светодиодом
#include <sevensegdisplay.h>        // семисегментный индикатор/дисплей
#include <checkingData.h>           // проверка вводимых/получаемых данных (например, является ли строка float)
#include <settings.h>               // хранение переменных в файле на SPIFFS
#include <webServerOTA.h>           // запускаем вэб-сервер (для обновления прошивки)
#include <MyWifiClient.h>           // подключаемся к Wi-Fi роутеру
#include <temperature.h>            // счтываем температуру с датчиков
#include <dataSend.h>               // отправка данных на сервер мониторинга
#include <esp8266tgBot.h>           // взаимодействуем с телеграм-ботом
#include <notification.h>           // уведомление о снижении температуры
#include <cmath>                    // мат. функции для вычисление модуля

void setup() {
  Serial.begin(115200);
  Serial.print("\nЧастота процессора: ");
  Serial.println(F_CPU); // Выводит текущую частоту процессора
  pinMode(buttonPin, INPUT_PULLUP); // Устанавливаем пин D3 (GPIO0) как вход с подтяжкой
  //connectWiFi();                  // подключаемся к Wi-Fi
  //setupWiFiManager();
  if (bDisplayOn) setupDisplay("HELLO   RUN ESP8266 " + String(VERSION_PO)); // начальные параметры для работы с дисплеем TM1637
  setupWiFiManager();
  initSPIFS();                      // инициализация SPIFFS
  if (bClearSettingsInFile) clearSettingsInFile();  // очищаем файл настроек
  loadValues();                     // загружаем из SPIFFS значения переменных
  saveValues();                     // сохраняем значение переменных в файл settings.txt в SPIFFS
  pinMode(LED_BUILTIN, OUTPUT);     // назначаем пин для встроенного светодиода как выход
  pinMode(GPIO1, INPUT);            // назначаем пин для ds18b20 как входной
  wifiInfo();                       // получаем информацию о Wi-Fi-соединении (IP и RSSI)
  setupTemp();                      // инициализация датчиков температуры ds18b20
  setupNTP();
  //getTime();                      // получаем текущее время с сервера ntp
  //setupWebServerOTA();            // инициализируем Web-server на ESP
  setupTGBot();                     // инициализируем телеграм-бота
}

void loop() {
  rebootESP8266();
  loopWiFiManager();
  //stat_wifi();                    // проверяем состояние Wi-Fi, при отсутствии подключения снова подключаемся
  loopWebServerOTA();               // запускаем вэб-сервер
  loopTemp();                       // получаем информацию с датчиков температуры
  loopNotify();                     // проверка на достижение уставки
  loopTGBot();                      // запускаем телеграм-бота
  loopDataSendX();                  // отправляем данные на сервер мониторинга http://open-monitoring.online
  if (bDisplayOn) loopDisplay(flReq_Temp1);                    // запускаем дисплей
}
