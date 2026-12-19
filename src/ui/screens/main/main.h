#pragma once

#include "uart/uart.h"
#include "ui/screens/screen.h"
#include "usb_btn.h"
#include "wifi_status.h"

#include <config.h>
#include <timer.h>
#include <ui/widgets/button.h>
#include <ui/widgets/container.h>
#include <ui/widgets/hr.h>
#include <ui/widgets/image.h>
#include <ui/widgets/label.h>
#include <ui/widgets/multiline_text.h>
#include <ui/widgets/progressbar.h>
#include <ui/widgets/remote_image.h>

#define ETA_UPDATE_SECONDS 3

inline bool is_print_state(uint8_t s)
{
    return s == 1 || s == 2 || s == 7 || s == 8;
}

/// Returns printer states
/// 0 - printing
/// 1 - error
/// 2 - others
/// 3 - finished
inline uint8_t get_printer_state_type(uint8_t s)
{
    // print state = 0
    if (is_print_state(s)) {
        return 0;
    }

    // print error = 1
    if (s == 3) {
        return 1;
    }

    // print finished = 3
    if (s == 6) {
        return 3;
    }

    /// other states
    return 2;
}

class Main : public Screen {
private:
    Timer global_state_timer;
    Timer physical_state_timer;
    Timer remaining_update_timer;

    bool machine_info_loaded = false;
    bool first_draw = true;

    /// STATE
    uint8_t last_state_type = 0;

    uint8_t state_t = 0;
    uint16_t current_layer = 0;
    uint16_t total_layers = 0;

    uint32_t current_ir = 0;
    uint32_t total_ir = 0;

    uint32_t current_ir_duration = 0;
    uint32_t est_print_time = 0;
    uint32_t estimated_finish_time = 0;
    uint32_t total_elapsed = 0;
    /// !STATE

    /// MECHANICAL STATE
    uint8_t uv_state_data;
    float stepper_pos;

    /// !MECHANICAL STATE

    Container image_cont = Container(tft,
                                     CARD_MARGIN,
                                     CARD_MARGIN,
                                     TFT_WIDTH / 2,
                                     TFT_WIDTH / 2,
                                     5,
                                     TFT_CARD_COLOR,
                                     TFT_BG_COLOR);

    RemoteImage preview = RemoteImage(tft, 0, 0, TFT_WIDTH / 2, TFT_WIDTH / 2, 2);

    Image logo = Image(tft, ((TFT_WIDTH / 2) - 120) / 2, ((TFT_WIDTH / 2) - 120) / 2); // 120 120

    /// -----------------------------------------

    Container left_bottom_card = Container(tft,
                                           CARD_MARGIN,
                                           TFT_WIDTH / 2 + CARD_GAP,
                                           TFT_WIDTH / 2 + CARD_PADDING + 5,
                                           TFT_WIDTH / 2 - (CARD_GAP + CARD_MARGIN),
                                           5,
                                           TFT_CARD_COLOR,
                                           TFT_BG_COLOR);

    /// layers
    Image z_pos_image = Image(tft, CARD_PADDING, CARD_PADDING); // 24 24

    Label z_pos =
        Label(tft, "Z:170.00mm", CARD_PADDING + 30, CARD_PADDING + 5, TFT_WHITE, TFT_CARD_COLOR, 2);

    Image uv_image = Image(tft, CARD_PADDING, CARD_PADDING + 30); // 24 24

    Label uv_state =
        Label(tft, "OFF", CARD_PADDING + 30, CARD_PADDING + 35, TFT_WHITE, TFT_CARD_COLOR, 2);

    Label core_ver = Label(tft,
                           "",
                           CARD_PADDING,
                           left_bottom_card.h - (CARD_PADDING + 7),
                           TFT_DARKGREY,
                           TFT_CARD_COLOR,
                           1);

    // ------------------------------------------------------------------

    int buttons_size = (TFT_WIDTH / 2 - (CARD_GAP + CARD_MARGIN) - (CARD_MARGIN * 2)) / 3;

    Container buttons_cont = Container(tft,
                                       TFT_HEIGHT - (CARD_MARGIN + buttons_size * 2.6),
                                       TFT_WIDTH / 2 + CARD_GAP,
                                       buttons_size * 2.6,
                                       TFT_WIDTH / 2 - (CARD_GAP + CARD_MARGIN),
                                       5,
                                       TFT_BG_COLOR,
                                       TFT_BG_COLOR);

    UsbButtonComponent usb_btn = UsbButtonComponent(tft, app, 0, 0, buttons_size);

    /// --------------------------------------------

    Label home_label = Label(
        tft, "Home", (buttons_size - 24) / 2 + 35, buttons_size / 2, TFT_WHITE, TFT_TRANSPARENT, 2);

    Image home_image = Image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2); // 24 24

    Button home_btn = Button(tft,
                             "",
                             0,
                             buttons_size + CARD_MARGIN,
                             buttons_size * 2.6,
                             buttons_size,
                             5,
                             TFT_ACT_COLOR,
                             TFT_WHITE,
                             TFT_BG_COLOR,
                             2);

    /// --------------------------------------------

    Label settings_label = Label(
        tft, "Cfg", (buttons_size - 24) / 2 + 40, buttons_size / 2, TFT_WHITE, TFT_TRANSPARENT, 2);

    Image settings_image = Image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2); // 24 24

    Button settings_btn = Button(tft,
                                 "2",
                                 0,
                                 buttons_size * 2 + CARD_MARGIN * 2,
                                 buttons_size * 2.6,
                                 buttons_size,
                                 5,
                                 TFT_CARD_COLOR,
                                 TFT_WHITE,
                                 TFT_BG_COLOR,
                                 2);
    /// --------------------------------------------

    Label abort_label = Label(tft,
                              "Abort",
                              (buttons_size - 24) / 2 + 30,
                              buttons_size / 2,
                              TFT_WHITE,
                              TFT_TRANSPARENT,
                              2);

    Image abort_image = Image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2); // 24 24

    Button abort_btn = Button(tft,
                              "",
                              0,
                              buttons_size + CARD_MARGIN,
                              buttons_size * 2.6,
                              buttons_size,
                              5,
                              TFT_RED,
                              TFT_WHITE,
                              TFT_BG_COLOR,
                              2);

    /// --------------------------------------------

    Label pause_label = Label(tft,
                              "Pause",
                              (buttons_size - 24) / 2 + 30,
                              buttons_size / 2,
                              TFT_BLACK,
                              TFT_TRANSPARENT,
                              2);

    Image pause_image = Image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2); // 24 24

    Button pause_btn = Button(
        tft, "", 0, 0, buttons_size * 2.6, buttons_size, 5, 0xFD88, TFT_WHITE, TFT_BG_COLOR, 2);

    /// --------------------------------------------
    Label resume_label = Label(tft,
                               "Cont.",
                               (buttons_size - 24) / 2 + 30,
                               buttons_size / 2,
                               TFT_WHITE,
                               TFT_TRANSPARENT,
                               2);

    Image resume_image = Image(tft, (buttons_size - 24) / 2, (buttons_size - 24) / 2); // 24 24

    Button resume_btn = Button(tft,
                               "",
                               0,
                               0,
                               buttons_size * 2.6,
                               buttons_size,
                               5,
                               TFT_ACT_COLOR,
                               TFT_WHITE,
                               TFT_BG_COLOR,
                               2);

    /// --------------------------------------------

    // Special thanks to @I_KODI_I https://t.me/I_KODI_I for this pixel art
    Image scene = Image(tft, TFT_WIDTH / 2 + CARD_GAP, TFT_WIDTH / 2 - 118); // 305, 118

    Container top_right_cont = Container(tft,
                                         TFT_WIDTH / 2 + CARD_GAP,
                                         CARD_MARGIN,
                                         TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN)),
                                         TFT_WIDTH / 2,
                                         5,
                                         TFT_CARD_COLOR,
                                         TFT_BG_COLOR);

    Label printer_status =
        Label(tft, "Loading...", CARD_PADDING, CARD_PADDING, TFT_WHITE, TFT_CARD_COLOR, 2);

    Hr hr1 = Hr(tft,
                CARD_MARGIN,
                CARD_GAP + 20,
                TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN * 3)),
                2,
                TFT_EL_COLOR,
                TFT_CARD_COLOR);

    Container printing_status_container =
        Container(tft,
                  TFT_WIDTH / 2 + CARD_GAP,
                  CARD_MARGIN + 32,
                  TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN)),
                  TFT_WIDTH / 2 - 37,
                  0,
                  TFT_CARD_COLOR,
                  TFT_CARD_COLOR);

    ProgressBar global_progress =
        ProgressBar(tft,
                    CARD_PADDING,
                    CARD_PADDING,
                    TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN) + CARD_GAP * 2),
                    15,
                    TFT_WHITE,
                    TFT_ACT_COLOR,
                    TFT_EL_COLOR,
                    TFT_CARD_COLOR,
                    2);

    /// layers
    Image stack_image = Image(tft, CARD_PADDING - 3, CARD_GAP + 25); // 24 24

    Label layers =
        Label(tft, "Layer -/-", CARD_PADDING + 27, CARD_GAP + 30, TFT_WHITE, TFT_CARD_COLOR, 2);

    /// remaining
    Image remaining_image = Image(tft, CARD_PADDING - 3, CARD_GAP + 55); // 24 24

    Label remaining =
        Label(tft, "ETA: 0s", CARD_PADDING + 27, CARD_GAP + 60, TFT_WHITE, TFT_CARD_COLOR, 2);

    /// elapsed
    Image elapsed_image = Image(tft, CARD_PADDING - 3, CARD_GAP + 85); // 24 24

    Label elapsed =
        Label(tft, "Elapsed: 0s", CARD_PADDING + 27, CARD_GAP + 90, TFT_WHITE, TFT_CARD_COLOR, 2);

    // ------------------------------------------

    Container finish_container = Container(tft,
                                           TFT_WIDTH / 2 + CARD_GAP,
                                           CARD_MARGIN + 32,
                                           TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN)),
                                           TFT_WIDTH / 2 - 37,
                                           0,
                                           TFT_CARD_COLOR,
                                           TFT_CARD_COLOR);

    /// finished
    Image finished_image = Image(tft, CARD_PADDING - 3, CARD_PADDING); // 24 24

    Label finished =
        Label(tft, "Done: 0s", CARD_PADDING + 27, CARD_PADDING + 5, TFT_WHITE, TFT_CARD_COLOR, 2);

    // ------------------------------------------
    MultilineText error =
        MultilineText(tft,
                      "",
                      TFT_WIDTH / 2 + CARD_GAP + CARD_PADDING,
                      CARD_MARGIN + 38,
                      TFT_HEIGHT - (TFT_WIDTH / 2 + (CARD_GAP + CARD_MARGIN)) - CARD_PADDING * 2,
                      TFT_WIDTH / 2 - 37,
                      TFT_WHITE,
                      TFT_CARD_COLOR,
                      2);

    /// WIFI
    WifiStatusComponent wifi_status =
        WifiStatusComponent(tft,
                            TFT_WIDTH / 2 + CARD_PADDING + 5 + CARD_GAP,
                            TFT_WIDTH / 2 + CARD_GAP,
                            TFT_HEIGHT - (CARD_MARGIN * 2) - buttons_size * 2.6 -
                                (TFT_WIDTH / 2 + CARD_PADDING + 5 + CARD_GAP),
                            buttons_size,
                            5,
                            TFT_CARD_COLOR,
                            TFT_BG_COLOR);

public:
    Main(TFT_eSPI& tft, Application& app);

    void update(TouchPointType& t) override;

    void onUART(PacketReader& pr) override;

    void invalidate() override;

    /// @brief Update current global printer state
    void updateState(PacketReader& pr);

    /// @brief Update mechanical status of printer (z pos, uv)
    void updateMechanicalState(PacketReader& pr);

    /// @brief Update machine info (name, version)
    void updateMachineInfo(PacketReader& pr);
};