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

void Init_Function(Function *f){
    f -> capacity = 2;
    f -> size = 0;
    f -> variable = 0;
    f -> stat_stock = malloc(f -> capacity * sizeof(double));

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

void DrawFunction(double t[], int *size, int start_x, int start_y, int step_x, double scale_y, int *offset_i, Color color){
    if (*size < 2) return; // Sécurité s'il n'y a pas assez d'éléments

    for (int i = *offset_i; i < *size - 1; i++){
        // On calcule les positions en tenant compte du point de départ de la fenêtre
        int x1 = start_x + (i * step_x );
        int y1 = start_y - (int)(t[i] * scale_y);      // Moins pour inverser l'axe Y si besoin
        int x2 = start_x + ((i + 1) * step_x );
        int y2 = start_y - (int)(t[i + 1] * scale_y);

        DrawLine(x1, y1, x2, y2, color);
    }
}

void DrawWindow(Function *f, Window *w, Color color){
    // Dessine le fond noir de la fenêtre
    DrawRectangle((int)w->x, (int)w->y, (int)w->with, (int)w->height, BLACK);

    // Dessine la fonction à l'intérieur (avec un pas de 10 pixels par point et une échelle verticale de 20.0)
    // On positionne le départ au début de la fenêtre + un petit décalage
    int origin_x = (int)w->x + w -> with - 10 * f -> size;
    int origin_y = (int)w->y + (int)(w->height / 2); // Centre vertical de la fenêtre

    int base_i = f -> size - (w -> with/10);

    if (base_i <= 0){base_i = 0;}

    DrawFunction(f->stat_stock, &f->size, origin_x, origin_y, 10, 20.0, &base_i , color);
}
