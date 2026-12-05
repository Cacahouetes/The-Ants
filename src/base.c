#include "../include/base.h"
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>


void Drawscreen(RenderTexture2D target, int virtualWidth,int virtualHeight){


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

void modification(int variable, int t[], int *capacite, int *size){
    if (size >= capacite){

        *capacite *= 2; // capacité du tableau doublé si la size est égale à capacite

        int *temp = realloc( t , *capacite * sizeof(int));

        if (temp == NULL){
            printf("Erreur de réallocation ! \n");
            free(t);
            return;
        }

        t = temp; //le tableau est remis à jour
    }

    t[*size] = variable;
    *size += 1;
}
