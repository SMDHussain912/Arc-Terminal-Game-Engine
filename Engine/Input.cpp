#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <iostream>
#include <stdio.h>

#include "Input.h"

struct termios original;

static int mouseX = 0;
static int mouseY = 0;

static MouseButton mouseButton = MOUSE_NONE;

bool Input::keys[256] = { false };

static void ParseMouseEvent()
{
    int button;
    int x;
    int y;

    char end;

    scanf("<%d;%d;%d%c",
          &button,
          &x,
          &y,
          &end);

    mouseX = x;
    mouseY = y;

    switch(button)
    {
        case 0:
            mouseButton = MOUSE_LEFT;
            break;

        case 1:
            mouseButton = MOUSE_MIDDLE;
            break;

        case 2:
            mouseButton = MOUSE_RIGHT;
            break;

        case 64:
            mouseButton = MOUSE_SCROLL_UP;
            break;

        case 65:
            mouseButton = MOUSE_SCROLL_DOWN;
            break;

        default:
            mouseButton = MOUSE_NONE;
            break;
    }
}

void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
}

void enableRawMode()
{
    tcgetattr(STDIN_FILENO, &original);

    atexit(disableRawMode);

    struct termios raw = original;

    raw.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void Input::Init()
{
    enableRawMode();
    printf("\033[?1000h"); // Mouse clicks
    printf("\033[?1006h"); // SGR mouse mode
    fflush(stdout);
}

void Input::Shutdown()
{
    printf("\033[?1000l");
    printf("\033[?1006l");
    fflush(stdout);

    disableRawMode();
}

void Input::Update()
{
    // Reset all keys
    for(int i = 0; i < 256; i++)
    {
        keys[i] = false;
    }

    char c;

    if(read(STDIN_FILENO, &c, 1) == 1)
    {
        keys[(unsigned char)c] = true;
    }
}

Key Input::GetKey()
{
    char c;

    if (read(STDIN_FILENO, &c, 1) == 1)
    {
        if (c == 27)
        {
            char seq[2];

            if (read(STDIN_FILENO, &seq[0], 1) == 1 &&
                read(STDIN_FILENO, &seq[1], 1) == 1)
            {
                if (seq[0] == '[')
                {
                    if(seq[1] == '<')
                    {
                        ParseMouseEvent();
                    }
                    else
                    {
                        switch (seq[1])
                        {
                            case 'A': return KEY_UP;
                            case 'B': return KEY_DOWN;
                            case 'C': return KEY_RIGHT;
                            case 'D': return KEY_LEFT;
                        }
                    }
                }
            }

            return KEY_ESCAPE;
        }

        switch (c)
        {
            case 'w': return KEY_W;
            case 'a': return KEY_A;
            case 's': return KEY_S;
            case 'd': return KEY_D;

            case 10: return KEY_ENTER;
            case 127: return KEY_BACKSPACE;
            case 27: return KEY_ESCAPE;
            case 17: return KEY_CTRL_Q;


            default: return KEY_UNKNOWN;
        }
    }

    return KEY_UNKNOWN;
}

bool Input::IsKeyPressed(Key key)
{
    return keys[key];
}

int Input::GetMouseX()
{
    return mouseX;
}

int Input::GetMouseY()
{
    return mouseY;
}

MouseButton Input::GetMouseButton()
{
    return mouseButton;
}

bool Input::IsMousePressed(MouseButton button)
{
    return mouseButton == button;
}


