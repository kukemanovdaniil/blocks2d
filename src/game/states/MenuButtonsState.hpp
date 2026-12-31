#pragma once

#include <imgui.h>
#include "src/engine/state/State.hpp"

class MenuButtonsState final : public State
{
public:
    explicit MenuButtonsState(State& parent) noexcept : m_parent(parent) {}

protected:
    void onRender() override;

private:
    State& m_parent;
};
