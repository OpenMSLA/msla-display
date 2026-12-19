#include "usb_btn.h"

#include "timer.h"
#include "ui/app.h"
#include "ui/widgets/button.h"
#include "ui/widgets/image.h"
#include "ui/widgets/label.h"

#include <config.h>

UsbButtonComponent::UsbButtonComponent(
    TFT_eSPI& tft, Application& a, int x, int y, int buttons_size) :
    Button(tft,
           "",
           x,
           y,
           buttons_size * 2.6,
           buttons_size,
           5,
           TFT_ACT_COLOR,
           TFT_WHITE,
           TFT_BG_COLOR,
           2),
    app(a),
    usb_label(tft,
              "Print",
              (buttons_size - 24) / 2 + 30,
              buttons_size / 2,
              TFT_WHITE,
              TFT_TRANSPARENT,
              2),
    usb_image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2),
    req_timer(5000, true)
{
    usb_image.loadImage("/usb_off.rgb565");
    this->add_children(&usb_image);
    this->add_children(&usb_label);

    this->setEnabled(false);
    this->setPressedCallback([this]() {
        this->app.usb_screen.reset();
        this->app.setScreen("usb");
    });

    usb_label.setCentering(false, true);
}

void UsbButtonComponent::update_i(TouchPointType& t)
{
    if (req_timer.timeout()) {
        UARTSend(78);
    }
    update(t);
}

void UsbButtonComponent::onUART(PacketReader& pr)
{
    uint8_t flags_array;
    pr.readUInt8(flags_array);

    this->setEnabled(flags_array & (1 << 0));

    if (this->isEnabled()) {
        this->app.usb_screen.reset();
        usb_image.loadImage("/usb.rgb565");
        this->setFgColor(TFT_ACT_COLOR);
    } else {
        usb_image.loadImage("/usb_off.rgb565");
        this->setFgColor(0x032C);
    }
}