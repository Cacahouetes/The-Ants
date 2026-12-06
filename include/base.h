#ifndef BASE_H
#define BASE_H

#include <raylib.h>
#include <stdlib.h>

typedef struct {
    int x;
} Fourmi;

typedef struct {
    double* stat_stock;
    int capacity;
    int size;
    double variable;
} Function;

typedef struct{
    double x;
    double y;
    double with;
    double height;
} Window;

/**
 * Affiche le rendu mise à l'echelle de l'ecran
 *
 * target est la structure de RenderTexture2D.
 */
void DrawScreen(RenderTexture2D target, int virtualWidth,int virtualHeight);

/**
 * Initialisation d'une fonction;
 *
 *
 */
void Init_Function(Function *f);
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
 * Affichage d'une fonction graphiquement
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

void DrawFunction(double t[], int *size, int start_x, int start_y, int step_x, double scale_y, int *offset_i, Color color);

/**
 * Affichage de la page avec
 *
 * Function *f : Objet de fonction;
 *
 * Window *w : La window associé;
 *
 *
 * int offset_y : la position de base de la fonction
 *
 * Color color : la couleur associé
 */

void DrawWindow(Function *f, Window *w, Color color);


#endif // BASE_H
