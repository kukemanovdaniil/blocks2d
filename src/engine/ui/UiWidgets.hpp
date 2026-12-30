#pragma once

#include <format>
#include <string>
#include <utility>

namespace Ui {
    void TextCentered(const char* label);

    template <typename... Args>
    void TextCentered(std::format_string<Args...> fmt, Args&&... args) {
        const std::string formatted = std::format(fmt, std::forward<Args>(args)...);
        TextCentered(formatted.c_str());
    }
}
