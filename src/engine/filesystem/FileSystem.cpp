#include "FileSystem.hpp"

#include "src/engine/log/Log.hpp"
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#endif

std::filesystem::path FileSystem::s_rootPath;

void FileSystem::init()
{
    std::error_code ec;

#ifdef _WIN32
    wchar_t buffer[MAX_PATH] = { 0 };
    const DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (length > 0 && length < MAX_PATH)
    {
        s_rootPath = std::filesystem::path(buffer).parent_path();
    }
    else
    {
        s_rootPath = std::filesystem::current_path(ec);
    }
#else
    const auto exePath = std::filesystem::canonical("/proc/self/exe", ec);
    if (!ec)
    {
        s_rootPath = exePath.parent_path();
    }
    else
    {
        Log::print("Failed to resolve /proc/self/exe, using current_path");
        s_rootPath = std::filesystem::current_path(ec);
    }
#endif

    std::filesystem::create_directories(getWorldsPath(), ec);
    if (ec)
    {
        Log::print("Failed to create worlds directory: " + ec.message());
    }

    std::filesystem::create_directories(getCachePath(), ec);
    if (ec)
    {
        Log::print("Failed to create cache directory: " + ec.message());
    }
}

std::filesystem::path FileSystem::resolvePath(const std::filesystem::path& base, std::string_view relativePath)
{
    return relativePath.empty() ? base : (base / relativePath);
}

std::filesystem::path FileSystem::getResPath(std::string_view relativePath)
{
    return resolvePath(s_rootPath / "res", relativePath);
}

std::filesystem::path FileSystem::getDataPath(std::string_view relativePath)
{
    return resolvePath(s_rootPath / "data", relativePath);
}

std::filesystem::path FileSystem::getUserPath(std::string_view relativePath)
{
    return resolvePath(getDataPath() / "user", relativePath);
}

std::filesystem::path FileSystem::getWorldsPath(std::string_view relativePath)
{
    return resolvePath(getUserPath() / "worlds", relativePath);
}

std::filesystem::path FileSystem::getCachePath(std::string_view relativePath)
{
    return resolvePath(s_rootPath / "cache", relativePath);
}

std::string FileSystem::readTextFile(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::in | std::ios::binary | std::ios::ate);
    if (!file.is_open())
    {
        Log::print("Failed to open file: " + path.string());
        return "";
    }

    const std::streamsize fileSize = file.tellg();
    if (fileSize <= 0)
    {
        return "";
    }

    std::string content(static_cast<size_t>(fileSize), '\0');
    file.seekg(0, std::ios::beg);
    file.read(content.data(), fileSize);

    return content;
}

std::vector<std::string> FileSystem::getDirectories(const std::filesystem::path& path)
{
    std::vector<std::string> directories;
    std::error_code ec;

    if (!std::filesystem::exists(path, ec) || !std::filesystem::is_directory(path, ec))
    {
        return directories;
    }

    constexpr auto options = std::filesystem::directory_options::skip_permission_denied;
    for (const auto& entry : std::filesystem::directory_iterator(path, options, ec))
    {
        if (entry.is_directory(ec))
        {
            directories.push_back(entry.path().filename().string());
        }
    }

    std::sort(directories.begin(), directories.end());
    return directories;
}

size_t FileSystem::getDirectoryCount(const std::filesystem::path& path)
{
    size_t count = 0;
    std::error_code ec;

    if (!std::filesystem::exists(path, ec) || !std::filesystem::is_directory(path, ec))
    {
        return 0;
    }

    constexpr auto options = std::filesystem::directory_options::skip_permission_denied;
    for (const auto& entry : std::filesystem::directory_iterator(path, options, ec))
    {
        if (entry.is_directory(ec))
        {
            ++count;
        }
    }

    return count;
}
