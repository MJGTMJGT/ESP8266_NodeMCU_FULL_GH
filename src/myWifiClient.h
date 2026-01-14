//#include <WiFiManager.h> // https://github.com/tzapu/WiFiManager

// Функция обратного вызова для режима конфигурации
void configModeCallback(WiFiManager *myWiFiManager) {
  Serial.println("Вошли в режим конфигурации");
}

// JavaScript функция для обработки нажатия кнопки
void myFunction() {
  // Здесь вы можете добавить код для обработки нажатия кнопки
  Serial.println("Кнопка нажата!");
}

void myResetSettings() {
  if (bDisplayOn) setupDisplay("Reset");
  // Сброс всех сохраненных настроек
  WiFiManager wm;
  wm.resetSettings();
  // Запуск конфигурационного портала
  wm.autoConnect(ssidAPN, passwordAPN);
  //wm.startConfigPortal(ssidAPN, passwordAPN);
}

void wifiInfo() {
  // IP адрес ESP в локальной сети
  espIP = (WiFi.localIP()).toString();
  //setupDisplay(WiFi.SSID() + "   " + espIP);
  Serial.println("");
  Serial.println("Wi-Fi connected");
  Serial.print("IP-address: ");
  espSSID = WiFi.SSID();
  Serial.println(espIP);
  // Wifi RSSI
  Serial.print("Wifi RSSI=");
  Serial.println(WiFi.RSSI());
}

void setupWiFiManager() {
  // WiFi.mode(WIFI_STA);                             // явно заданный режим, по умолчанию esp — STA+AP
  // Рекомендуется убедиться, что ваш код устанавливает режим Wi-Fi так, как вы этого хотите.
  
  // WiFiManager, Необходимо инициализировать локально. После подключения к Wi-Fi объект больше не нужен
  WiFiManager wm;
  wm.setTimeout(60);                                  // ждем минуту, если нет подключения, перезапускаем ESP

  // сброс настроек — очистка сохраненных учетных данных для тестирования
  // они хранятся в библиотеке esp
  // wm.resetSettings();

  // Автоматическое подключение с использованием сохраненных учетных данных,
  // если соединение не удалось, запускается точка доступа с указанным именем ("AutoConnectAP"),
  // если пусто, будет автоматически генерироваться SSID, если пароль пуст, будет анонимная точка доступа (wm.autoConnect())
  // затем переходит в цикл блокировки в ожидании конфигурации и возвращает успешный результат

  bool res;
  // res = wm.autoConnect();                          // автоматически сгенерированное имя точки доступа на основе идентификатора чипа
  // res = wm.autoConnect("AutoConnectAP");           // Точка доступа без пароля
  res = wm.autoConnect(ssidAPN, passwordAPN);         // указать логин и пароль точки доступа (можно без пароля "")

  if(!res) {
    Serial.println("Failed to connect");
    // ESP.restart();
  } else {
    //setupDisplay(WiFi.SSID() + "   " + espIP);
    if (bDisplayOn) setupDisplay("IP   " + espIP);
    //если вы доберетесь сюда, значит, вы подключены к Wi-Fi   
    Serial.println("connected...yeey :)");
    bWebServOTA = true;
    setupWebServerOTA();                              // инициализируем Web-server на ESP
  }
}

void loopWiFiManager() {
  if (digitalRead(buttonPin) == LOW or bStartAPN) {   // Если кнопка boot зажата или подана команда из Бота, то создаём точку доступа
    if (!buttonPressed) {
      butPressStart = millis();                         // Запоминаем время нажатия
      buttonPressed = true;                             // Устанавливаем флаг нажатия
    } else {
      // Проверяем, удерживается ли кнопка более 5 секунд
      if (millis() - butPressStart >= 5000) {
        bStartAPN = false;
        if (bDisplayOn) setupDisplay("START APN");
        blinkLED(3, 1000);                              // Мигание светодиода 5 раз при успешном создании точки доступа
        bWebServOTA = false;
        stopWebServer();
        WiFiManager wm;
        wm.setTimeout(60);                              // ждем минуту, если нет подключения, перезапускаем ESP
        // Создаем объект для пользовательского параметра
        // WiFiManagerParameter displayParameter("Display", "On/Off display", "true", 40); // Имя, описание, значение по умолчанию, максимальная длина
        // wm.addParameter(&displayParameter);
        // wm.setAPCallback(configModeCallback);
        // wm.setCustomHeadElement("<style>body{font-family:Arial;}</style>"); // Добавление стилей
        // Создание пользовательского HTML-кода
        // String customHTML = "<button onclick='myFunction()'>Empty</button>";
        // customHTML += "<p id='myVar'>Значение температуры: " + String(Req_Temp1) + "</p>";
        // wm.setCustomMenuHTML(customHTML.c_str());
        Serial.println("Перевод в режим точки доступа...");
        wm.startConfigPortal(ssidAPN, passwordAPN);     // Запускаем конфигурационный портал
        Serial.println("Точка доступа запущена. IP адрес: ");
        String apnip = WiFi.softAPIP().toString();
        Serial.println(apnip);                          // Выводим IP адрес точки доступа
        if (bDisplayOn) setupDisplay(apnip);
        // После успешного подключения можно получить значение пользовательского параметра
        //Serial.println("Custom Parameter: " + String(displayParameter.getValue()));
      }
    }
  } else {                                              // Иначе подключаемся к wi-fi
    buttonPressed = false;                              // Если кнопка отпущена, сбрасываем флаг
  }
}

