#pragma once

#ifdef TAKO_EDITOR
#include <imgui.h>

#include <ColorFunc.h>

namespace ImGui
{
    constexpr static Tako::ColorHSV blueHSV     = Tako::ColorHSV(0.66f, 0.7f, 0.7f, 1.0f);
    constexpr static Tako::ColorHSV redHSV      = Tako::ColorHSV(0.00f, 0.7f, 0.7f, 1.0f);
    constexpr static Tako::ColorHSV yellowHSV   = Tako::ColorHSV(0.16f, 0.7f, 0.7f, 1.0f);

    bool ButtonColored(const char* label, Tako::ColorHSV col, const ImVec2& size = ImVec2(0, 0));
    void TextRed(const char* fmt, ...);
    void TextGreen(const char* fmt, ...);
    void TextBlue(const char* fmt, ...);
    void TextYellow(const char* fmt, ...);
}

#endif // TAKO_EDITOR
