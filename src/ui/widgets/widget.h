#pragma once

#include <FT6336U.h>
#include <TFT_eSPI.h>
#include <vector>

class Widget {
public:
    uint16_t x = 0;
    uint16_t y = 0;

    Widget* parent;

    Widget(TFT_eSPI& tft, uint16_t x, uint16_t y) :
        tft(tft),
        x(x),
        y(y)
    {
    }

    virtual void draw() = 0;
    virtual void update(TouchPointType& touch) = 0;

    void invalidate()
    {
        dirty = true;
    }

    bool isDirty() const
    {
        return dirty;
    }

    void disableSelfRedraw()
    {
        self_redraw = false;
    }

    /// @brief Redraws elements if self-redrawing not disabled
    void redraw()
    {
        if (!self_redraw) {
            return;
        }

        if (!isDirty()) {
            return;
        }

        draw();
    }

    uint16_t getX()
    {
        if (parent != nullptr) {
            return parent->getX() + x;
        }
        return x;
    }

    uint16_t getY()
    {
        if (parent != nullptr) {
            return parent->getY() + y;
        }
        return y;
    }

    void setParent(Widget* p)
    {
        this->parent = p;
    }

protected:
    bool self_redraw = true;
    bool dirty = true;
    TFT_eSPI& tft;
};

class DirtyArea {
public:
    uint16_t x = 0;
    uint16_t y = 0;

    uint16_t w = 0;
    uint16_t h = 0;

    DirtyArea() {}

    DirtyArea(uint16_t x, uint16_t y, uint16_t w, uint16_t h) :
        x(x),
        y{y},
        w(w),
        h(h)
    {
    }
};

class ContainerAbstract : public Widget {
protected:
    std::vector<Widget*> children;

    /// @brief Updates a children of container
    void updateChildren(TouchPointType& touch)
    {
        for (auto ch : children) {
            if (isDirty()) {
                ch->invalidate();
            }
            ch->update(touch);
        }
    }

public:
    ContainerAbstract(TFT_eSPI& tft, uint16_t x, uint16_t y) :
        Widget(tft, x, y) {};

    /// Adds a new child
    void add_children(Widget* child)
    {
        child->setParent(this);
        children.push_back(child);
    }
};