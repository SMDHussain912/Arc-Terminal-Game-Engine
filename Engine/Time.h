#if TIME_H
#define TIME_H

class Time
{
public:
    static void Init();

    static void Update();

    static float DeltaTime();

    static float FPS();

    static void Sleep(unsigned int milliseconds);
};

#endif