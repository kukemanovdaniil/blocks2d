#include "FileSystem.hpp"
#include "engine/log/Log.hpp"

#include <fstream>
#include <sstream>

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

std::string FileSystem::readTextFile(const std::filesystem::path &path)
{
    std::ifstream file(path);
    if (!file.is_open()) 
    {
        Log::print("File reading failed");
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}