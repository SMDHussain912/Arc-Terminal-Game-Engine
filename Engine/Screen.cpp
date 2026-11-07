#include <sys/ioctl.h>
#include <unistd.h>
#include <termios.h>
#include "Screen.h"
#include <iostream>
#include <cstdlib>

int screen::Width = 0;
int screen::Height = 0;
std::vector<std::vector<char>> screen::Wscreen;
struct panel Objects, Insepctor, Console, Menu;

void screen::InitScreen()
{
    screen::GetTerminalSize();
    screen::Wscreen = std::vector<std::vector<char>>(screen::Height, std::vector<char>(screen::Width, '.'));
    
}
void screen::GetTerminalSize()
{
    struct winsize ws;
    if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0)
    {
        screen::Width = ws.ws_col;
        screen::Height = ws.ws_row;
    }
}

void screen::OnReSize(int signal)
{
    screen::GetTerminalSize();
    screen::UpdateScreenArray();
    screen::clear();
    screen::RenderScreen();
}

void screen::RenderScreen()
{
    screen::clear();
    for(int y=0;y<screen::Wscreen.size();y++)
    {
        for(int x=0;x<screen::Wscreen[y].size();x++)
        {
            std::cout<<screen::Wscreen[y][x];
        }
        std::cout<<"\n";
    }
}

void screen::UpdateScreenArray()
{
    screen::Wscreen = std::vector<std::vector<char>>(screen::Height, std::vector<char>(screen::Width, '.'));
}

void screen::SetPixel(int x, int y, char c)
{
    if (x < 0 || x >= screen::Width)
        return;

    if (y < 0 || y >= screen::Height)
        return;

    screen::Wscreen[y][x] = c;
}

void screen::DrawHorizontalLine(int x, int y, int length, char c)
{
    for (int i = 0; i < length; i++)
    {
        screen::SetPixel(x + i, y, c);
    }
}

void screen::DrawVerticalLine(int x, int y, int length, char c)
{
    for (int i = 0; i < length; i++)
    {
        screen::SetPixel(x, y + i, c);
    }
}

void screen::DrawRectangle(int x, int y, int width, int height)
{
    screen::DrawHorizontalLine(x, y, width, '-');
    screen::DrawHorizontalLine(x, y + height - 1, width, '-');

    screen::DrawVerticalLine(x, y, height, '|');
    screen::DrawVerticalLine(x + width - 1, y, height, '|');

    screen::SetPixel(x, y, '+');
    screen::SetPixel(x + width - 1, y, '+');

    screen::SetPixel(x, y + height - 1, '+');
    screen::SetPixel(x + width - 1, y + height - 1, '+');
}

void screen::DestroyScreen()
{
    screen::Wscreen.clear();
}

void screen::clear()
{
    std::system("clear");
}