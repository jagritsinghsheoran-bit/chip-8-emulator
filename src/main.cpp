#include <array>
#include <chrono>

#include "raylib.h"

#include "chip8.hpp"

//raylib stuff
namespace
{
    constexpr int scale = 15;
    constexpr int screenWidth = 64 * scale;
    constexpr int screenHeight = 32 * scale;
    constexpr int fps = 60;
}

namespace
{
    constexpr std::array<int,16> keymap
    {
        KEY_X, KEY_ONE, KEY_TWO, KEY_THREE,   // 0 1 2 3
        KEY_Q, KEY_W, KEY_E, KEY_A,           // 4 5 6 7
        KEY_S, KEY_D, KEY_Z, KEY_C,           // 8 9 A B
        KEY_FOUR, KEY_R, KEY_F, KEY_V         // C D E F
    };
}


int main()
{
    InitWindow(screenWidth,screenHeight,"raylib example - basic window");
    SetTargetFPS(fps);
    Chip8 chip8;
    chip8.LoadRom("roms/tetris.ch8");
    while(!WindowShouldClose())//detect if the window close key has been pressed -> esc or the top right thingy ig
    {

        for(int key{0};key<16;++key)
        {
            chip8.setKey(key,IsKeyDown(keymap[key]));
        }
        for(std::size_t i{0};i<12;i++)
        {
            chip8.cycle();
        }
        chip8.tickTimers(); 
        BeginDrawing();
        ClearBackground(BLACK);
        for (int row = 0; row < 32; ++row)
            for (int col = 0; col < 64; ++col)
                if (chip8.video()[row * 64 + col] != 0)
                    DrawRectangle(col * scale, row * scale, scale, scale, RAYWHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}