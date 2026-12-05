#ifndef BASE_H
#define BASE_H

#include <raylib.h>

typedef struct {
    int x;
} Fourmi;

/**
 * Affiche le rendu mise à l'echelle de l'ecran
 *
 * target est la structure de RenderTexture2D.
 */
void DrawScreen(RenderTexture2D target, int virtualWidth,int virtualHeight);


/**
 * Modification d'un tableau avec la variable associé
 *
 * int variable : la variable stocke dans le tableau
 *
 * int t[] : le tableau géré par malloc qui stock la variable
 *
 * int *capacite : capacite de stockage du tableau
 *
 * int *size : le nombre d'element stocker dans le tableau
 */

void modification(double variable, double **t, int *capacite, int *size);


/**
 * Affichage du tableau par des lignes
 *
 * int t[] : le tableau de variable
 *
 * int *size : le nombre d'élément dans le jeu
 *
 * int x : distance entre chaque point des absices
 *
 * int y : distance entre chaque point des ordonné
 *
 * int offset_y : la position de base de la fonction
 *
 * Color color : la couleur associé
 */

void DrawFunction(double t[], int *size, int x, int y, int offset_y, Color color);


#endif // BASE_H
