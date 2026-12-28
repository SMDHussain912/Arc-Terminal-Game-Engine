#ifndef INPUT_H
#define INPUT_H

enum Key
{
    KEY_W,
    KEY_S,
    KEY_A,
    KEY_D,

    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,

    KEY_ESCAPE,
    KEY_ENTER,
    KEY_BACKSPACE,
    KEY_CTRL_Q,

    KEY_COUNT,
    KEY_UNKNOWN = KEY_COUNT
};

enum MouseButton
{
    MOUSE_NONE,
    MOUSE_LEFT,
    MOUSE_MIDDLE,
    MOUSE_RIGHT,
    MOUSE_SCROLL_UP,
    MOUSE_SCROLL_DOWN
};

class Input
{
public:
    static void Init();

    static void Shutdown();

    static void Update();

    // Returns the last key event from the current frame.
    static Key GetKey();

    // True only in the frame when the key goes from up to down.
    static bool IsKeyPressed(Key key);

    // True when the key has an input event in the current frame.
    static bool IsKeyDown(Key key);

    // True in the frame when a held key expires after no more input events.
    static bool IsKeyReleased(Key key);

    // Mouse coordinates are 0-based screen cells.
    static int GetMouseX();

    static int GetMouseY();

    // Returns the held mouse button. Wheel values last for one frame.
    static MouseButton GetMouseButton();

    // True only in the frame when the button or wheel is pressed.
    static bool IsMousePressed(MouseButton button);
};

#endif
