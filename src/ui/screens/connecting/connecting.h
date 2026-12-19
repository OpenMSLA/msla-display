#pragma once

#include "timer.h"
#include "uart/uart.h"
#include "ui/screens/screen.h"

#include <config.h>
#include <ui/widgets/container.h>
#include <ui/widgets/image.h>
#include <ui/widgets/label.h>

class Connecting : public Screen {
private:
    Timer load_tick_timer;
    int frame = 0;

    Container cont =
        Container(tft, 5, 5, TFT_HEIGHT - 10, TFT_WIDTH - 10, 5, TFT_CARD_COLOR, TFT_BG_COLOR);

    Image logo = Image(tft, (TFT_HEIGHT - 120) / 2, ((TFT_WIDTH / 2) - 120) / 2 + 40); // 120 120
    Label loading =
        Label(tft, "Connecting", TFT_HEIGHT / 2, TFT_WIDTH / 2 + 40, TFT_WHITE, TFT_CARD_COLOR, 3);
    Label loading_info = Label(tft,
                               "Waiting for a response from the core",
                               TFT_HEIGHT / 2,
                               TFT_WIDTH / 2 + 75,
                               TFT_DARKGREY,
                               TFT_CARD_COLOR,
                               1);

public:
    Connecting(TFT_eSPI& tft, Application& app);

    void update(TouchPointType& t) override;
    void onUART(PacketReader& pr) {};
    void invalidate() override;
};