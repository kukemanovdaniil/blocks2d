#pragma once

#include "src/engine/state/State.hpp"

class MenuState final : public State
{
public:
    void onEnter() override;
    void onExit() override;

protected:
    void onRender() override;

private:
    static constexpr float bgColor[4] = { 0.65f, 0.85f, 1.00f, 1.00f };
};
