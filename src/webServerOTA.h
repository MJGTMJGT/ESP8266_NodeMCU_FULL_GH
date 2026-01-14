//#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include <ESP8266mDNS.h>
#include <DNSServer.h>

const char* hostupdX = "esp8266";

ESP8266WebServer webServer(80);
ESP8266HTTPUpdateServer httpUpdater;

void handleRoot() {
  String html = "<html lang=\"ru\">"
    "<head>"
    "<meta charset = \"utf-8\">"
    "<meta name='viewport' content='width=device-width, initial-scale=1.0'/>"
    "<title>AP ESP8266 AJAX WEBSERVER</title>"
    "<style type=\"text/css\">"
    ".button {"
        "background-color: #4CAF50;" /* Green */
        "border: none;"
        "color: white;"
        "border-radius: 6px;"
        "padding: 12px 24px;"
        "text-align: center;"
        "text-decoration: none;"
        "display: inline-block;"
        "font-size: 15px;}"
    ".button:hover, .button:visited {"
        "font-weight: bold; "
        "color: black;}"
    "</style>"
    "</head>"
    "<body><h1>Выбор Wi-Fi сети</h1><form action=\"/connect\" method=\"POST\">";
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; ++i) {
    html += "<input type=\"radio\" name=\"ssid\" value=\"" + String(WiFi.SSID(i)) + "\">" + WiFi.SSID(i) + "<br>";
  }
  html += "Пароль: <input type=\"password\" name=\"password\"><br>";
  html += "<input type=\"submit\" value=\"Подключиться\"><br><br><br>";
  html += "<h1>Температура котла: " + Req_Temp1 + " °C";
  html += "<br>";
  html += "Состояние светодиода: " + ledStateS();
  html += "<br>";
  html += "<br>";
  html += "<h1>Навигация</h1>"
            "<a href=\"/download\" class=\"button\">Скачать файлы</a>"
            "<a href=\"/update\" class=\"button\">Обновить прошивку</a>";
  html += "<br>";
  html += "<br></h1>";
  html += "</form></body></html>";
  webServer.send(200, "text/html", html);
}

// Страница для ввода логина и пароля
const char* loginPage = R"(
<!DOCTYPE html>
<html lang=\"ru\">
<head>
    <title>Login</title>
</head>
<body>
    <h2>Enter Login Credentials</h2>
    <form action="/update" method="POST">
        <label for="username">Username:</label><br>
        <input type="text" id="usernameUpd" name="username"><br>
        <label for="password">Password:</label><br>
        <input type="password" id="passwordUpd" name="password"><br><br>
        <input type="submit" value="Submit">
    </form>
</body>
</html>
)";

// Страница обновления прошивки
void handleUpdate() {
    String usernameUpd = webServer.arg("usernameUpd");
    String passwordUpd = webServer.arg("passwordUpd");

    // Проверка логина и пароля
    if (usernameUpd == "admin" && passwordUpd == "admin") {
        webServer.send(200, "text/html", "Firmware update page (not implemented)");
    } else {
        webServer.send(403, "text/html", "Access denied");
    }
}

void handleConnect() {
  digitalWrite(ledPin, HIGH);
  webServer.send(200, "text/html", "<html lang=\"ru\">"
  "<head>"
    "<meta charset = \"utf-8\">"
    "<meta name='viewport' content='width=device-width, initial-scale=1.0'/>"
    "<title>AP ESP8266 AJAX WEBSERVER</title>"
    "<style type=\"text/css\">"
    ".button {"
        "background-color: #4CAF50;" /* Green */
        "border: none;"
        "color: white;"
        "border-radius: 6px;"
        "padding: 12px 24px;"
        "text-align: center;"
        "text-decoration: none;"
        "display: inline-block;"
        "font-size: 15px;}"
    ".button:hover, .button:visited {"
        "font-weight: bold; "
        "color: black;}"
    "</style>"
    "</head>"
  "<body><h1>Подключено!</h1><p>IP адрес: " + WiFi.localIP().toString() + "</p></body></html>");
}

void handleDownloadPage() {
    String page = "<html lang=\"ru\"><meta charset = \"utf-8\"><body><h1>Список файлов</h1><ul>";
    // Получение списка файлов
    Dir dir = LittleFS.openDir("/");
    while (dir.next()) {
        String fileName = dir.fileName();
        page += "<li><a href=\"/download?file=" + fileName + "\">" + fileName + "</a> ";
        fileName != "config.txt" ? page += "<a href=\"/delete?file=" + fileName + "\"><button>Удалить</button></a></li>" : "<a href=\"/download?file=" + fileName + "\"><button>Скачать</button></a></li>";
    }
    page += "<a href=\"/download?file=settings.txt\" class=\"button\" download>Скачать config.txt</a>";
    page += "</ul></body></html>";
    webServer.send(200, "text/html", page);
}

// Обработка запроса на скачивание файла
// void handleFileDownload() {
//     if (webServer.hasArg("file")) {
//         String fileName = webServer.arg("file");
//         if (LittleFS.exists(fileName)) {
//             File file = LittleFS.open(fileName, "r");
//             webServer.streamFile(file, "application/octet-stream");
//             file.close();
//         } else {
//             webServer.send(404, "text/plain", "Файл не найден");
//         }
//     } else {
//         webServer.send(400, "text/plain", "Не указан файл");
//     }
// }

// Обработка запроса на скачивание файла
// void handleFileDownload() {
//   if (webServer.hasArg("file")) {
//     String fileName = webServer.arg("file");
//     if (LittleFS.exists(fileName)) {
//       File file = LittleFS.open(fileName, "r");
//       webServer.setContentLength(file.size());
//       webServer.sendHeader("Content-Disposition", "attachment; filename=\"" + fileName + "\"");
//       webServer.send(200, "application/octet-stream", file.readString());
//       file.close();
//     } else {
//       webServer.send(404, "text/plain", "Файл не найден");
//     }
//   } else {
//     webServer.send(400, "text/plain", "Не указан файл");
//   }
// }

// Обработка запроса на скачивание файла
void handleFileDownload() {
  if (webServer.hasArg("file")) {
    String fileName = webServer.arg("file");
    if (LittleFS.exists(fileName)) {
      File file = LittleFS.open(fileName, "r");
      webServer.setContentLength(file.size());
      webServer.sendHeader("Content-Disposition", "attachment; filename=\"" + fileName + "\"");
      webServer.send(200, "application/octet-stream", "");
      
      // Отправка содержимого файла
      while (file.available()) {
        webServer.sendContent(file.readStringUntil('\0'));
      }
      file.close();
    } else {
      webServer.send(404, "text/plain", "Файл не найден");
    }
  } else {
    webServer.send(400, "text/plain", "Не указан файл");
  }
}

// Обработка запроса на удаление файла
void handleFileDelete() {
  if (webServer.hasArg("file")) {
    String fileName = webServer.arg("file");
    if (LittleFS.exists(fileName)) {
      LittleFS.remove(fileName);
      webServer.send(200, "text/plain", "Файл удален: " + fileName);
    } else {
      webServer.send(404, "text/plain", "Файл не найден");
    }
  } else {
    webServer.send(400, "text/plain", "Не указан файл");
  }
}

void setupWebServerOTA() {
  // Запускаем mDNS
  MDNS.addService("http", "tcp", httpPort);       // 80 порт
  if (!MDNS.begin(hostupdX)) { // http://esp8266.local
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("mDNS responder started");
  // Настраиваем обновление прошивки
  httpUpdater.setup(&webServer);
  // Запускаем веб-сервер
  webServer.begin();
  Serial.println("Веб-сервер запущен");
  // Настраиваем веб-сервер
  webServer.on("/", handleRoot);
  webServer.on("/connect", handleConnect);
  webServer.begin();
  Serial.println("Веб-сервер запущен");

  // Инициализация файловой системы LittleFS
  initSPIFS();
  // Обработка запроса на страницу /download
  webServer.on("/download", HTTP_GET, handleDownloadPage);
  webServer.on("/delete", HTTP_GET, handleFileDelete);           // Обработка удаления файла
}

void loopWebServerOTA() {
    if (bWebServOTA) {
        MDNS.update();
        webServer.handleClient();                                  // Обрабатываем входящие запросы
    } else {
        // webServer.close();
        // webServer.stop();
    }
    
}

void stopWebServer() {
  webServer.close();
  webServer.stop();
}


// void setup() {
//     if (!LittleFS.begin()) {
//         Serial.println("Failed to mount file system");
//         return;
//     }
//     server.on("/download", HTTP_GET, []() {
//         String path = "/your_file.txt"; // Укажите путь к файлу
//         File file = SPIFFS.open(path, "r");
//         if (!file) {
//             server.send(404, "text/plain", "File not found");
//             return;
//         }
//         server.streamFile(file, "text/plain");
//         file.close();
//     });
// }

