#include <iostream>

#include "raylib.h"
namespace
{
    constexpr  int screenWidth=800;
    constexpr int screenHeight=450;
    constexpr std::size_t fps=60;

    constexpr const char* text = "Hello World";
    constexpr int fontSize = 20;
    const int textWidth = MeasureText(text, fontSize);
    const int x = (screenWidth - textWidth) / 2;
    const int y = (screenHeight - fontSize) / 2;
}
int main()
{
    InitWindow(screenWidth,screenHeight,"raylib example - basic window");
    SetTargetFPS(fps);

    while(!WindowShouldClose())//detect if the window close key has been pressed -> esc or the top right thingy ig
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText(text,x,y,20,LIGHTGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}