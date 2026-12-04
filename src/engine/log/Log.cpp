#include "Log.hpp"

#include <print>

void Log::print(std::string_view text)
{
    std::println("{}", text);
}
