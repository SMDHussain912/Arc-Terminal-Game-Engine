#ifndef SCREEN_H
#define SCREEN_H

#include <vector>

class screen
{
private:
    static int Width;
    static int Height;
    static std::vector<std::vector<char>> Wscreen;

public:
    static void InitScreen();

    static void GetTerminalSize();

    // Signal handler. It only marks that the screen must resize.
    static void OnReSize(int signal);

    // Applies a pending resize. Call this from the main loop.
    static void HandleResize();

    // Clears the screen buffer with the background character.
    static void clear();

    static void RenderScreen();

    static void SetPixel(int x, int y, char c);

    static void DrawText(int x, int y, const char* text);

    static void DrawVerticalLine(int x, int y, int length, char c);

    static void DrawHorizontalLine(int x, int y, int length, char c);

    static void DrawRectangle(int x, int y, int width, int height);

    static void DrawChar(int x, int y, char c);

    static void UpdateScreenArray();

    static void DestroyScreen();

    static int GetWidth();

    static int GetHeight();
};

#endif
