#include "Time.h"

#include <thread>

std::chrono::steady_clock::time_point Time::lastFrame;
float Time::deltaTime = 0.0f;
float Time::fps = 0.0f;

void Time::Init()
{
    lastFrame = std::chrono::steady_clock::now();
    deltaTime = 0.0f;
    fps = 0.0f;
}

void Time::Update()
{
    auto now = std::chrono::steady_clock::now();

    float dt = std::chrono::duration<float>(now - lastFrame).count();
    lastFrame = now;

    if (dt < 0.0f)
        dt = 0.0f;

    // Limit a large step after a pause or a slow frame.
    constexpr float kMaxDelta = 0.25f;
    if (dt > kMaxDelta)
        dt = kMaxDelta;

    deltaTime = dt;

    if (dt > 0.000001f)
    {
        float instant = 1.0f / dt;
        fps = (fps <= 0.0f) ? instant : (fps * 0.9f + instant * 0.1f);
    }
}

float Time::DeltaTime()
{
    return deltaTime;
}

float Time::FPS()
{
    return fps;
}

void Time::Sleep(unsigned int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
