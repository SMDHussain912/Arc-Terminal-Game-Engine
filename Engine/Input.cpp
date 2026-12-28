#include "Input.h"

#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <fcntl.h>
#include <string_view>
#include <termios.h>
#include <unistd.h>
#include <vector>

namespace
{
constexpr auto kHoldTimeout = std::chrono::milliseconds(250);

struct termios g_originalTermios{};
int g_originalFlags = -1;
bool g_rawMode = false;
bool g_mouseReporting = false;

bool g_down[KEY_COUNT] = {};
bool g_held[KEY_COUNT] = {};
bool g_pressed[KEY_COUNT] = {};
bool g_released[KEY_COUNT] = {};
std::chrono::steady_clock::time_point g_lastEvent[KEY_COUNT];

std::vector<unsigned char> g_pending;
Key g_lastKey = KEY_UNKNOWN;

int g_mouseX = 0;
int g_mouseY = 0;
MouseButton g_mouseHeld = MOUSE_NONE;
MouseButton g_mousePressed = MOUSE_NONE;

void DisableRawMode()
{
    if (!g_rawMode)
        return;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_originalTermios);

    if (g_originalFlags != -1)
        fcntl(STDIN_FILENO, F_SETFL, g_originalFlags);

    g_rawMode = false;
}

void EnableRawMode()
{
    if (g_rawMode)
        return;

    if (tcgetattr(STDIN_FILENO, &g_originalTermios) == -1)
        return;

    static bool atexitRegistered = false;
    if (!atexitRegistered)
    {
        atexit(DisableRawMode);
        atexitRegistered = true;
    }

    struct termios raw = g_originalTermios;

    // IXON is off so Ctrl+Q is delivered as a normal byte.
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_lflag &= ~(ICANON | ECHO | IEXTEN);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
        return;

    g_originalFlags = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (g_originalFlags != -1)
        fcntl(STDIN_FILENO, F_SETFL, g_originalFlags | O_NONBLOCK);

    g_rawMode = true;
}

bool IsValidKey(Key key)
{
    int value = static_cast<int>(key);
    return value >= 0 && value < KEY_COUNT;
}

void PressKey(Key key, std::chrono::steady_clock::time_point now)
{
    if (!IsValidKey(key))
        return;

    int index = static_cast<int>(key);

    g_down[index] = true;
    g_lastKey = key;

    if (!g_held[index])
    {
        g_held[index] = true;
        g_pressed[index] = true;
    }

    g_lastEvent[index] = now;
}

Key MapCharacter(unsigned char c)
{
    switch (c)
    {
        case 'w': case 'W': return KEY_W;
        case 's': case 'S': return KEY_S;
        case 'a': case 'A': return KEY_A;
        case 'd': case 'D': return KEY_D;

        case '\r': case '\n': return KEY_ENTER;
        case 127: case 8: return KEY_BACKSPACE;
        case 17: return KEY_CTRL_Q;

        default: return KEY_UNKNOWN;
    }
}

Key MapArrow(unsigned char finalByte)
{
    switch (finalByte)
    {
        case 'A': return KEY_UP;
        case 'B': return KEY_DOWN;
        case 'C': return KEY_RIGHT;
        case 'D': return KEY_LEFT;
        default: return KEY_UNKNOWN;
    }
}

MouseButton MapMouseButton(int code, bool& wheel)
{
    wheel = false;

    if (code == 64)
    {
        wheel = true;
        return MOUSE_SCROLL_UP;
    }

    if (code == 65)
    {
        wheel = true;
        return MOUSE_SCROLL_DOWN;
    }

    switch (code & 3)
    {
        case 0: return MOUSE_LEFT;
        case 1: return MOUSE_MIDDLE;
        case 2: return MOUSE_RIGHT;
        default: return MOUSE_NONE;
    }
}

void ParseMouseEvent(std::string_view params, bool release)
{
    if (params.empty() || params.front() != '<')
        return;

    int values[3] = {0, 0, 0};
    std::size_t pos = 1;

    for (int index = 0; index < 3; ++index)
    {
        if (pos >= params.size() || params[pos] < '0' || params[pos] > '9')
            return;

        int value = 0;
        while (pos < params.size() && params[pos] >= '0' && params[pos] <= '9')
        {
            value = value * 10 + (params[pos] - '0');
            ++pos;
        }
        values[index] = value;

        if (index < 2)
        {
            if (pos >= params.size() || params[pos] != ';')
                return;
            ++pos;
        }
    }

    if (pos != params.size())
        return;

    int code = values[0];
    g_mouseX = values[1] - 1;
    g_mouseY = values[2] - 1;

    code &= ~(4 | 8 | 16);

    if (code & 32)
        return;

    if (release && code == 3)
    {
        g_mouseHeld = MOUSE_NONE;
        return;
    }

    bool wheel = false;
    MouseButton button = MapMouseButton(code, wheel);

    if (button == MOUSE_NONE)
        return;

    if (release)
    {
        if (!wheel && g_mouseHeld == button)
            g_mouseHeld = MOUSE_NONE;
    }
    else
    {
        g_mousePressed = button;
        g_mouseHeld = wheel ? MOUSE_NONE : button;
    }
}

void ParseInput(std::chrono::steady_clock::time_point now)
{
    std::size_t i = 0;

    while (i < g_pending.size())
    {
        unsigned char c = g_pending[i];

        if (c != 27)
        {
            PressKey(MapCharacter(c), now);
            ++i;
            continue;
        }

        if (i + 1 >= g_pending.size())
        {
            PressKey(KEY_ESCAPE, now);
            ++i;
            continue;
        }

        unsigned char next = g_pending[i + 1];

        if (next == '[')
        {
            std::size_t end = i + 2;

            while (end < g_pending.size() &&
                   !(g_pending[end] >= 0x40 && g_pending[end] <= 0x7E))
            {
                ++end;
            }

            if (end >= g_pending.size())
                break; // Incomplete escape sequence. Wait for more bytes.

            unsigned char finalByte = g_pending[end];
            const char* paramsStart = reinterpret_cast<const char*>(g_pending.data() + i + 2);
            std::string_view params(paramsStart, end - (i + 2));

            if (!params.empty() && params.front() == '<' &&
                (finalByte == 'M' || finalByte == 'm'))
            {
                ParseMouseEvent(params, finalByte == 'm');
            }
            else
            {
                PressKey(MapArrow(finalByte), now);
            }

            i = end + 1;
            continue;
        }

        if (next == 'O')
        {
            if (i + 2 >= g_pending.size())
                break; // Incomplete escape sequence. Wait for more bytes.

            PressKey(MapArrow(g_pending[i + 2]), now);
            i += 3;
            continue;
        }

        PressKey(KEY_ESCAPE, now);
        ++i;
    }

    if (i > 0)
    {
        g_pending.erase(g_pending.begin(),
                        g_pending.begin() + static_cast<std::ptrdiff_t>(i));
    }
}

void ReadAvailableInput()
{
    unsigned char buffer[256];

    while (true)
    {
        ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));

        if (count > 0)
        {
            g_pending.insert(g_pending.end(), buffer, buffer + count);
            continue;
        }

        if (count < 0 && errno == EINTR)
            continue;

        break;
    }
}
} // namespace

void Input::Init()
{
    EnableRawMode();

    if (!g_mouseReporting)
    {
        const char enableMouse[] = "\033[?1000h\033[?1006h";
        if (write(STDOUT_FILENO, enableMouse, sizeof(enableMouse) - 1) < 0)
        {
            // Mouse reporting is optional.
        }
        g_mouseReporting = true;
    }
}

void Input::Shutdown()
{
    if (g_mouseReporting)
    {
        const char disableMouse[] = "\033[?1000l\033[?1006l";
        if (write(STDOUT_FILENO, disableMouse, sizeof(disableMouse) - 1) < 0)
        {
            // Nothing else to do.
        }
        g_mouseReporting = false;
    }

    g_pending.clear();
    DisableRawMode();
}

void Input::Update()
{
    auto now = std::chrono::steady_clock::now();

    for (int i = 0; i < KEY_COUNT; ++i)
    {
        g_down[i] = false;
        g_pressed[i] = false;
        g_released[i] = false;
    }

    g_lastKey = KEY_UNKNOWN;
    g_mousePressed = MOUSE_NONE;

    if (g_mouseHeld == MOUSE_SCROLL_UP || g_mouseHeld == MOUSE_SCROLL_DOWN)
        g_mouseHeld = MOUSE_NONE;

    ReadAvailableInput();
    ParseInput(now);

    // A terminal does not report key release. Clear a held key after a
    // short time with no repeat events.
    for (int i = 0; i < KEY_COUNT; ++i)
    {
        if (g_held[i] && !g_down[i] && now - g_lastEvent[i] >= kHoldTimeout)
        {
            g_held[i] = false;
            g_released[i] = true;
        }
    }
}

Key Input::GetKey()
{
    return g_lastKey;
}

bool Input::IsKeyPressed(Key key)
{
    if (!IsValidKey(key))
        return false;

    return g_pressed[static_cast<int>(key)];
}

bool Input::IsKeyDown(Key key)
{
    if (!IsValidKey(key))
        return false;

    return g_down[static_cast<int>(key)];
}

bool Input::IsKeyReleased(Key key)
{
    if (!IsValidKey(key))
        return false;

    return g_released[static_cast<int>(key)];
}

int Input::GetMouseX()
{
    return g_mouseX;
}

int Input::GetMouseY()
{
    return g_mouseY;
}

MouseButton Input::GetMouseButton()
{
    return g_mouseHeld;
}

bool Input::IsMousePressed(MouseButton button)
{
    return g_mousePressed == button;
}
