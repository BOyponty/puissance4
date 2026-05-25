#include "raylib.h"

int main(void)
{
    InitWindow(600, 400, "Test Raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKBLUE);
        DrawText("Raylib fonctionne !", 180, 180, 24, WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}