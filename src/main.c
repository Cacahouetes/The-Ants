#include "../include/render.h"
#include "../include/stats.h"
#include <math.h>
#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>


double power(double x, int n){

    for (int i = 0; i < n; i ++){
        x *= x;
    }
    return x;
}


int main(void) {
    // Dimensions virtuelles fixes et nombre de fenetres
    const int vrWth = 1200;
    const int vrHght = 600;
    const int n = 1;

    double score = 1.0;
    bool stop = false;
    bool grab = false;

    // Initialisation des fenetres et de leurs fonctions
    Window w[n];
    for (int i = 0; i < n; i++) {
        InitWindows(&w[i], 80 + i * 20, 100, NONE);
        if (w -> type == FONCTION){
            InitFunction(&w[i].f);
        }
    }

    // Fenetre redimensionnable + texture virtuelle filtree
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(vrWth, vrHght, "Jeu");

    RenderTexture2D target = LoadRenderTexture(vrWth, vrHght);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(120);

    float time = 0.0f;

    while (!WindowShouldClose()) {
        float delta_time = GetFrameTime();

        // Mise a jour de la simulation toutes les 0.1s hors pause
        if (!stop) {
            time += delta_time;
            if (time >= 0.1f) {
                score += 0.1;

                if (w[0].type == FONCTION){
                    w[0].f.variable = score + 4.0 * cos(score) + 10*sin(10*score + 2*cos(5*sin(4*score)));
                }
                for (int d = 0; d < n; d++) {
                    if (w[d].type == FONCTION){
                        Modification(&w[d].f);
                    }
                }
                time = 0.0f;
            }
        }

        // Pause / reprise avec Espace
        if (IsKeyPressed(KEY_SPACE)) {
            stop = !stop;
        }

        // Affichage des points de donnees avec Entree
        if (IsKeyPressed(KEY_ENTER)) {
            for (int s = 0; s < n; s++) {
                w[s].f.point = !w[s].f.point;
            }
        }

        // Reinitialisation rapide du panoramique X et Y avec R
        if (IsKeyPressed(KEY_R)) {
            for (int s = 0; s < n; s++) {
                w[s].molette = 0;
                w[s].decalage_y = 0;
            }
        }

        // Gestion des interactions souris/clavier sur chaque fenetre
        for (int s = 0; s < n; s++) {
            InteractionWindow(&w[s], vrWth, vrHght, &grab);
        }

        // Rendu dans la texture virtuelle
        BeginTextureMode(target);
            ClearBackground((Color){28, 30, 38, 255});
            for (int j = n - 1; j >= 0; j--) {
                DrawWindow(&w[j], vrWth, vrHght, stop, GOLD);
                if (w -> type == FONCTION){CalculDrawFunction(&w[j], vrWth, vrHght, stop, GOLD);}
            }
        EndTextureMode();

        // Affichage final mis a l'echelle sur la fenetre
        BeginDrawing();
            ClearBackground(BLACK);
            DrawScreen(target, vrWth, vrHght);
        EndDrawing();
    }

    // Liberation propre des ressources avant de quitter
    for (int t = 0; t < n; t++) {
        FreeFunction(&w[t].f);
    }

    UnloadRenderTexture(target);
    CloseWindow();
    return 0;
}
