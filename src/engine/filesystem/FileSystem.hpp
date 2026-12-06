#pragma once

#include <filesystem>
#include <string_view>
#include <string>

class FileSystem
{
public:
    static void init();
    static std::filesystem::path getResPath(std::string_view relativePath = "");
    static std::filesystem::path getDataPath(std::string_view relativePath = "");
    static std::filesystem::path getCachePath(std::string_view relativePath = "");
    
    [[nodiscard]] static std::string readTextFile(const std::filesystem::path& path);

private:
    static std::filesystem::path s_rootPath;
};