//#include <Arduino.h>

// #pragma once
// #include <HardwareSerial.h>
// #include <ETH.h>

// extern const char* host;
// extern const char* streamId;
// extern const char* privateKey;
// extern const unsigned long send_interval;
// extern const int httpPort;

unsigned long timeout;
unsigned long currentMillis;
unsigned long previousMillis = 0;

//*-- Параметры полученные при регистрации на http://open-monitoring.online
const char* host = "open-monitoring.online";        // Адрес сервера (не менять)
const char* streamId   = "1234";                    // ID                         (!)
const char* privateKey = "LkYUU7";                  // Код доступа                (!)
extern const unsigned long send_interval = 61000;   // Периодичность отправки пакетов на сервер (не менее 60 сек)

boolean flag_1Send = true; // Флаг первой посылки
String line = "";
String urlDeb = "";

/* ***************************************************************************************************************** */

void loopDataSend() {
  while (Serial.available()) Serial.read();
  Serial.print("connecting to ");
  Serial.println(host);
  // Используем класс WiFiClient для создания TCP-соединений
  if (!espClient.connect(host, httpPort)) {
    Serial.println("connection failed");
    return;
  }
  // Создаем URI для отправки на сайт
  //http://open-monitoring.online/get?cid=1234&key=LkYUU7&p1=ЗНАЧ1&p2=ЗНАЧ2&p3=ЗНАЧ3
  String url = "";
  url += "/get?cid=";
  url += streamId;
  url += "&key=";
  url += privateKey;
  if (sendTemp1) {
    url += "&p1=";
    url += Req_Temp1;
  }
  if (sendTemp2) {
    url += "&p2=";
    url += Req_Temp2;
  }
  if (sendTemp3) {
    url += "&p3=";
    url += Req_Temp3;
  }

  Serial.print("Requesting URL: ");
  Serial.println(url);
  espClient.print(String("GET ") + url + " HTTP/1.1\r\n" +
                "Host: " + host + "\r\n" +
                "Connection: open\r\n\r\n");
  delay(1000);                          //ждем 1сек
  timeout = millis();
  while (espClient.available() == 0) {
    if (millis() - timeout > 5000) {
      Serial.println(">>> Client Timeout !");
      espClient.stop();
      return;
    }
  }
  // Прочитать все строки ответа сервера и вывести их на последовательный порт
  while (espClient.available()) {
    line = espClient.readStringUntil('\r');
    if (line.length() < 16 ) {
      Serial.print(line);
    }
    yield();
  }
  Serial.println();
  Serial.println("closing connection");
  Serial.println();
}

void loopDataSendX() {
  currentMillis = millis();
  if ( (currentMillis - previousMillis) >= send_interval || flag_1Send == true ) {
    previousMillis = currentMillis;
    flag_1Send = false;                 // Опускаем флаг первой отправки
    loopDataSend();                     // Отправка данных на сервер
    Serial.println("Otpravleno!!!");
    Serial.println(urlDeb);
  }
}