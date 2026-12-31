#pragma once

#include <imgui.h>
#include "src/engine/state/State.hpp"

class CreditsState final : public State
{
public:
    explicit CreditsState(State& parent) noexcept : m_parent(parent) {}

    [[nodiscard]] bool blocksParentUpdate() const noexcept override { return true; }

protected:
    void onRender() override;

private:
    State& m_parent;
};
