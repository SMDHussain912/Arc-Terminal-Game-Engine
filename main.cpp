#include <iostream>     // Console output
#include <string>       // std::string
#include <vector>       // Dynamic arrays
#include <memory>       // Smart pointers
#include <chrono>       // Delta time
#include <thread>       // sleep_for()
#include <fstream>      // Save/Open files
#include <filesystem>   // File explorer
#include <algorithm>    // STL algorithms
#include <unordered_map>// Components, resources
#include <functional>   // Callbacks/events
#include <unistd.h>     // read(), usleep()
#include <termios.h>    // Raw mode
#include <fcntl.h>      // Non-blocking input
#include <sys/ioctl.h>  // Terminal size
#include <csignal>
#include "Input.h"
#include "Screen.h"



int main()
{
    Input::Init();
    signal(SIGWINCH, screen::OnReSize);
    screen::InitScreen();
    screen::RenderScreen();
    while (true)
    {
        Input::Update();

        screen::DrawRectangle(100, 25, 10, 10);

        if (Input::IsKeyPressed(KEY_W))
        {
            std::cout << "W\n";
        }

        if (Input::IsKeyPressed(KEY_A))
        {
            std::cout << "A\n";
        }

        if (Input::IsKeyPressed(KEY_CTRL_Q))
        {
            Input::Shutdown();
            screen::DestroyScreen();
            break;
        }

        screen::RenderScreen();
    }
    return 0;
}