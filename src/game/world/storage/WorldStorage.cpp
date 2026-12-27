#include "WorldStorage.hpp"

#include <filesystem>
#include <fstream>
#include <json.hpp>
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/log/Log.hpp"

using json = nlohmann::json;

std::optional<WorldInfo> WorldStorage::createWorld(std::string_view worldName, uint32_t seed)
{
    const std::filesystem::path worldDir = FileSystem::getWorldsPath(worldName);
    std::error_code ec;

    if (std::filesystem::exists(worldDir, ec))
    {
        return std::nullopt;
    }

    if (!std::filesystem::create_directories(worldDir, ec) || ec)
    {
        Log::print("Failed to create world directory: " + ec.message());
        return std::nullopt;
    }

    WorldInfo info;
    info.name = std::string(worldName);
    info.folderName = std::string(worldName);
    info.seed = seed;

    if (!saveWorldInfo(info))
    {
        return std::nullopt;
    }

    return info;
}

bool WorldStorage::saveWorldInfo(const WorldInfo& info)
{
    const std::filesystem::path jsonPath = FileSystem::getWorldsPath(info.folderName) / "world.json";

    json data = {
        { "name", info.name },
        { "seed", info.seed },
        { "playTimeTicks", info.playTimeTicks },
        { "spawnX", info.spawnPoint.x },
        { "spawnY", info.spawnPoint.y },
        { "zoom", info.zoom }
    };

    std::ofstream file(jsonPath, std::ios::out | std::ios::trunc);
    if (!file.is_open())
    {
        Log::print("Failed to write world.json for: " + info.folderName);
        return false;
    }

    file << data.dump(4);
    return true;
}

std::optional<WorldInfo> WorldStorage::loadWorldInfo(std::string_view folderName)
{
    const std::filesystem::path jsonPath = FileSystem::getWorldsPath(folderName) / "world.json";
    const std::string raw = FileSystem::readTextFile(jsonPath);
    if (raw.empty())
    {
        return std::nullopt;
    }

    const json data = json::parse(raw, nullptr, false);
    if (data.is_discarded() || !data.is_object())
    {
        return std::nullopt;
    }

    WorldInfo info;
    info.folderName = std::string(folderName);
    info.name = data.value("name", info.folderName);
    info.seed = data.value("seed", 0);
    info.spawnPoint.x = data.value("spawnX", 0.0f);
    info.spawnPoint.y = data.value("spawnY", -50.0f);
    info.zoom = data.value("zoom", 5.0f);

    return info;
}

std::vector<WorldInfo> WorldStorage::listAllWorlds()
{
    std::vector<WorldInfo> result;
    const auto folders = FileSystem::getDirectories(FileSystem::getWorldsPath());

    for (const auto& folder : folders)
    {
        if (auto info = loadWorldInfo(folder))
        {
            result.push_back(std::move(*info));
        }
    }

    return result;
}
