#pragma once

#include <chrono>
#include <cstdint>

class TickManager
{
public:
    TickManager();

    void update();
    
    [[nodiscard]] bool shouldTick();

    [[nodiscard]] float getDeltaTime() const noexcept;
    [[nodiscard]] float getFixedDeltaTime() const noexcept;
    [[nodiscard]] uint64_t getTotalTicks() const noexcept;
    
private:
    uint64_t m_totalTicks = 0;
    float m_accumulator = 0.0f;
    float m_deltaTime = 0.0f;
    std::chrono::steady_clock::time_point m_lastTime;
    static constexpr float FIXED_DELTA_TIME = 1.0f / 20.0f;
};
