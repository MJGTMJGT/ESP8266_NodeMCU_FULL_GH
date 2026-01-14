#include <GyverSegment.h>

#define DIO_PIN D5
#define CLK_PIN D6

// объявление дисплея
Disp1637_6 disp(DIO_PIN, CLK_PIN);


uint8_t digs[] = {2, 3, 4, 5, 12, 13, 14, 15};  // пины цифр
uint8_t segs[] = {6, 7, 8, 9, 10, 11, 12, 13};  // пины сегментов
// 8 цифр, дсятичные точки есть, общий катод
// DispBare<8, true, false> disp(digs, segs);

SegRunner run(&disp);
//const char pstr[] PROGMEM = "Veronika";

void setupDisplay(String textOnDisplay) {
    SegRunner run_local(&disp);
    //String textOnDisplay = "HELLO      RUN ESP8266 " + String(VERSION_PO);
    run_local.setText(textOnDisplay);
    run_local.start();
    run_local.waitEnd();
    delay(1000);
    
    // run.setText_P(pstr);
    // run.start();
}

void loopDisplay(float text) {
    // нужен для дисплеев с динамической индикацией, но
    // для совместимости есть у всех дисплеев, даже если ничего не делает
    // float
    disp.setCursor(0);
    disp.print(text, 5);  // точность 5 знаков
    disp.update();
    disp.delay(500);
    disp.tick();
    run.tick();
}

