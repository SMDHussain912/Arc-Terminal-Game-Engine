#if CONSOLE_H
#define CONSOLE_H
#include <vector>
class Console
{
    private:
        static int Height;
        static int Width;
        static std::vector<std::vector<char>> console;
    public:
        static void Init();

        static void Shutdown();

        static void Clear();

        static void MoveCursor(int x, int y);

        static void HideCursor();

        static void ShowCursor();

        static void Debug(const char* text);

        static void Error(const char* text);
};

#endif