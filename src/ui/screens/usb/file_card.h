#pragma once

#include "iostream"
#include "ui/widgets/image.h"
#include "ui/widgets/label.h"
#include "ui/widgets/widget.h"

class FileCard : public ContainerAbstract {
private:
    uint32_t bg_color;
    uint32_t bgbg_color;

    int32_t r;

    uint16_t id;
    uint16_t parent_id;
    uint8_t file_type;

    bool available = false;

    Image icon = Image(tft, 13, 13); // 24 24
    Label file_name;

public:
    int w;
    int h;

    FileCard(TFT_eSPI& tft,
             int x,
             int y,
             int w,
             int h,
             int32_t r,
             uint32_t bg_color,
             uint32_t bgbg_color) :
        w(w),
        h(h),
        bg_color(bg_color),
        bgbg_color(bgbg_color),
        r(r),
        ContainerAbstract(tft, x, y),
        file_name(tft, "", 48, h / 2, TFT_WHITE, TFT_TRANSPARENT, 2)
    {

        this->add_children(&icon);
        this->add_children(&file_name);

        file_name.setCentering(false, true);
    }

    void draw() override
    {
        tft.fillSmoothRoundRect(getX(), getY(), w, h, r, bg_color, bgbg_color);
    };

    void update(TouchPointType& touch) override
    {
        if (available) {
            redraw();
            updateChildren(touch);
        }
        this->dirty = false;
    };

    /// @brief Sets file
    void set_file(String n, uint16_t i, uint16_t pi, uint8_t ft)
    {
        String name = n;
        id = i;
        parent_id = pi;
        file_type = ft;

        if (file_type == 0) {
            icon.loadImage("/file.rgb565");
        } else {
            icon.loadImage("/folder.rgb565");
        }

        if (name.length() > 29) {
            name = name.substring(0, 29) + "...";
        }

        file_name.setText(name);
        invalidate();
    }

    /// @brief Sets card available (draw or not)
    void set_available(bool av)
    {
        available = av;
    }

    /// @brief Resets file card
    void reset()
    {
        id = 0;
        parent_id = 0;
        file_type = 0;
        file_name.setText("");

        available = false;
    }
};
