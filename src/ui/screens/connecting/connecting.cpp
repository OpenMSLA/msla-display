#include "connecting.h"

#include "ui/app.h"

Connecting::Connecting(TFT_eSPI& tft, Application& app) :
    Screen(tft, app, "connecting"),
    load_tick_timer(500)
{
    logo.loadImage("/logo.rgb565");

    cont.add_children(&logo);
    cont.add_children(&loading);
    cont.add_children(&loading_info);

    loading.setCentering(true, false);
    loading_info.setCentering(true, false);
}

void Connecting::update(TouchPointType& t)
{
    if (load_tick_timer.timeout()) {
        frame = (frame + 1) % 4;
        String txt = "Connecting";
        for (int i = 0; i < frame; i++) {
            txt += '.';
        }
        loading.setText(txt);
    }

    cont.update(t);
}

void Connecting::invalidate()
{
    tft.fillScreen(TFT_BG_COLOR);

    cont.invalidate();
}