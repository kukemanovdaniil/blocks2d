#include "FileSystem.hpp"

std::filesystem::path FileSystem::s_rootPath;

void FileSystem::init()
{
    s_rootPath = std::filesystem::canonical("/proc/self/exe").parent_path();
    std::filesystem::create_directories(s_rootPath / "data");
    std::filesystem::create_directories(s_rootPath / "cache");
}

std::filesystem::path FileSystem::getDataPath(std::string_view relativePath)
{
    return s_rootPath / "data" / relativePath;
}

std::filesystem::path FileSystem::getCachePath(std::string_view relativePath)
{
    return s_rootPath / "cache" / relativePath;
}

std::filesystem::path FileSystem::getResPath(std::string_view relativePath)
{
    return s_rootPath / "res" / relativePath;
}