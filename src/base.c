#include "../include/base.h"
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>

void DrawScreen(RenderTexture2D target, int virtualWidth, int virtualHeight){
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

// Correction : Utilisation de int **t pour modifier le pointeur d'origine
void modification(double variable, double **t, int *capacite, int *size){
    // Correction : Déréférencement des pointeurs (*size et *capacite)
    if (*size >= *capacite){
        *capacite *= 2;

        double *temp = realloc(*t, *capacite * sizeof(double));

        if (temp == NULL){
            printf("Erreur de réallocation ! \n");
            return; // On évite le free(t) risqué ici
        }

        *t = temp; // Met à jour le pointeur d'origine proprement
    }

    (*t)[*size] = variable;
    (*size) += 1;
}

void DrawFunction(double t[], int *size, int x, int y , int offset_y, Color color){

    int dist_x = x;
    int dist_y = y;

    if (*size < 2) return; // Sécurité s'il n'y a pas assez d'éléments
    for (int i = 0; i < *size - 1; i++){
        DrawLine(x * i, t[i]*y + offset_y , x * (i + 1), t[i + 1]*y + offset_y, color);
    }
}
