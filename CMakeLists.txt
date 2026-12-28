cmake_minimum_required(VERSION 3.20)

project(ArcEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ArcEngine
    main.cpp
    Engine/Console.cpp
    Engine/Input.cpp
    Engine/Screen.cpp
    Engine/Time.cpp
)

target_include_directories(ArcEngine PRIVATE
    Engine
)

target_compile_options(ArcEngine PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)
