#include "raylib.h"
#include "game.h"
#include "render.h"

// =========================
// MAIN
// =========================

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong");

    Image windowIcon = CreatePongWindowIcon();
    SetWindowIcon(windowIcon);
    UnloadImage(windowIcon);

    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);
    InitAudioDevice();

    Game game;
    InitializeGame(&game);

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        UpdateGame(&game, deltaTime);
        DrawGame(&game);
    }

    UnloadAudioSystem(&game.audio);
    CloseAudioDevice();
    UnloadVisualResources(&game.visuals);
    CloseWindow();

    return 0;
}
