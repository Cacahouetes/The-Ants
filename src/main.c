#include "../include/base.h"
#include <raylib.h>
#include <stdlib.h>
#include <math.h>

int virtualWidth = 1200;
int virtualHeight = 600;

double score = 1;
double stat = 0;
double stat_2 = 0;

int capacity = 2;
int size = 0;

int capacity_2 = 2;
int size_2 = 0;



int main(void) {

    // Initialisation d'un tableau
    double *stat_score = malloc(capacity * sizeof(double));

    double *stat_score_2 = malloc(capacity_2 * sizeof(double));



    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(virtualWidth, virtualHeight, "Jeu");

    RenderTexture2D target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);

    // Le timer
    float time = 0.0f;

    while (!WindowShouldClose()) {

        float delta_time = GetFrameTime();

        time += delta_time;

        if (time >= 0.1f){

            // Variable qu'on peux modifier avec une fonction

            score += 0.1;

            stat = cos(score) + 4*sin(10*score);

            stat_2 = cos(10*score) + 4*sin(10*score) + 2*cos(46*score);

            // Fin de la modif


            modification(stat, &stat_score, &capacity, &size);
            modification(stat_2, &stat_score_2, &capacity_2, &size_2);

            time = 0.0f;
        }
        BeginTextureMode(target);
            ClearBackground(DARKGRAY);

            DrawFunction(stat_score, &size, 1, 10, 200, GOLD);
            DrawFunction(stat_score_2, &size_2, 4, 10, 400, BLUE);

        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            DrawScreen(target, virtualWidth, virtualHeight);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
