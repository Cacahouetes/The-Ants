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

typedef struct {
    double x;           // la position x
    double y;           // la position y
    double with;        // La longuer de l'ecran
    double height;      // La largeur de l'écran
    double offset_x;    // Écart X au moment du clic
    double offset_y;    // Écart Y au moment du clic
    bool is_dragging;   // Indique si la fenêtre est en train d'être déplacée
    int is_growth;
    int molette;
} Window;

/**
 * Affiche le rendu mise à l'echelle de l'ecran
 *
 * target est la structure de RenderTexture2D.
 */
void DrawScreen(RenderTexture2D target, int vrWht,int vrHght);


/**
 * Calcul des coordoné de la souris en fonction de l'ecran
 */
float realMouse_x(int vrWth, int vrHght);
float realMouse_y(int vrWth, int vrHght);

/**
 * Initialisation d'une fonction;
 *
 *
 */
void Init_Function(Function *f);

/**
 * Initialisation d'une Window;
 *
 *
 */
void Init_Window(Window *w, int x, int y);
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

void modification(Function *f);

/** Déplacement de la fenêtre et agrandissement de la fenetre
 *
 */
void Interaction_Window(Window *w, int vrWth, int vrHght, bool *is_global_grab);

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
