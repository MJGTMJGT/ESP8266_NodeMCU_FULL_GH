
#define GPIO1 D1                    // пин для ds18b20
const int ledPin = 2;               // Пин для светодиода 2 (D4 он же LED_BUILTIN)
const int buttonPin = 0;            // Пин для кнопки flash 0 (D3 или GPIO0 он же FLASH_BUTTON_PIN)

int rebootInterval = -500;          // Периодическая перезагрузка ESP (дней)
int defValuerebootInt = 30;         // Периодическая перезагрузка ESP (дней), значение по умолчанию

unsigned long butPressStart = 0;    // Время начала нажатия кнопки
unsigned long waitingAPN = 60000;

DeviceAddress temperatureSensors[5];// Размер массива определяем исходя из количества установленных датчиков
uint8_t deviceCount = 0;            // количество подключенных ds18b20

String Req_Temp1 = "0";             // текущее значение температуры с датчика 1
String Req_Temp2 = "0";             // текущее значение температуры с датчика 2
String Req_Temp3 = "0";             // текущее значение температуры с датчика 3
String user_ssid = "";              // для возможности смены ssid wi-fi
String user_password = "";          // для возможности смены пароля wi-fi
String espIP;                       // храним полученный IP ESP
String espSSID;                     // храним имя точки доступа

float flReq_Temp1 = 0.0;            // текущее значение температуры с датчика 1
float flReq_Temp2 = 0.0;            // текущее значение температуры с датчика 2
float flReq_Temp3 = 0.0;            // текущее значение температуры с датчика 3
float setpoint = -500.0;            // уставка
float defsetpoint = 40.0;           // уставка по умолчанию (заводская дефолтная)
float valueOffset = -500.0;         // смещение (для калибровки датчика)
float defValueOffset = 0.0;         // смещение по умолчанию (заводское дефолтное)
float hysteresis = -500.0;          // гистерезис (чтобы не спамить уведомлениями о срабатывании уставки)
float defhysteresis = 1.0;          // гистерезис по умолчанию (заводской дефолтный)

bool flag_reboot = true;            // флаг вкл/выкл периодической перезагрузки ESP
bool ignorTrevoga = false;          // флаг вкл/выкл сообщений о достижении уставки
bool ignorFault = false;            // флаг вкл/выкл сообщений о неисправности датчика
bool ignorPovestka = false;         // флаг вкл/выкл сообщений о включении ESP
bool apMode = false;                // флаг режима точки доступа
bool buttonPressed = false;         // флаг нажатия кнопки
bool bClearSettingsInFile = false;
boolean bLedState = HIGH;           // состояние светодиода
boolean alarmTemp = false;          // флаг для отслеживания уведомления
boolean sendTemp1 = true;           // флаг отправки данных с 1-го датчика
boolean sendTemp2 = false;          // флаг отправки данных с 2-го датчика
boolean sendTemp3 = false;          // флаг отправки данных с 3-го датчика
boolean bWebServOTA = true;         // вкл/выкл моего вэбсервера, чтобы не конфликтовал с сервером WiFiManager
boolean bStartAPN = false;          // флаг вкл/выкл APN (если true ESP сразу перейдет в режим точки доступа)
boolean bDisplayOn = false;         // вкл/выкл сообщений на дисплее (по умолчанию выкл, можно вкл через бота)


