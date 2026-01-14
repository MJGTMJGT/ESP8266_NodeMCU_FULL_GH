// #pragma once


// Провод данных подключен к GPIO15 DS18B20
#define ONE_WIRE_BUS D1
// Установа экземпляра oneWire для связи с устройством OneWire
OneWire oneWire(ONE_WIRE_BUS);
// Передаём ссылку на oneWire датчику температуры Dallas
DallasTemperature sensors(&oneWire);
// 28 56 2A 34 0 0 0 81
DeviceAddress sensor1 = { 0x28,	0x56,	0x2A,	0x34,	0x0,	0x0,	0x0,	0x81 };
DeviceAddress sensor2 = { 0x28,	0x47,	0x79,	0x5D,	0x0,	0x0,	0x0,	0x35 };
DeviceAddress sensor3 = { 0x28,	0x61,	0x64,	0x34,	0x29,	0x3F,	0xED,	0x99 };

int iDelayTemp = 50;      //задержка в мс после ответа каждого датчика

// extern DeviceAddress sensor1;

// Функция вывода адреса датчика 
void printAddress(DeviceAddress deviceAddress, int k) {
  String devAddr = "";
  String devAddrHEX = "";
  String temp = "";
  for (uint8_t i = 0; i < 8; i++) {
    temp = String(deviceAddress[i], HEX);
    devAddr = (devAddr == "" ? "0x" : "") + devAddr + (devAddr == "" ? "" : ", 0x") + deviceAddress[i];
    devAddrHEX = devAddrHEX + (devAddrHEX == "" ? "" : " ") + (deviceAddress[i] < 16 ? "0" + temp : temp);
  }
  Serial.print(devAddrHEX); // Выводим адрес датчика в HEX формате
  bot.sendMessage("Датчик " + String(k + 1) + ": " + devAddrHEX + " (" + devAddr + ")", USER_ID_ADM);
}

void printAddressX() {
  for (int i = 0; i < deviceCount; i++)
  {
    printAddress(temperatureSensors[i], i); // Выводим название датчика
    Serial.print(": ");
    Serial.println(sensors.getTempC(temperatureSensors[i])); // Выводим температуру с датчика
    Serial.print(" °C\n");
  }
  // for (int i = 0; i < deviceCount; i++) printAddress(temperatureSensors[i], i); // Выводим название датчика
}

// Поиск адресов датчков (printAddress)
void request_TempX() {
  byte i;
  byte addr[8];
  
  if (!oneWire.search(addr)) {
    Serial.println(" No more addresses.");
    Serial.println();
    oneWire.reset_search();
    delay(250);
    return;
  }

  Serial.print(" ROM =");
  for (i = 0; i < 8; i++) {
    Serial.write(' ');
    Serial.print(addr[i], HEX);
    //bot.sendMessage("Датчик " + (String) + ": " + String(addr[i]), USER_ID_ADM);
  }
  //for (int i = 0; i < deviceCount; i++) printAddress(temperatureSensors[i]); // Выводим название датчика
}



void setupTemp() {
  sensors.begin();
  deviceCount = sensors.getDeviceCount(); // Получаем количество обнаруженных датчиков
  for (uint8_t index = 0; index < deviceCount; index++) sensors.getAddress(temperatureSensors[index], index);
  sensors.requestTemperatures();
  Serial.println("Всего датчиков: " + String(deviceCount));
}



void loopTemp() {
  //Serial.print("Requesting temperatures...");
  sensors.requestTemperatures(); // Send the command to get temperatures
  //Serial.println("DONE");
  
  if (sendTemp1) {
    //Req_Temp1 = sensors.getTempC(sensor1);                // получаем температуру с конкретного датчика по адресу
    Req_Temp1 = sensors.getTempC(temperatureSensors[0]);    // для одного датчика на шине (без адреса)
    flReq_Temp1 = Req_Temp1.toFloat() + valueOffset;
    Req_Temp1 = String(flReq_Temp1);
    //Serial.println("Sensor 1(*C): " + String(sensors.getTempC(sensor1)));
    //Serial.println("Sensor 1(*F): " + String(sensors.getTempF(sensor1)));
    delay(iDelayTemp);
  } else {
    Req_Temp1 = "0";
  }

  if (sendTemp2) {
    Req_Temp2 = sensors.getTempC(sensor2);
    delay(iDelayTemp);
  } else {
    Req_Temp2 = "0";
  }

  if (sendTemp3) {
    Req_Temp3 = sensors.getTempC(sensor3);
    delay(iDelayTemp);
  } else {
    Req_Temp3 = "0";
  }

  //delay(2000);
}






