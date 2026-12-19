#include "timer.h"
#include "ui/widgets/image.h"
#include "ui/widgets/label.h"

#include <config.h>

class WifiStatusComponent : public ContainerAbstract {
private:
    Timer network_status_timer;

    int w;
    int h;
    int r;

    uint32_t bg_color;
    uint32_t parent_color;

    uint8_t last_strength = 0;

    Image wifi_icon = Image(tft, CARD_PADDING, CARD_PADDING + 1);
    Label ssid =
        Label(tft, "Not conn.", CARD_PADDING + 30, CARD_GAP + 5, TFT_WHITE, TFT_CARD_COLOR, 2);

    Container ip_cont;
    Image ip_icon = Image(tft, CARD_PADDING, CARD_PADDING + 1);
    Label ip_label =
        Label(tft, "Not connected", CARD_PADDING + 30, CARD_GAP + 9, TFT_WHITE, TFT_CARD_COLOR, 1);

public:
    WifiStatusComponent(TFT_eSPI& tft,
                        int x,
                        int y,
                        int w,
                        int h,
                        int r,
                        uint32_t bg_color,
                        uint32_t parent_color) :
        bg_color(bg_color),
        parent_color(parent_color),
        w(w),
        h(h),
        r(r),
        network_status_timer(5000, true),
        ContainerAbstract(tft, x, y),
        ip_cont(tft, 0, CARD_PADDING * 2 + 24 + CARD_MARGIN, w, h, r, bg_color, parent_color)
    {

        wifi_icon.loadImage("/wifi-3.rgb565");
        this->add_children(&wifi_icon);
        this->add_children(&ssid);
        this->add_children(&ip_cont);

        ip_icon.loadImage("/globe.rgb565");
        ip_cont.add_children(&ip_icon);
        ip_cont.add_children(&ip_label);
    }

    void draw() override
    {
        tft.fillSmoothRoundRect(getX(), getY(), w, h, r, bg_color, parent_color);
    };

    void update(TouchPointType& touch) override
    {
        if (network_status_timer.timeout()) {
            UARTSend(16); // NETWORK STATUS
        }

        redraw();
        updateChildren(touch);
        this->dirty = false;
    };

    void onUART(PacketReader& pr)
    {
        uint8_t wifi_connected;
        if (pr.readUInt8(wifi_connected) && wifi_connected == 1) {
            String ssid_s;
            pr.readString(&ssid_s);
            ssid.setText(ssid_s);

            uint8_t strength;
            pr.readUInt8(strength);

            uint8_t strength_ico;

            if (strength >= 1 && strength <= 55) {
                strength_ico = 4;
            } else if (strength >= 56 && strength <= 65) {
                strength_ico = 3;
            } else if (strength >= 66 && strength <= 75) {
                strength_ico = 2;
            } else if (strength >= 76 && strength <= 85) {
                strength_ico = 1;
            } else {
                strength_ico = 0;
            }

            if (strength_ico != last_strength) {
                invalidate();
            }

            switch (strength_ico) {
                case 4:
                    wifi_icon.loadImage("/wifi-3.rgb565");
                    break;
                case 3:
                    wifi_icon.loadImage("/wifi-2.rgb565");
                    break;
                case 2:
                    wifi_icon.loadImage("/wifi-1.rgb565");
                    break;
                case 1:
                    wifi_icon.loadImage("/wifi-0.rgb565");
                    break;
                default:
                    wifi_icon.loadImage("/wifi-off.rgb565");
                    break;
            }

            last_strength = strength_ico;
        } else {
            wifi_icon.loadImage("/wifi-off.rgb565");
            wifi_icon.invalidate();
            ssid.setText("No conn.");
            last_strength = 0;
        }

        uint8_t ip_available;
        if (pr.readUInt8(ip_available) && ip_available == 1) {
            uint8_t octets[4];
            bool error = false;

            for (auto& octet : octets) {
                error = error || !pr.readUInt8(octet);
            }

            if (!error) {
                ip_label.setText(String(octets[0]) + "." + String(octets[1]) + "." +
                                 String(octets[2]) + "." + String(octets[3]));
            }
        } else {
            ip_label.setText("Network unavailable");
        }
    }
};