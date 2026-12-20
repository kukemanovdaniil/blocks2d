#pragma once

#include <memory>
#include "src/engine/state/State.hpp"

class MenuState final : public State
{
public:
    void onEnter() override;
    void onExit() override;

    void update() override;
    void render() override;

    void setSubState(std::unique_ptr<State> nextSubState);

private:
    void applyPendingSubState();

    static constexpr float bgColor[4] = { 0.05f, 0.05f, 0.05f, 1.0f };

    std::unique_ptr<State> m_subState;
    std::unique_ptr<State> m_pendingSubState;
};
