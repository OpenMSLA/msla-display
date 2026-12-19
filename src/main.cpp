#include "config.h"
#include "timer.h"
#include "uart/communication.h"
#include "ui/app.h"

#include <Arduino.h>
#include <FT6336U.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;
FT6336U ft6336u(CTP_SDA_PIN, CTP_SCL_PIN, CTP_RST_PIN, CTP_INT_PIN);

Application* app;
Timer fps_timer(25);

void setup()
{
    // Backlight init
    ledcSetup(0, 20000, 8);
    ledcAttachPin(TFT_BCKL, 0);

    ledcWrite(0, 0); // Disable bckl before init

    LittleFS.begin();
    tft.init();
    ft6336u.begin();

    initCommunication();

    static Application application(tft);
    app = &application;

    app->update(ft6336u);
    app->setBacklight(255);
}

PacketReader pr;

void loop()
{
    if (fps_timer.timeout()) {
        app->update(ft6336u);
    }

    while (true) {
        if (!readPacket(pr)) {
            break;
        }
        app->onUART(pr);
    }
}