#ifndef STATS_H
#define STATS_H

#include "../include/render.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>


/**
 * Initialise une structure Function et alloue son tableau dynamique initial
 *
 * - Function *f : pointeur vers la structure Function a initialiser
 */
void InitFunction(Function *f);

/**
 * Libere la memoire allouee pour le tableau d'une Function et reinitialise ses compteurs
 *
 * - Function *f : pointeur vers la structure Function a liberer
 */
void FreeFunction(Function *f);

/**
 * Parcourt l'historique des valeurs pour mettre a jour val_min et val_max
 *
 * - Function *f : pointeur vers la structure Function dont on met a jour les bornes
 */
void ValMax(Function *f);

/**
 * Ajoute f->variable dans stat_stock (en agrandissant le tableau si necessaire) et met a jour les bornes
 *
 * - Function *f : pointeur vers la structure Function a modifier
 */
void Modification(Function *f);

/**
 * Dessine la grille X/Y selon l'echelle, les graduations de valeurs, les points et la courbe
 *
 * - Function *f : pointeur vers la fonction a tracer
 * - Window *w : pointeur vers la fenetre contenant le graphique
 * - int start_x : abscisse de depart du trace
 * - int start_y : ordonnee de reference de la valeur 0.0 (incluant decalage_y)
 * - int step_x : espacement horizontal en pixels entre deux points consecutifs
 * - double scale_y : pixels par unite de valeur sur l'axe des ordonnees
 * - int *offset_i : pointeur vers l'index de depart calcule pour la fenetre
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - Color color : couleur de la courbe
 */
void DrawFunction(Function *f, Window *w, int start_x, int start_y, int step_x, double scale_y, int *offset_i, int vrWth, int vrHght, Color color);

/**
 * Dessine le cadre, le bandeau superieur, calcule les pas/zooms et lance DrawFunction
 *
 * - Window *w : pointeur vers la fenetre a dessiner
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - bool stop : etat de pause de la simulation
 * - Color color : couleur de la courbe
 *
 */

void CalculDrawFunction(Window *w, int vrWth, int vrHght, bool stop, Color color);
#endif // STATS_H
