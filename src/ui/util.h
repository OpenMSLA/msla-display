#pragma once

#include <Arduino.h>
#include <FT6336U.h>
#include <TFT_eSPI.h>

/// @brief Darken TFT color
inline uint16_t darken(uint16_t color, uint8_t amount)
{
    uint8_t r = (color >> 11) & 0x1F;
    uint8_t g = (color >> 5) & 0x3F;
    uint8_t b = color & 0x1F;

    r = r * (255 - amount) / 255;
    g = g * (255 - amount) / 255;
    b = b * (255 - amount) / 255;

    return (r << 11) | (g << 5) | b;
}

/// @brief Formats duration
inline std::string format_duration(uint32_t total_seconds)
{
    uint32_t days = total_seconds / (3600 * 24);
    uint32_t hours = (total_seconds % (3600 * 24)) / 3600;
    uint32_t minutes = (total_seconds % 3600) / 60;
    uint32_t seconds = total_seconds % 60;

    if (days > 0) {
        return std::to_string(days) + "d " + std::to_string(hours) + "h " +
               std::to_string(minutes) + "m " + std::to_string(seconds) + "s";
    }

    if (hours > 0) {
        return std::to_string(hours) + "h " + std::to_string(minutes) + "m " +
               std::to_string(seconds) + "s";
    }

    if (minutes > 0) {
        return std::to_string(minutes) + "m " + std::to_string(seconds) + "s";
    }

    return std::to_string(seconds) + "s";
}

inline TouchPointType getTouch(FT6336U& touch)
{
    FT6336U_TouchPointType tp = touch.scan();
    TouchPointType t = tp.tp[0];
    t.x = tp.tp[0].y;
    t.y = TFT_WIDTH - tp.tp[0].x;

    return t;
}

/// @brief Convert bytes to formatted string
inline String format_size(uint32_t bytes)
{
    float kb = bytes / 1024.f;
    float mb = kb / 1024.f;
    float gb = mb / 1024.f;

    if (kb < 0.5) {
        return String(bytes, 2) + "B";
    } else if (mb < 0.5) {
        return String(kb, 2) + "KB";
    } else if (gb < 0.5) {
        return String(mb, 2) + "MB";
    } else {
        return String(gb, 2) + "GB";
    }
}

static inline uint16_t blend565(uint16_t background, uint16_t foreground, uint8_t alpha)
{
    if (alpha == 0) {
        return background;
    }

    if (alpha == 255) {
        return foreground;
    }

    uint16_t inv_alpha = 255 - alpha;

    uint8_t r =
        (((background >> 11) & 0x1F) * inv_alpha + ((foreground >> 11) & 0x1F) * alpha + 127) / 255;

    uint8_t g =
        (((background >> 5) & 0x3F) * inv_alpha + ((foreground >> 5) & 0x3F) * alpha + 127) / 255;

    uint8_t b = ((background & 0x1F) * inv_alpha + (foreground & 0x1F) * alpha + 127) / 255;

    return (r << 11) | (g << 5) | b;
}