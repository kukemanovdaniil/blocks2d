#include "TickManager.hpp"

#include <algorithm>

TickManager::TickManager()
{
    m_lastTime = std::chrono::steady_clock::now();
}

float TickManager::getDeltaTime() const noexcept
{
    return m_deltaTime;
}

float TickManager::getFixedDeltaTime() const noexcept
{
    return FIXED_DELTA_TIME;
}

uint64_t TickManager::getTotalTicks() const noexcept
{
    return m_totalTicks;
}

void TickManager::update()
{
    const auto currentTime = std::chrono::steady_clock::now();
    m_deltaTime = std::chrono::duration<float>(currentTime - m_lastTime).count();
    m_lastTime = currentTime;
    m_deltaTime = std::min(m_deltaTime, 0.25f);
    m_accumulator += m_deltaTime;
    
    ++m_frameCount;
    m_fpsTimer += m_deltaTime;

    if (m_fpsTimer >= 1.0f)
    {
        m_fps = m_frameCount;
        m_frameCount = 0;
        m_fpsTimer -= 1.0f;
    }

}

bool TickManager::shouldTick()
{
    if (m_accumulator >= FIXED_DELTA_TIME)
    {
        m_accumulator -= FIXED_DELTA_TIME;
        m_totalTicks++;
        return true;
    }
    return false;
}