#include "../include/base.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>

void DrawScreen(RenderTexture2D target, int vrWth, int vrHght){
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);
    Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height };
    Rectangle destRec = {
        (GetScreenWidth() - ((float)vrWth * scale)) * 0.5f,
        (GetScreenHeight() - ((float)vrHght * scale)) * 0.5f,
        (float)vrWth * scale,
        (float)vrHght * scale
    };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(target.texture, sourceRec, destRec, origin, 0.0f, WHITE);
}

float realMouse_x(int vrWth, int vrHght){
    // 1. Calculer le facteur d'échelle et les marges (identique à DrawScreen)
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);

    float offsetX = (GetScreenWidth() - (vrWth * scale)) * 0.5f;


    // 2. Convertir la souris physique en souris virtuelle
    return (GetMouseX() - offsetX) / scale;

}

float realMouse_y(int vrWth, int vrHght){
    // 1. Calculer le facteur d'échelle et les marges (identique à DrawScreen)
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);

    float offsetY = (GetScreenHeight() - (vrHght * scale)) * 0.5f;

    return (GetMouseY() - offsetY) / scale;
}

void Init_Function(Function *f){
    f -> capacity = 2;
    f -> size = 0;
    f -> variable = 0;
    f -> stat_stock = malloc(f -> capacity * sizeof(double));

}

void Init_Window(Window *w, int x, int y){
    w -> x = x;
    w -> y = y;
    w -> with = 200;
    w -> height = 200;
    w -> is_dragging = false;
    w ->is_growth = 0;
}


void modification(Function *f){

    if (f -> size >= f ->capacity){
        f ->capacity *= 2;

        double *temp = realloc(f ->stat_stock, f ->capacity * sizeof(double));

        if (temp == NULL){
            printf("Erreur de réallocation ! \n");
            return;
        }

        f ->stat_stock = temp;
    }

    f ->stat_stock[f ->size] = f ->variable;
    f ->size += 1;
}

void Interaction_Window(Window *w, int vrWth, int vrHght, bool *is_global_grab) {


    float virtualMouseX = realMouse_x(vrWth, vrHght);
    float virtualMouseY = realMouse_y(vrWth, vrHght);

    int with_x = w -> x + w -> with;
    int height_y = w -> y + w -> height;

    int whith = w -> with;
    int height = w -> height;
    if (*is_global_grab == false){
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if ((virtualMouseX >= w->x - 5 && virtualMouseX <= w->x + 5)&&
                (virtualMouseY >= w->y + 6 && virtualMouseY <= w->y + w->height - 6)){

                w -> is_growth = 1;
                w->offset_x = virtualMouseX - w->x;
                w->offset_y = virtualMouseY - w->y;
                *is_global_grab = true;
            }

            if ((virtualMouseX >= w->x + 6  && virtualMouseX <= w->x + w->with - 6) &&
                (virtualMouseY >= w->y - 5 && virtualMouseY <= w->y + 5)){

                w -> is_growth = 2;
                w->offset_x = virtualMouseX - w->x;
                w->offset_y = virtualMouseY - w->y;
                *is_global_grab = true;

            }

            if ((virtualMouseX >= w->x + w -> with - 5 && virtualMouseX <= w->x + w -> with + 5)&&
                (virtualMouseY >= w->y + 6 && virtualMouseY <= w->y + w->height - 6)){

                w -> is_growth = 3;
                w->offset_x = virtualMouseX - w->x;
                w->offset_y = virtualMouseY - w->y;
                *is_global_grab = true;
            }

            if ((virtualMouseX >= w->x + 6  && virtualMouseX <= w->x + w->with - 6) &&
                (virtualMouseY >= w->y + w -> height - 5 && virtualMouseY <= w->y + w -> height + 5)){

                w -> is_growth = 4;
                w->offset_x = virtualMouseX - w->x;
                w->offset_y = virtualMouseY - w->y;
                *is_global_grab = true;
            }

            if (virtualMouseX >= w->x + 6  && virtualMouseX <= w->x + w->with - 6 &&
                virtualMouseY >= w->y + 6 && virtualMouseY <= w->y + w->height - 6) {

                w->is_dragging = true;
                w->offset_x = virtualMouseX - w->x;
                w->offset_y = virtualMouseY - w->y;
                *is_global_grab = true;
            }

        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

        if (w->is_growth == 1) {
            double new_x = virtualMouseX - w->offset_x;
            double new_with = with_x - new_x;
            if (new_with >= 50) { // Sécurité : taille minimale
                w->x = new_x;
                w->with = new_with;
            }
        }

        if (w->is_growth == 2) {
            double new_y = virtualMouseY - w->offset_y;
            double new_height = height_y - new_y;
            if (new_height >= 50) { // Sécurité : taille minimale
                w->y = new_y;
                w->height = new_height;
            }
        }

        // --- CORRECTION ICI ---
        if (w->is_growth == 3) {
            w->with = virtualMouseX - w->x; // La largeur = position souris - bord gauche
            if (w->with < 50) w->with = 50; // Sécurité taille minimale
        }

        if (w->is_growth == 4) {
            w->height = virtualMouseY - w->y; // La hauteur = position souris - bord haut
            if (w->height < 50) w->height = 50; // Sécurité taille minimale
        }
        if (w->is_dragging) {

            w->x = virtualMouseX - w->offset_x;
            w->y = virtualMouseY - w->offset_y;

        }
    } else {
        w->is_dragging = false;
        w->is_growth = 0;
    }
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
    DrawRectangle((int)w->x - 5 , (int)w->y - 5, (int)w->with + 10, (int)w->height + 10, BLUE);
    DrawRectangle((int)w->x, (int)w->y, (int)w->with, (int)w->height, BLACK);

    // Dessine la fonction à l'intérieur (avec un pas de 10 pixels par point et une échelle verticale de 20.0)
    // On positionne le départ au début de la fenêtre + un petit décalage
    int pas_x = w -> with/20;
    int pas_y = w -> height/10;

    int origin_x = (int)w->x + w -> with + pas_x - pas_x * f -> size;
    int origin_y = (int)w->y + (int)(w->height / 2); // Centre vertical de la fenêtre

    int base_i = f -> size - (w -> with/pas_x);

    if (base_i <= 0){base_i = 0;}

    DrawFunction(f->stat_stock, &f->size, origin_x, origin_y, pas_x, pas_y, &base_i , color);
}
