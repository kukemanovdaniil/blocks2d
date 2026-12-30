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
    static constexpr float bgColor[4] = { 0.05f, 0.05f, 0.05f, 1.0f };
};
