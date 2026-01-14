// #include <SPI.h>
// #include <Wire.h>

//#include <Adafruit_GFX.h> // Подключение библиотеки Adafruit_GFX
//#include <Adafruit_SSD1306.h> // Подключение библиотеки Adafruit_SSD1306
//#define OLED_RESET -1
// #define SCL 5 // D1
// #define SDA 4
//#define SCREEN_WIDTH 128                    // OLED дисплей ширина в пикселях
//#define SCREEN_HEIGHT 64                    // OLED дисплей высота в пикселях
//Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


bool waitingForValueUst = false;
bool waitingForValueHys = false;
bool waitingForValueOffs = false;
bool waitingForFileSend = false;
bool waitingForFileUpdate = false;
bool waitingForGMT = false;
bool waitingForESPRebootInt = false;
//int trevoga = 0;


String botMenu = "Смещ \t Info \t Help \n Гист \t Уст \t Темпер";

String listFiles() {
    String files = "Список файлов:\n";
    Dir dir = LittleFS.openDir("/");
    while (dir.next()) {
        if (!dir.isDirectory()) files += dir.fileName() + "\n"; // Добавляем имя файла в список
    }
    return files;
}

void newMsg(FB_msg& msg) {
    String from_name = msg.username;
    String chat_id = msg.chatID;
    String command = msg.text;
    Serial.println(command);
    // выводим имя юзера и текст сообщения display.clearDisplay();
    //display.setCursor(0,0);
    //display.println(command);
    //display.display();
    // выводим всю информацию о сообщении Serial.println(msg.toString());
    
    String temperature = (String)"\U0001F321 Температура котла: " + Req_Temp1  + " °C \n";

    String welcome = "Привет, " + from_name + " (" + chat_id + ")" + "! \n";
    welcome += "Могу выполнить следующие команды: \n";
    welcome += "/temperature : показать текущее значение температуры котла \n";
    welcome += "/myid : показать Ваш Telegram ID \n";
    welcome += "/help : помощь (список команд) \n";
    welcome += "/closemenu : скрыть меню с кнопками \n";
    welcome += "/showmenu : показать меню с кнопками \n";
    welcome += "/setpoint : изменить значение уставки (по умолчанию 40 °C) \n";
    welcome += "/hysteresis : изменить значение гистерезиса (по умолчанию 0,5 °C) \n";
    welcome += "/offset : изменить значение смещения (по умолчанию 0 °C) \n";
    welcome += "/default : сбросить все параметры на начальные значения \n";
    welcome += "/hardreset : перезагрузка ESP \n";
    welcome += "/info : полная информация \n";
    welcome += "/update : обновление прошивки прибора (можно просто отправить боту файл прошивки) \n";

    String help = "Список команд: \n";
    help += "/othercommands : список дополнительных команд \n";
    help += "/showmenu : показать меню с кнопками \n";
    help += "/closemenu : скрыть меню с кнопками \n";
    help += "/temperature : показать текущее значение температуры котла \n";
    help += "/setpoint : изменить значение уставки (по умолчанию 40 °C) \n";
    help += "/hysteresis : изменить значение гистерезиса (по умолчанию 0,5 °C) \n";
    help += "/offset : изменить значение смещения (по умолчанию 0 °C) \n";
    help += "/info : полная информация \n";
    help += "/update : обновление прошивки прибора (можно просто отправить боту файл прошивки) \n";
    help += "/hardreset : перезагрузка ESP \n";

    String otherCommand1 = "Список дополнительных команд: \n";
    otherCommand1 += "/start : регистрация (не требуется) \n";
    otherCommand1 += "/myid : показать Ваш Telegram ID \n";
    otherCommand1 += "/help : помощь (список команд) \n";
    otherCommand1 += "/default : сбросить все параметры на начальные значения \n";
    otherCommand1 += "/startapn : перевести ESP в режим точки доступа \n";
    otherCommand1 += "/filelist : список файлов в ESP \n";
    otherCommand1 += "/getconfig : получить конфиг. файл с ESP \n";
    otherCommand1 += "/addresdt : получить адреса подключенных датчиков \n";
    otherCommand1 += "/esprebootinterval : периодическая перезагрузка (дней) \n";
    otherCommand1 += "/esprebootperiodoff : вкл/откл период перезагрузку \n";
    otherCommand1 += "/uploadfile : загрузить файл в ESP \n";
    String otherCommand2 = "/ledon : включить встроенный светодиод \n";
    otherCommand2 += "/ledoff : выключить встроенный светодиод \n";
    otherCommand2 += "/ledstate : состояние встроенного светодиода \n";
    otherCommand2 += "/displayonoff : вкл/выкл дисплей \n";
    otherCommand2 += "/getimage : изображение распиновки ESP \n";
    otherCommand2 += "/timeonesp: текущие дата и время на ESP \n";
    otherCommand2 += "/freememoryonesp : состояние памяти \n";
    otherCommand2 += "/regiontime: смена часового пояса \n";
    otherCommand2 += "/ignortrevoga : вк/выкл сообщений о достижении уставки \n";
    otherCommand2 += "/ignorfault : вк/выкл сообщений о неисправности датчика \n";
    otherCommand2 += "/ignorpovestka : вк/выкл сообщений о включении ESP \n";

    String param = "Текущее значение уставки: " + String(setpoint) + " °C;\n";
    param += "Текущее значение гистерезиса: " + String(hysteresis) + " °C;\n";
    param += "Текущее значение смещения: " + String(valueOffset) + " °C;\n";
    param += "Имя точки доступа: " + String(espSSID) + "\n";
    param += "Состояние встроенного светодиода: ";
    param += (digitalRead(ledPin)) ? "выключен; \n" : "включен; \n";
    param += "Сообщения на дисплее: ";
    param += bDisplayOn ? "включены \n" : "выключены \n";
    param += "Сообщения о срабатывании уставки: ";
    param += ignorTrevoga ? "выключены\n" : "включены \n";
    param += "Сообщения о неисправности датчика: ";
    param += ignorFault ? "выключены\n" : "включены \n";
    param += "Сообщения о включении ESP: ";
    param += ignorPovestka ? "выключены \n" : "включены \n";
    param += "ESP перезагружается раз в " + String(rebootInterval) + " дней \n";
    param += "Периодическая перезагрузка: ";
    param += flag_reboot ? "включена \n" : "выключена \n";
    param += "Часовой пояс GMT ";
    param += timeZoneX < 0 ? "" : "+" + String(timeZoneX) + " \n";

    String info1 = "Ваш логин: " + from_name + ";\n";
    info1 += "Ваш телеграм ID: " + chat_id + ";\n";
    info1 += "Мониторинг: https://open-monitoring.online/public/scene/4045/ \n";
    info1 += "Устройство в работе. В его составе:\n";
    info1 += "Espressif ESP8266 NodeMCU v3 (ESP-12E) WiFi Devkit, USB-UART CH340;\n";
    info1 += "Цифровой датчик температуры DallasTemperature DS18B20 (−55 … +125 °C, погрешность измерения: 0.5°C, IP20);\n";
    info1 += "Средний вывод дачика (шина) подключен на D1, два других между D4 и D5 (+ на 3V, - на G), либо на любые другие 3V+ и G-; \n";
    info1 += "При необходимости можно подключить дисплей TM-1637: VCC, GND, DIO, CLK на 3V+, G-, D5, D6 соответственно. \n";
    String info2 = "Для доступа к вэб-интерфейсу обновления ESP8266 перейдите в интернет-браузере по ссылке: \n";
    info2 += "http://esp8266upd.local/update \n";
    info2 += "Или: http://" + espIP + "/update \n";
    info2 += "Логин: admin; Пароль: admin \n";
    info2 += "При первом включении, если не будет обнаружена сохраненная сеть, ESP создаст точку доступа Wi-Fi с именем ESP8266AP и паролем 123456789. ";
    info2 += "Необходимо будет подключиться к ней открыть интернет-браузер и ввести там http://esp8266.local/ или http://192.168.4.1/ и ";
    info2 += "настроить доступ к Wi-Fi (Configure WiFi), после чего нажать на кнопку Exit, ESP перезагрузится, подключится к Wi-Fi и перейдёт в ";
    info2 += "нормальный режим работы. Для принудительного перевода ESP в режим точки доступа удерживайте кнопку \"Flash\" до тех пор, пока светодиод ";
    String info3 = "не начнет медленно мигать (если в течении 60 секунд не произойдет подключения, ESP снова вернётся в режим нормальной работы) \n";
    info3 += "Текущее значение температуры: " + Req_Temp1 + " °C; \n";
    info3 += param;
    info3 += "ПО: v. " + String(VERSION_PO) + ".";


    if (command == "Смещ" or command == "/offset") {                        // Калибровка датчика (смещение)
        // Устанавливаем флаг ожидания нового значения
        waitingForValueOffs = true;
        bot.sendMessage("Введите новое значение смещения (по умолчанию 0), текущее значение: " + String(valueOffset), chat_id);
    } else if (waitingForValueOffs) {                // Меняем смещение (ответ пользователя)
        command.replace(",", ".");
        waitingForValueOffs = false;
        if (isFloat(command)) {
            valueOffset = command.toFloat();
            // valueOffset = fabs(valueOffset);
            saveValues();
            bot.sendMessage("Значение смещения изменено, текущее значение: " + String(valueOffset), chat_id);
        } else {
            bot.sendMessage("Введено недопустимое значение, повторите команду. Примеры допустимых значений: - 3; 0; 0.5; 0,17; 3)", chat_id);
        }
    } else if (command == "/start") {               // Приветственное сообщение (регистрация пользователя)
        bot.sendMessage(welcome, chat_id);
    } else if (command == "/default") {             // Приветственное сообщение (регистрация пользователя)
        setpoint = defsetpoint;
        hysteresis = defhysteresis;
        valueOffset = defValueOffset;
        bDisplayOn = false;
        ignorTrevoga = false;
        ignorFault = false;
        ignorPovestka = false;
        bLedState = true;
        flag_reboot = true;
        timeZoneX = deftimeZoneX;
        rebootInterval = defValuerebootInt;
        saveValues();
        bot.sendMessage("Установлены значения по умолчанию: \n" + param, chat_id);
    } else if (command == "/closemenu") {           // Закрыть меню с кнопками
        bot.closeMenu(chat_id);
    } else if (command == "/showmenu") {            // Показать меню с кнопками
        bot.showMenu(botMenu, chat_id);
    } else if (command == "Info" or command == "/info") {    // Полная информация об устройстве и параметрах
        bot.sendMessage(info1, chat_id);
        bot.sendMessage(info2, chat_id);
        bot.sendMessage(info3, chat_id);
    } else if (command == "/help" or command == "Help") {   // Список команд
        bot.sendMessage(help, chat_id);
    } else if (command == "/othercommands") {       // Список дополнительных команд
        bot.sendMessage(otherCommand1, chat_id);
        bot.sendMessage(otherCommand2, chat_id);
    } else if (command == "/clearsettings") {       // Удаление настроек из файла settings.txt
        clearSettingsInFile();
        bot.sendMessage("Файл настроек очищен!", chat_id);
    } else if (command == "/freememoryonesp") {       // Удаление настроек из файла settings.txt
        bot.sendMessage("Память ESP: " + String(ESP.getFreeHeap()) + " из 81920 байт\n (" + String(system_get_free_heap_size()) + ")", chat_id);
    } else if (command == "/timeonesp") {           // Дата и время на ESP
        bot.sendMessage("Текущая дата и время на ESP:\n" + dateAndTimeNow() + "\nДля смены часового пояса отправьте команду /regiontime", chat_id);
    } else if (command == "/regiontime") {          // Смена часового пояса на ESP
        waitingForGMT = true;
        bot.sendMessage("Отправьте значение в формате GMT (например 7 или -9, по умолчанию 3 для времени МСК), текущее значение: " + String(timeZoneX), chat_id);
    } else if (waitingForGMT) {                     // Ожидание ввода GMT от пользователя
        waitingForGMT = false;
        if (isInteger(command)) {
            timeZoneX = command.toInt();
            timeOffsetESP();
            bot.sendMessage("Часовой пояс изменён, текущее значение: GMT " + String(timeZoneX) + " (" + dateAndTimeNow() + ")", chat_id);
            saveValues();
        } else {
            bot.sendMessage("Введено неверное значение, повторите команду /regiontime", chat_id);
        }
    } else if (command == "Гист" or command == "/hysteresis") { // Меняем гистерезис
        // Устанавливаем флаг ожидания нового значения
        waitingForValueHys = true;
        bot.sendMessage("Введите новое значение гистерезиса (по умолчанию 0.5), текущее значение: " + String(hysteresis), chat_id);
    } else if (waitingForValueHys) {                // Меняем гистерезис (ответ пользователя)
        command.replace(",", ".");
        waitingForValueHys = false;
        if (isFloat(command)) {
            hysteresis = command.toFloat();
            hysteresis = fabs(hysteresis);
            saveValues();
            bot.sendMessage("Гистерезис изменён, текущее значение: " + String(hysteresis), chat_id);
        } else {
            bot.sendMessage("Введено недопустимое значение, повторите команду. Примеры допустимых значений: 0; 0.5; 0,17; 3)", chat_id);
        }
    } else if (command == "/setpoint" or command == "Уст") {      // Меняем уставку
        // Устанавливаем флаг ожидания нового значения
        waitingForValueUst = true;
        bot.sendMessage("Введите новое значение уставки (по умолчанию 40), текущее значение: " + String(setpoint), chat_id);
    } else if (waitingForValueUst) {                // Меняем уставку (ответ пользователя)
        command.replace(",", ".");
        waitingForValueUst = false;
        if (isFloat(command)) {
            setpoint = command.toFloat();
            // setpoint = fabs(setpoint);
            saveValues();
            bot.sendMessage("Уставка изменена, текущее значение: " + String(setpoint), chat_id);
        } else {
            bot.sendMessage("Введено недопустимое значение, повторите команду. Примеры допустимых значений: -11.26; 0; 0.5; 22,17; 40", chat_id);
        }
    } else if (command == "/startapn") {            // Меняем уставку
        // Устанавливаем флаг ожидания нового значения
        bStartAPN = true;
        bot.sendMessage("Плата ESP переведена в режим точки доступа.", chat_id);
    } else if (command == "/monitoring") {            // Меняем уставку
        // Устанавливаем флаг ожидания нового значения
        bot.sendMessage("Мониторинг: https://open-monitoring.online/public/scene/1234/", chat_id);
    } else if (command == "Темпер" or command == "/temperature") {  // текущее значение температуры котла
        bot.sendMessage(temperature, chat_id);
    } else if (command == "/myid") {                // ID пользователя
        bot.sendMessage(chat_id, chat_id);
    } else if (command == "/hardreset") {           // перезапуск ESP8266
        bot.sendMessage("ПЕРЕЗАГРУЖАЮСЬ...\n", chat_id);
        saveValues();
        delay(1000);        //ждем 1сек
        bot.tickManual();   //пропускаем один тик для того чтобы сообщение указалось прочитанным и плата не ушла в бесконечную перезагрузку
        ESP.restart();
    } else if (command == "/update") {              // обновление прошивки
        waitingForFileUpdate = true;
        bot.sendMessage("Отправьте боту файл прошивки", chat_id);
    } else if (msg.OTA or waitingForFileUpdate) {   // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        waitingForFileUpdate = false;
        if (msg.OTA) {
            bot.tickManual();   //пропускаем один тик для того чтобы сообщение указалось прочитанным и плата не ушла в бесконечную перезагрузку
            bot.update();
        } else {
            bot.sendMessage("Это не прошивка, повторите команду!", chat_id);
        }
    } else if (command == "/esprebootinterval") {   // изменение интервала периодической перезагрузки ESP
        waitingForESPRebootInt = true;
        bot.sendMessage("С какой периодичностью (дней) перезагружать ESP (по умолчанию 30), текущее значение: " + String(rebootInterval), chat_id);
    } else if (waitingForESPRebootInt) {            // ожидание ответа пользователя (дни между перезагрузками)
        command.replace(",", ".");
        waitingForESPRebootInt = false;
        if (isInteger(command)) {
            if (command.toInt() == 0) {
                bot.sendMessage("Введено недопустимое значение, повторите команду. Примеры допустимых значений: 1; 5; 7; 14...)", chat_id);
            } else {
                rebootInterval = command.toInt();
                rebootInterval = fabs(rebootInterval);
                saveValues();
                bot.sendMessage("ESP будет перезагружаться раз в " + String(rebootInterval) + " дней.", chat_id);
            }
        } else {
            bot.sendMessage("Введено недопустимое значение, повторите команду. Примеры допустимых значений: 1; 5; 7; 14...)", chat_id);
        }
    } else if (command == "/esprebootperiodoff") {   // вкл/выкл периодической перезагрузки ESP
        if (flag_reboot) {  
            flag_reboot = false;
            bot.sendMessage("ESP больше не будет перезагружаться через заданное время! Чтобы включить, повторите команду.", chat_id);
        } else {
            flag_reboot = true;
            bot.sendMessage("Включена периодическая перезагрузка ESP раз в 7 дней", chat_id);
        }
        saveValues();
    } else if (command == "/ledonoff") {               // включение светодиода
        if (bLedState) {
            bot.sendMessage("Светодиод включен", chat_id);
            // Светодиод включен
            bLedState = LOW; // HIGH for ESP8266
            digitalWrite(ledPin, bLedState);
        } else {
            bot.sendMessage("Светодиод выключен", chat_id);
            // Светодиод выключен
            bLedState = HIGH;
            // LOW for ESP8266
            digitalWrite(ledPin, bLedState);
        }
        saveValues();
    } else if (command == "/displayonoff") {              // отключение светодиода
        if (bDisplayOn) {
            bot.sendMessage("Дисплей выключен", chat_id);
            bDisplayOn = false;
        } else {
            bot.sendMessage("Дисплей включен", chat_id);
            bDisplayOn = true;
        }
        saveValues();
    } else if (command == "/ledstate") {            // состояние светодиода
        // if (digitalRead(ledPin)) {
        //     bot.sendMessage("На ESP8266 cветодиод выключен", chat_id); // Светодиод включен (ОС)
        // } else {
        //     bot.sendMessage("На ESP8266 cветодиод включен", chat_id); // Светодиод выключен (ОС)
        // }
        bot.sendMessage("На ESP8266 cветодиод " + ledStateS(), chat_id); // Светодиод состояние (ОС)
    } else if (command == "/ignortrevoga") {        // игнорировать достижение уставки
        if (ignorTrevoga) {  
            ignorTrevoga = false;
            bot.sendMessage("Оповещение о достижении уставки включено!", chat_id);
        } else {
            ignorTrevoga = true;
            bot.sendMessage("Вам больше не будут приходить сообщения о достижении уставки", chat_id);
        }
        saveValues();
    } else if (command == "/ignorfault") {        // игнорировать неисправность датчика
        if (ignorFault) {  
            ignorFault = false;
            bot.sendMessage("Оповещение о неисправности датчика включено!", chat_id);
        } else {
            ignorFault = true;
            bot.sendMessage("Вам больше не будут приходить сообщения о неисправности датчика", chat_id);
        }
        saveValues();
    } else if (command == "/ignorpovestka") {       // не уведомлять о включении ESP
        if (ignorPovestka) {  
            ignorPovestka = false;
            bot.sendMessage("Оповещение о включении ESP включено!", chat_id);
        } else {
            ignorPovestka = true;
            bot.sendMessage("Вам больше не будут приходить сообщения о включении ESP", chat_id);
        }
        saveValues();
    } else if (command == "/addresdt") {            // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        printAddressX();
    } else if (command == "/getconfig") {            // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        File file = LittleFS.open("/config.txt", "r");
        if (!file) {
            Serial.println("Failed to open file for reading");
            return;
        }
        bot.sendFile(file, FB_DOC, "config.txt", chat_id);
    } else if (command == "/getimage") {            // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        File file1 = LittleFS.open("/ESPConfigPortal.png", "r");
        File file2 = LittleFS.open("/ESP8266pinout.jpg", "r");
        if (!file1) {
            bot.sendMessage("Файл ESPConfigPortal.png отсутствует!", chat_id);
            Serial.println("Failed to open file for reading");
            //return;
        } else {
            bot.sendMessage("Вид конфигурационного портала ESP:", chat_id);
            bot.sendFile(file1, FB_PHOTO, "ESPConfigPortal.png", chat_id);
            file1.close();
        }
        if (!file2) {
            bot.sendMessage("Файл ESP8266pinout.jpg отсутствует!", chat_id);
            Serial.println("Failed to open file for reading");
            //return;
        } else {
            bot.sendMessage("Распиновка ESP8266:", chat_id);
            bot.sendFile(file2, FB_PHOTO, "ESPConfigPortal.png", chat_id);
            file2.close();
        }
    } else if (command == "/filelist") {            // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        String fileList = listFiles();
        bot.sendMessage(fileList, chat_id);
    } else if (command == "/uploadfile") {            // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
        waitingForFileSend = true;
        bot.sendMessage("Отправьте файл, который необходимо сохранить в памяти ESP (не больше 500Кб)", chat_id);
    } else if (waitingForFileSend) {
        waitingForFileSend = false;
        // Получение файла
        if (msg.isFile) {                           // это файл
            Serial.print("Downloading ");
            Serial.println(msg.fileName);
            String path = '/' + msg.fileName;       // вида /filename.xxx
            bool bFile = false;
            File file = LittleFS.open(path, "r");
            if (file) {
                bFile = true;
                Serial.println("Failed to open file for reading");
            }
            file.close();
            File f = LittleFS.open(path, "w");      // открываем для записи
            bool status = bot.downloadFile(f, msg.fileUrl);
            Serial.println(status ? "OK" : "Error");
            if (status) {
                if (bFile) {
                    bot.sendMessage("Файл с таким именем уже был и успешно перезаписан в ESP, проверьте список файлов командой /filelist", chat_id);
                } else {
                    bot.sendMessage("Файл успешно сохранён в ESP, проверьте список файлов командой /filelist", chat_id);
                }
            } else {
                bot.sendMessage("При сохранении произошла ошибка, файл не сохранён!", chat_id);
            }
        } else {                                    // это не файл
            bot.sendMessage("Это не файл, повторите команду", chat_id);
        }
    } else {
        bot.sendMessage("Такой команды я не знаю!", chat_id);
    }
    // обновить, если файл имеет нужную подпись и прислал известный человек (админ)
    //if (msg.OTA && command == "update" && msg.chatID == USER_ID_ADM) bot.update();
}

void setupTGBot() {
    //Wire.begin();
    //display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // Указываем адрес дисплея
    //display.clearDisplay(); // Очищаем дисплей
    //display.setTextSize(1); // Устанавливаем размер шрифта
    //display.setTextColor(WHITE); // Цвет фона
    //display.display();
    pinMode(ledPin, OUTPUT);
    pinMode(A0, INPUT);
    digitalWrite(ledPin, bLedState);
    bot.setChatID(String(USER_ID) + "," + String(USER_ID_ADM)); // передать "" (пустую строку) чтобы отключить проверку
    bot.attach(newMsg);
    // показать юзер меню (\t - горизонтальное разделение кнопок, \n - вертикальное
    bot.showMenu(botMenu);
    if (!ignorPovestka) bot.sendMessage("ESP запущен и готов к работе!", USER_ID);
    bot.sendMessage("ESP запущен и готов к работе!", USER_ID_ADM);
}

void resetWaiting() {
    if (waitingForValueUst or waitingForValueHys or waitingForValueOffs or waitingForFileSend or waitingForFileUpdate or waitingForGMT or waitingForESPRebootInt) {
        if (resetFlags(60)) {
            waitingForValueUst = false;
            waitingForValueHys = false;
            waitingForValueOffs = false;
            waitingForFileSend = false;
            waitingForFileUpdate = false;
            waitingForGMT = false;
            waitingForESPRebootInt = false;
            bot.sendMessage("Жаль, но я не дождался от вас ответа (прошло больше минуты), пожалуйста, повторите команду", USER_ID);
        }
    }
}

void loopTGBot() {
    resetWaiting();
    bot.tick();
}

