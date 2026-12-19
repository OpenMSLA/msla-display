#pragma once

#include "timer.h"
#include "uart/uart.h"
#include "ui/screens/screen.h"

#include <config.h>
#include <ui/widgets/button.h>
#include <ui/widgets/container.h>
#include <ui/widgets/hr.h>
#include <ui/widgets/image.h>
#include <ui/widgets/label.h>
#include <ui/widgets/multiline_text.h>

#define BUTTONS_SIZE 45

class BedLevel : public Screen {
private:
    Timer pos_timer;
    bool homed = false;
    bool manual = false;

    float bed_pos = 0.f;

    Container cont =
        Container(tft, 5, 50, TFT_HEIGHT - 10, TFT_WIDTH - 55, 5, TFT_CARD_COLOR, TFT_BG_COLOR);

    Image back_image = Image(tft, (40 - 24) / 2, (40 - 24) / 2); // 24 24

    Button back_button =
        Button(tft, "", 5, 5, 40, 40, 5, TFT_CARD_COLOR, TFT_CARD_COLOR, TFT_CARD_COLOR, 1);

    Container header_cont = Container(tft, 50, 5, cont.w - 45, 40, 5, TFT_CARD_COLOR, TFT_BG_COLOR);

    Label general_label = Label(
        tft, "Bed Leveling", header_cont.w / 2, header_cont.h / 2, TFT_WHITE, TFT_CARD_COLOR, 2);

    /// ----------------------------------------------------------

    Label first_label = Label(
        tft, "1.", CARD_PADDING, CARD_PADDING + (BUTTONS_SIZE / 2), TFT_WHITE, TFT_CARD_COLOR, 2);

    Label home_label = Label(
        tft, "Home", (BUTTONS_SIZE - 24) / 2 + 35, BUTTONS_SIZE / 2, TFT_WHITE, TFT_TRANSPARENT, 2);

    Image home_image = Image(tft, (BUTTONS_SIZE - 24) / 2, (BUTTONS_SIZE - 24) / 2); // 24 24

    Button home_btn = Button(tft,
                             "",
                             45,
                             CARD_PADDING,
                             BUTTONS_SIZE * 2.6,
                             BUTTONS_SIZE,
                             5,
                             TFT_ACT_COLOR,
                             TFT_WHITE,
                             TFT_BG_COLOR,
                             2);

    /// ----------------------------------------------------------

    Label second_label = Label(tft,
                               "2.",
                               CARD_PADDING,
                               CARD_PADDING * 2 + BUTTONS_SIZE + (BUTTONS_SIZE / 2),
                               TFT_WHITE,
                               TFT_CARD_COLOR,
                               2);

    Button up_hundred = Button(tft,
                               "+0.01",
                               45,
                               CARD_PADDING * 2 + BUTTONS_SIZE,
                               BUTTONS_SIZE,
                               BUTTONS_SIZE,
                               5,
                               TFT_ACT_COLOR,
                               TFT_WHITE,
                               TFT_BG_COLOR,
                               1);

    Button up_ten = Button(tft,
                           "+0.1",
                           45 + BUTTONS_SIZE + CARD_PADDING,
                           CARD_PADDING * 2 + BUTTONS_SIZE,
                           BUTTONS_SIZE,
                           BUTTONS_SIZE,
                           5,
                           TFT_ACT_COLOR,
                           TFT_WHITE,
                           TFT_BG_COLOR,
                           1);

    Button up_one = Button(tft,
                           "+1",
                           45 + BUTTONS_SIZE * 2 + CARD_PADDING * 2,
                           CARD_PADDING * 2 + BUTTONS_SIZE,
                           BUTTONS_SIZE,
                           BUTTONS_SIZE,
                           5,
                           TFT_ACT_COLOR,
                           TFT_WHITE,
                           TFT_BG_COLOR,
                           1);

    Label pos_label = Label(tft,
                            "Z: ?.??mm",
                            45,
                            CARD_PADDING * 2 + BUTTONS_SIZE * 2 + (BUTTONS_SIZE / 2),
                            TFT_WHITE,
                            TFT_CARD_COLOR,
                            2);

    Button down_hundred = Button(tft,
                                 "-0.01",
                                 45,
                                 CARD_PADDING * 2 + BUTTONS_SIZE * 3,
                                 BUTTONS_SIZE,
                                 BUTTONS_SIZE,
                                 5,
                                 TFT_ACT_COLOR,
                                 TFT_WHITE,
                                 TFT_BG_COLOR,
                                 1);

    Button down_ten = Button(tft,
                             "-0.1",
                             45 + BUTTONS_SIZE + CARD_PADDING,
                             CARD_PADDING * 2 + BUTTONS_SIZE * 3,
                             BUTTONS_SIZE,
                             BUTTONS_SIZE,
                             5,
                             TFT_ACT_COLOR,
                             TFT_WHITE,
                             TFT_BG_COLOR,
                             1);

    Button down_one = Button(tft,
                             "-1",
                             45 + BUTTONS_SIZE * 2 + CARD_PADDING * 2,
                             CARD_PADDING * 2 + BUTTONS_SIZE * 3,
                             BUTTONS_SIZE,
                             BUTTONS_SIZE,
                             5,
                             TFT_ACT_COLOR,
                             TFT_WHITE,
                             TFT_BG_COLOR,
                             1);

    /// ----------------------------------------------------------

    Label third_label = Label(tft,
                              "3.",
                              CARD_PADDING,
                              CARD_PADDING * 3 + BUTTONS_SIZE * 4 + (BUTTONS_SIZE / 2),
                              TFT_WHITE,
                              TFT_CARD_COLOR,
                              2);

    Button save_btn = Button(tft,
                             "Save",
                             45,
                             CARD_PADDING * 3 + BUTTONS_SIZE * 4,
                             BUTTONS_SIZE * 2.6,
                             BUTTONS_SIZE,
                             5,
                             TFT_ACT_COLOR,
                             TFT_WHITE,
                             TFT_BG_COLOR,
                             2);

    /// ----------------------------------------------------------

    Container side_cont = Container(tft,
                                    cont.w / 2,
                                    CARD_PADDING,
                                    cont.w / 2 - CARD_PADDING,
                                    cont.h - (CARD_PADDING * 2),
                                    5,
                                    TFT_EL_COLOR,
                                    TFT_CARD_COLOR);

    Image bed_level_image = Image(tft, (side_cont.w - 130) / 2, 23);

    Hr bed_level_hr = Hr(
        tft, CARD_PADDING, 160, side_cont.w - CARD_PADDING * 2, 2, TFT_BORDER_COLOR, TFT_EL_COLOR);

    MultilineText bed_level_text = MultilineText(tft,
                                                 "",
                                                 CARD_PADDING,
                                                 155 + CARD_PADDING * 2,
                                                 side_cont.w - (CARD_PADDING * 2),
                                                 side_cont.h - (157 + CARD_PADDING * 2),
                                                 TFT_LIGHTGREY,
                                                 TFT_EL_COLOR,
                                                 2);

public:
    BedLevel(TFT_eSPI& tft, Application& app);

    void update(TouchPointType& t) override;
    void onUART(PacketReader& pr) override;
    void invalidate() override;

    void send(double pos)
    {
        if (!homed) {
            return;
        }

        manual = true;
        PacketWriter pw;
        pw.write((uint8_t)60);
        pw.write((double)pos);

        UARTSend(pw);
    }

    void save(double pos)
    {
        if (!homed || !manual) {
            return;
        }

        PacketWriter pw;
        pw.write((uint8_t)62);
        pw.write((double)pos);

        UARTSend(pw);
    }

    void updatePosLabel()
    {
        pos_label.setText("Z: " + String(bed_pos, 2) + "mm");
    }
};