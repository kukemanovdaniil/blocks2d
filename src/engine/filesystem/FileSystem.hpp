#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

class FileSystem
{
public:
    static void init();

    [[nodiscard]] static std::filesystem::path getResPath(std::string_view relativePath = "");
    [[nodiscard]] static std::filesystem::path getDataPath(std::string_view relativePath = "");
    [[nodiscard]] static std::filesystem::path getUserPath(std::string_view relativePath = "");
    [[nodiscard]] static std::filesystem::path getWorldsPath(std::string_view relativePath = "");
    [[nodiscard]] static std::filesystem::path getCachePath(std::string_view relativePath = "");
    
    [[nodiscard]] static std::vector<std::string> getDirectories(const std::filesystem::path& path);
    [[nodiscard]] static size_t getDirectoryCount(const std::filesystem::path& path);

    [[nodiscard]] static std::string readTextFile(const std::filesystem::path& path);

private:
    [[nodiscard]] static std::filesystem::path resolvePath(const std::filesystem::path& base, std::string_view relativePath);

    static std::filesystem::path s_rootPath;
};
