#include "../include/base.h"
#include <raylib.h>
#include <stdlib.h>
#include <math.h>

int vrWth = 1200;
int vrHght = 600;

double score = 1;

Function f1;
Window w1;

bool stop = false;



int main(void) {

    // Initialisation d'un tableau
    Init_Function(&f1);

    w1.x = 100;
    w1.y = 100;
    w1.with = 200;
    w1.height = 200;

    w1.is_dragging = false;
    w1.is_growth = false;

    int mx_i = 0;
    int my_i = 0;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(vrWth, vrHght, "Jeu");

    RenderTexture2D target = LoadRenderTexture(vrWth, vrHght);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);

    // Le timer
    float time = 0.0f;

    while (!WindowShouldClose()) {

        float delta_time = GetFrameTime();

        time += delta_time;

        if (stop == false){
            if (time >= 0.1f){

                // Variable qu'on peux modifier avec une fonction

                score += 0.1;

                f1.variable = cos(score) + 4*sin(10*score);

                // Fin de la modif


                modification(f1.variable, &f1.stat_stock, &f1.capacity, &f1.size);

                time = 0.0f;
            }
        }

        if (IsKeyPressed(KEY_SPACE)){
            stop =  !stop;
        }


        Interaction_Window(&w1, vrWth, vrHght);

        BeginTextureMode(target);
            ClearBackground(DARKGRAY);

            DrawWindow(&f1, &w1, GOLD);

        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            DrawScreen(target, vrWth, vrHght);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
