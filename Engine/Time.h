#ifndef TIME_H
#define TIME_H

#include <chrono>

class Time
{
public:
    static void Init();

    static void Update();

    static float DeltaTime();

    static float FPS();

    static void Sleep(unsigned int milliseconds);

private:
    static std::chrono::steady_clock::time_point lastFrame;
    static float deltaTime;
    static float fps;
};

#endif
