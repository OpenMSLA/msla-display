#pragma once

#include "ui/util.h"
#include "widget.h"

class Container : public ContainerAbstract {
private:
    uint32_t bg_color;
    uint32_t bgbg_color;

    int32_t r;

    bool has_border = false;
    uint16_t border_color = TFT_BLACK;
    uint16_t border_thickness = 1;

public:
    int w;
    int h;

    Container(
        TFT_eSPI& tft, int x, int y, int w, int h, int32_t r, uint32_t bg_color, uint32_t b_color) :
        w(w),
        h(h),
        bg_color(bg_color),
        bgbg_color(b_color),
        r(r),
        ContainerAbstract(tft, x, y)
    {
    }

    void draw() override
    {
        if (has_border) {
            tft.fillSmoothRoundRect(getX(), getY(), w, h, r, border_color, bgbg_color);
            tft.fillSmoothRoundRect(getX() + border_thickness,
                                    getY() + border_thickness,
                                    w - (border_thickness * 2),
                                    h - (border_thickness * 2),
                                    r,
                                    bg_color,
                                    border_color);
        } else {
            tft.fillSmoothRoundRect(getX(), getY(), w, h, r, bg_color, bgbg_color);
        }
    };

    void update(TouchPointType& touch) override
    {
        if (isDirty()) {
            draw();
        }

        updateChildren(touch);
        this->dirty = false;
    };

    // Adds a border to a container
    void setBorder(uint16_t thickness, uint16_t color)
    {
        if (thickness == 0) {
            has_border = false;
            return;
        }

        has_border = true;
        border_color = color;
        border_thickness = thickness;
    }

    // Remove border
    void removeBorder()
    {
        has_border = false;
    }
};