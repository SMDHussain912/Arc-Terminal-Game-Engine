#ifndef CONSOLE_H
#define CONSOLE_H

class Console
{
public:
    static void Init();

    static void Shutdown();

    static void Clear();

    // Move the cursor to a 0-based screen cell.
    static void MoveCursor(int x, int y);

    static void HideCursor();

    static void ShowCursor();

    static void Debug(const char* text);

    static void Error(const char* text);
};

#endif
