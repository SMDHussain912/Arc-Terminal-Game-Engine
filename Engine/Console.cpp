#include "Console.h"

#include <fstream>
#include <iostream>

namespace
{
constexpr const char* kLogFile = "arc.log";

void Log(const char* level, const char* text)
{
    std::ofstream log(kLogFile, std::ios::app);
    if (!log)
        return;

    log << '[' << level << "] " << (text ? text : "") << '\n';
}
}

void Console::Init()
{
    // Enter the alternate screen, hide the cursor and clear the screen.
    std::cout << "\033[?1049h\033[?25l\033[2J\033[H" << std::flush;
}

void Console::Shutdown()
{
    // Reset text style, show the cursor and leave the alternate screen.
    std::cout << "\033[0m\033[?25h\033[?1049l" << std::flush;
}

void Console::Clear()
{
    std::cout << "\033[2J\033[H" << std::flush;
}

void Console::MoveCursor(int x, int y)
{
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;

    std::cout << "\033[" << (y + 1) << ';' << (x + 1) << 'H' << std::flush;
}

void Console::HideCursor()
{
    std::cout << "\033[?25l" << std::flush;
}

void Console::ShowCursor()
{
    std::cout << "\033[?25h" << std::flush;
}

void Console::Debug(const char* text)
{
    Log("DEBUG", text);
}

void Console::Error(const char* text)
{
    Log("ERROR", text);
}
