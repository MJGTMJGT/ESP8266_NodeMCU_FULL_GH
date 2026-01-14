
// Переменные
bool tempAlarm = false;                             // Логика tempAlarm отключается, сообщения alarm не срабатывают (чтобы в пределах гистерезиса не срабатывало уведомление)
bool bGisteresis = true;                            // Флаг для работы гистерезиса
bool sensorFault = false;                           // Флаг состояния неисправности датчика
bool sensorFaultMessageSent = false;                // Флаг однократного вывода сообщения
bool alarmMessagePending = false;                   // Флаг ожидания вывода сообщения
bool faultMessagePending = false;                   // Флаг ожидания вывода сообщения
unsigned long alarmTriggerTime = 0;                 // Время срабатывания alarm
unsigned long faultTriggerTime = 0;                 // Время срабатывания fail


// Границы и параметры
const unsigned long MESSAGE_ALARM_DELAY = 1000;     // Задержка перед выводом сообщения (1 секунда)
const unsigned long MESSAGE_FAULT_DELAY = 15000;    // Задержка перед выводом сообщения (15 секунд)
const float SENSOR_FAULT_THRESHOLD = -80.0;         // Порог неисправности датчика
const float SENSOR_FAULT_HYSTERESIS = 2.0;          // Гистерезис для возврата из неисправности (+1°C)


// void loopNotify() {
//     if (flReq_Temp1 > setpoint + 0.5 * hysteresis) alarmTemp = false;
//     // Проверка на достижение уставки
//     if (flReq_Temp1 <= setpoint && !alarmTemp) {
//         Serial.println("Достигнута уставка: " + String(setpoint) + " °C");
//         if (!ignorTrevoga) bot.sendMessage("❗❗❗Сработала уставка❗❗❗ Температура котла ниже " + String(setpoint) + " °C (" + Req_Temp1 + " °C)", USER_ID);
//         alarmTemp = true; // Устанавливаем флаг уведомления
//     }
// }


void checkSensorFault() {
    // Проверка на неисправность датчика
    if (!sensorFault && flReq_Temp1 < SENSOR_FAULT_THRESHOLD) {
        sensorFault = true;
        faultTriggerTime = millis();  // Записываем время начала неисправности
        faultMessagePending = true;   // Устанавливаем флаг ожидания сообщения
        // if (!sensorFaultMessageSent) {
        //     Serial.println("Sensor Fault Detected! Temperature below -80°C");
        //     sensorFaultMessageSent = true;
        // }
    }
    // Возврат из состояния неисправности с гистерезисом
    else if (sensorFault && flReq_Temp1 >= SENSOR_FAULT_THRESHOLD + SENSOR_FAULT_HYSTERESIS) {
        sensorFault = false;
        faultMessagePending = false;  // Отменяем вывод сообщения, если оно еще не выведено
        //sensorFaultMessageSent = false; // Сбрасываем флаг для возможности повторного вывода
    }
}


void controlMessage() {
    // Управление выводом сообщения о достижении уставки
    if (alarmMessagePending && (millis() - alarmTriggerTime >= MESSAGE_ALARM_DELAY)) {
        Serial.println("Temperature Alarm Triggered!");
        Serial.println("Достигнута уставка: " + String(setpoint) + " °C");
        if (!ignorTrevoga) bot.sendMessage("❗❗❗Сработала уставка❗❗❗ Температура котла ниже " + String(setpoint) + " °C (" + Req_Temp1 + " °C)", String(USER_ID) + "," + String(USER_ID_ADM));
        alarmMessagePending = false;
    }

    // Управление выводом сообщения о неисправности датчика
    if (faultMessagePending && (millis() - faultTriggerTime >= MESSAGE_FAULT_DELAY)) {
        Serial.println(" Датчик неисправен! Текущая температура: " + String(Req_Temp1) + " °C");
        if (!ignorFault) bot.sendMessage((String)"\U000026A0" + " Датчик неисправен! Текущая температура: " + String(Req_Temp1) + " °C", String(USER_ID) + "," + String(USER_ID_ADM));
        faultMessagePending = false;
    }
}


void loopNotify() {
    // Вычисляем границы: TEMP_HALF_RANGE - полный диапазон, делим на 2 для каждой стороны
    // float halfRange = hysteresis / 2.0;                      // Например, 2°C при TEMP_HALF_RANGE = 4°C
    float tempHigh = setpoint + hysteresis;                     // 42°C
    float tempLow = setpoint - hysteresis;                      // 38°C

    checkSensorFault();                                         // проверяем работоспособность датчика

    if (!sensorFault) {  // Логика alarm активна только если датчик исправен
        if (bGisteresis) {
            if (flReq_Temp1 > tempHigh || flReq_Temp1 < tempLow) {
                bGisteresis = false;
            }
            else if (flReq_Temp1 >= setpoint - 0.25 && flReq_Temp1 <= setpoint + 0.25 && !tempAlarm) {
                tempAlarm = true;
                alarmTriggerTime = millis();                    // Записываем время срабатывания alarm
                //Serial.println("Temperature Alarm Triggered!");
                alarmMessagePending = true;                     // Ожидание вывода сообщения
            }
        } else {
            if (flReq_Temp1 <= tempHigh && flReq_Temp1 >= tempLow) {
                bGisteresis = true;
                tempAlarm = false;
                alarmMessagePending = false;                    // Сбрасываем ожидание сообщения
            }
        }
    } else {
        // Если датчик неисправен, сбрасываем alarm и связанные действия
        tempAlarm = false;
        alarmMessagePending = false;
    }
    controlMessage();                               // уведомление при достижении уставки
}
