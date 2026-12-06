#include "../include/base.h"
#include <raylib.h>
#include <stdlib.h>
#include <math.h>

int vrWth = 1200;
int vrHght = 600;

double score = 1;

Function f1;
Window w1;

Function f2;
Window w2;

bool stop = false;

bool grab = false;



int main(void) {

    // Initialisation d'un tableau
    Init_Function(&f1);

    Init_Window(&w1, 100, 100);

    Init_Function(&f2);

    Init_Window(&w2, 200, 300);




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

                f2.variable = (10*cos(score) + 2*sin(5*score/3)) / 10;

                // Fin de la modif


                modification(&f1);

                modification(&f2);

                time = 0.0f;
            }
        }

        if (IsKeyPressed(KEY_SPACE)){
            stop =  !stop;
        }

        Interaction_Window(&w1, vrWth, vrHght, &grab);
        Interaction_Window(&w2, vrWth, vrHght, &grab);

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            grab = true;
        }else { grab = false;}

        BeginTextureMode(target);
            ClearBackground(DARKGRAY);

            DrawWindow(&f2, &w2, RED);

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
