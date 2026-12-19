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

private:
};
