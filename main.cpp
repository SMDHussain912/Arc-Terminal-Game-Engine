#include <cmath>
#include <csignal>
#include <string>

#include "Console.h"
#include "Input.h"
#include "Screen.h"
#include "Time.h"

int main()
{
    Input::Init();
    Console::Init();
    std::signal(SIGWINCH, screen::OnReSize);
    screen::InitScreen();
    Time::Init();

    float playerX = static_cast<float>(screen::GetWidth() / 2);
    float playerY = static_cast<float>(screen::GetHeight() / 2);

    constexpr float kPlayerSpeed = 20.0f;
    constexpr float kDiagonal = 0.70710678f;
    bool running = true;

    while (running)
    {
        Input::Update();
        Time::Update();
        screen::HandleResize();

        if (Input::IsKeyPressed(KEY_CTRL_Q))
            break;

        float moveX = 0.0f;
        float moveY = 0.0f;

        if (Input::IsKeyDown(KEY_A) || Input::IsKeyDown(KEY_LEFT))
            moveX -= 1.0f;
        if (Input::IsKeyDown(KEY_D) || Input::IsKeyDown(KEY_RIGHT))
            moveX += 1.0f;
        if (Input::IsKeyDown(KEY_W) || Input::IsKeyDown(KEY_UP))
            moveY -= 1.0f;
        if (Input::IsKeyDown(KEY_S) || Input::IsKeyDown(KEY_DOWN))
            moveY += 1.0f;

        if (moveX != 0.0f && moveY != 0.0f)
        {
            moveX *= kDiagonal;
            moveY *= kDiagonal;
        }

        playerX += moveX * kPlayerSpeed * Time::DeltaTime();
        playerY += moveY * kPlayerSpeed * Time::DeltaTime();

        const int maxX = screen::GetWidth() - 1;
        const int maxY = screen::GetHeight() - 1;
        const float minY = (screen::GetHeight() > 1) ? 1.0f : 0.0f;

        if (playerX < 0.0f)
            playerX = 0.0f;
        if (playerY < minY)
            playerY = minY;
        if (playerX > static_cast<float>(maxX))
            playerX = static_cast<float>(maxX);
        if (playerY > static_cast<float>(maxY))
            playerY = static_cast<float>(maxY);

        screen::clear();

        std::string hud = "Arc Engine | WASD/Arrows: move | Ctrl+Q: quit | FPS: ";
        hud += std::to_string(static_cast<int>(std::lround(Time::FPS())));
        hud += " | Mouse: ";
        hud += std::to_string(Input::GetMouseX());
        hud += ",";
        hud += std::to_string(Input::GetMouseY());
        screen::DrawText(0, 0, hud.c_str());

        screen::SetPixel(static_cast<int>(playerX),
                         static_cast<int>(playerY),
                         '@');

        screen::RenderScreen();
        Time::Sleep(16);
    }

    Input::Shutdown();
    screen::DestroyScreen();
    Console::Shutdown();

    return 0;
}
