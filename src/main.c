#include "../include/base.h"
#include <raylib.h>

int virtualWidth = 1200;
int virtualHeight = 600;

int score = 0;

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(virtualWidth, virtualHeight, "Ants");

    RenderTexture2D target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginTextureMode(target);
            ClearBackground(DARKGRAY);

        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            DrawScreen(target, virtualWidth, virtualHeight);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
