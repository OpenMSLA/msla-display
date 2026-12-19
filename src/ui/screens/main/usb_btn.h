#pragma once

#include "timer.h"
#include "uart/uart.h"
#include "ui/widgets/button.h"
#include "ui/widgets/image.h"
#include "ui/widgets/label.h"

class Application;

class UsbButtonComponent : public Button {
private:
    Application& app;
    Timer req_timer;
    Label usb_label;
    Image usb_image; // 24 24

public:
    UsbButtonComponent(TFT_eSPI& tft, Application& a, int x, int y, int buttons_size);
    void update_i(TouchPointType& t);
    void onUART(PacketReader& pr);
};