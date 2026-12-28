#include "Screen.h"

#include <algorithm>
#include <csignal>
#include <cstdio>
#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>

int screen::Width = 0;
int screen::Height = 0;
std::vector<std::vector<char>> screen::Wscreen;

namespace
{
volatile std::sig_atomic_t g_resizePending = 0;

constexpr int kDefaultWidth = 80;
constexpr int kDefaultHeight = 24;
}

void screen::InitScreen()
{
    GetTerminalSize();
    UpdateScreenArray();
}

void screen::GetTerminalSize()
{
    struct winsize ws{};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0)
    {
        Width = ws.ws_col;
        Height = ws.ws_row;
    }
    else
    {
        Width = kDefaultWidth;
        Height = kDefaultHeight;
    }
}

void screen::OnReSize(int signal)
{
    (void)signal;
    g_resizePending = 1;
}

void screen::HandleResize()
{
    if (!g_resizePending)
        return;

    g_resizePending = 0;

    GetTerminalSize();
    UpdateScreenArray();

    // Clear the terminal once after the size changes.
    std::printf("\033[2J\033[H");
    std::fflush(stdout);
}

void screen::clear()
{
    for (auto& row : Wscreen)
        std::fill(row.begin(), row.end(), '.');
}

void screen::RenderScreen()
{
    if (Wscreen.empty())
        return;

    std::string frame;
    frame.reserve(static_cast<std::size_t>(Height) *
                  (static_cast<std::size_t>(Width) + 16));

    for (int y = 0; y < static_cast<int>(Wscreen.size()); ++y)
    {
        // Move to the start of the row, then write the row in one buffer.
        frame += "\033[";
        frame += std::to_string(y + 1);
        frame += ";1H";
        frame.append(Wscreen[y].begin(), Wscreen[y].end());
    }

    std::cout.write(frame.data(), static_cast<std::streamsize>(frame.size()));
    std::cout.flush();
}

void screen::UpdateScreenArray()
{
    Wscreen.assign(Height, std::vector<char>(Width, '.'));
}

void screen::SetPixel(int x, int y, char c)
{
    if (y < 0 || y >= static_cast<int>(Wscreen.size()))
        return;

    if (x < 0 || x >= static_cast<int>(Wscreen[y].size()))
        return;

    Wscreen[y][x] = c;
}

void screen::DrawText(int x, int y, const char* text)
{
    if (!text)
        return;

    int startX = x;

    for (int i = 0; text[i] != '\0'; ++i)
    {
        if (text[i] == '\n')
        {
            ++y;
            x = startX;
            continue;
        }

        SetPixel(x, y, text[i]);
        ++x;
    }
}

void screen::DrawHorizontalLine(int x, int y, int length, char c)
{
    for (int i = 0; i < length; ++i)
        SetPixel(x + i, y, c);
}

void screen::DrawVerticalLine(int x, int y, int length, char c)
{
    for (int i = 0; i < length; ++i)
        SetPixel(x, y + i, c);
}

void screen::DrawRectangle(int x, int y, int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    DrawHorizontalLine(x, y, width, '-');
    DrawHorizontalLine(x, y + height - 1, width, '-');

    DrawVerticalLine(x, y, height, '|');
    DrawVerticalLine(x + width - 1, y, height, '|');

    SetPixel(x, y, '+');
    SetPixel(x + width - 1, y, '+');

    SetPixel(x, y + height - 1, '+');
    SetPixel(x + width - 1, y + height - 1, '+');
}

void screen::DrawChar(int x, int y, char c)
{
    SetPixel(x, y, c);
}

void screen::DestroyScreen()
{
    Wscreen.clear();
    Width = 0;
    Height = 0;
}

int screen::GetWidth()
{
    return Width;
}

int screen::GetHeight()
{
    return Height;
}
