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

    KEY_UNKNOWN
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

    private:
        static bool keys[256];

    public:

        static void Init();

        static void Shutdown();

        static void Update();

        static Key GetKey();

        static bool IsKeyPressed(Key key);

        static int GetMouseX();


        static int GetMouseY();

        static MouseButton GetMouseButton();

        static bool IsMousePressed(MouseButton button);
};

#endif