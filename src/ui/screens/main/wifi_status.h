#include "timer.h"
#include "ui/widgets/image.h"
#include "ui/widgets/label.h"

class WifiStatusComponent : public ContainerAbstract {
private:
    Timer network_status_timer;

    int w;
    int h;
    int r;

    uint32_t bg_color;
    uint32_t parent_color;

    Image wifi_icon = Image(tft, CARD_PADDING, CARD_PADDING);
    Label ssid =
        Label(tft, "No conn.", CARD_PADDING + 30, CARD_GAP + 5, TFT_WHITE, TFT_CARD_COLOR, 2);

public:
    WifiStatusComponent(TFT_eSPI& tft, int x, int y, int w, int h, int r, uint32_t bg_color,
                        uint32_t parent_color)
        : bg_color(bg_color), parent_color(parent_color), w(w), h(h), r(r),
          network_status_timer(5000), ContainerAbstract(tft, x, y) {

        wifi_icon.loadImage("/wifi-3.rgb565");
        this->add_children(&wifi_icon);
        this->add_children(&ssid);
    }

    void draw() override {
        tft.fillSmoothRoundRect(getX(), getY(), w, h, r, bg_color, parent_color);
        this->dirty = false;
    };

    void update(TouchPointType& touch) override {
        if (network_status_timer.timeout())
            UARTSend(16); // NETWORK STATUS

        redraw();
        updateChildren(touch);
    };

    void onUART(PacketReader& pr) {
        uint8_t wifi_connected;
        if (pr.readUInt8(wifi_connected) && wifi_connected == 1) {
            String ssid_s;
            pr.readString(&ssid_s);
            ssid.setText(ssid_s);

            uint8_t strength;
            pr.readUInt8(strength);

            if (strength >= 1 && strength <= 60) {
                wifi_icon.loadImage("/wifi-3.rgb565");
            } else if (strength >= 60 && strength <= 75) {
                wifi_icon.loadImage("/wifi-2.rgb565");
            } else if (strength >= 76 && strength <= 85) {
                wifi_icon.loadImage("/wifi-3.rgb565");
            } else {
                wifi_icon.loadImage("/wifi-off.rgb565");
            }
        } else {
            wifi_icon.loadImage("/wifi-off.rgb565");
            wifi_icon.invalidate();
            ssid.setText("No conn.");
        }

        uint8_t ip_available;
        if (pr.readUInt8(ip_available) && ip_available == 1) {
            uint8_t octets[4];
            bool error = false;

            for (auto& octet : octets) {
                error = error || !pr.readUInt8(octet);
            }

            // if (!error)
            //  ip_label.setText(String(octets[0]) + "." + String(octets[1]) + "." +
            //                  String(octets[2]) + "." + String(octets[3]));
        } else {
            // ip_label.setText("Network unavailable");
        }
    }
};