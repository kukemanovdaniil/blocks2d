#pragma once

#include <imgui.h>
#include <format>
#include <string>

namespace Ui {
    enum class Align { Left, Center, Right };

    void TextCentered(const char* label);
}
