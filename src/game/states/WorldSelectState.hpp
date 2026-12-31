#pragma once

#include <imgui.h>
#include <string>
#include <vector>

#include "src/engine/state/State.hpp"
#include "src/game/world/info/WorldInfo.hpp"

class WorldSelectState final : public State
{
public:
    explicit WorldSelectState(State& parent) noexcept : m_parent(parent) {}

    void onEnter() override;

protected:
    void onRender() override;

private:
    State& m_parent;
    std::vector<WorldInfo> m_worlds;
};
