#include "../include/base.h"
#include <raylib.h>
#include <math.h>


void drawscreen(RenderTexture2D target, int virtualWidth,int virtualHeight){


    float scale = fminf((float)GetScreenWidth() / virtualWidth, (float)GetScreenHeight() / virtualHeight);
    Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height };
    Rectangle destRec = {
        (GetScreenWidth() - ((float)virtualWidth * scale)) * 0.5f,
        (GetScreenHeight() - ((float)virtualHeight * scale)) * 0.5f,
        (float)virtualWidth * scale,
        (float)virtualHeight * scale
    };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(target.texture, sourceRec, destRec, origin, 0.0f, WHITE);
}
