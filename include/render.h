#ifndef RENDER_H
#define RENDER_H

#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>


// Stocke l'historique dynamique des valeurs d'une fonction et ses bornes
typedef struct {
    double *stat_stock; // Tableau dynamique alloue sur le tas
    int capacity;       // Capacite maximale actuelle avant realloc
    int size;           // Nombre de valeurs actuellement stockees
    double variable;    // Derniere valeur calculee a ajouter
    double val_max;     // Valeur maximale observee dans l'historique
    double val_min;     // Valeur minimale observee dans l'historique
    bool point;         // Affiche ou non des marqueurs sur les points
} Function;

typedef enum{
    NONE,
    FONCTION

} WindowType;
// Represente une fenetre graphique deplacable, redimensionnable et sa courbe
typedef struct {
    double x;                  // Position X du coin haut-gauche (espace virtuel)
    double y;                  // Position Y du coin haut-gauche (espace virtuel)
    double with;               // Largeur de la fenetre
    double height;             // Hauteur de la fenetre
    double offset_x;           // Decallage X entre la souris et le bord au clic
    double offset_y;           // Decallage Y entre la souris et le bord au clic
    bool is_dragging;          // Vrai si la fenetre est en cours de deplacement
    bool is_panning;           // Vrai si l'on navigue dans la courbe (Shift + clic)
    double pan_start_x;        // Position X de la souris au debut du panoramique
    double pan_start_y;        // Position Y de la souris au debut du panoramique
    int pan_start_molette;     // Decalage horizontal initial au debut du pan
    int pan_start_decalage_y;  // Decalage vertical initial au debut du pan
    int is_growth;             // 0: aucun, 1-4: bords (G/H/D/B), 5-8: coins (HG/HD/BG/BD)
    int molette;               // Decalage horizontal dans l'historique de la courbe
    int molette_zoom;          // Ajustement du pas horizontal (zoom X)
    int molette_zoomy;         // Ajustement de l'echelle verticale (zoom Y)
    int decalage_y;            // Decalage vertical en pixels sur l'axe des ordonnees
    WindowType type;
    Function f;
} Window;

/**
 * Affiche la texture virtuelle mise a l'echelle et centree dans la fenetre physique
 *
 * - RenderTexture2D target : texture cible contenant le rendu virtuel
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 */
void DrawScreen(RenderTexture2D target, int vrWth, int vrHght);

/**
 * Convertit la position X actuelle de la souris physique en coordonnees virtuelles
 *
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - Retour : coordonnee X dans l'espace virtuel
 */
float RealMousex(int vrWth, int vrHght);

/**
 * Convertit la position Y actuelle de la souris physique en coordonnees virtuelles
 *
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - Retour : coordonnee Y dans l'espace virtuel
 */
float RealMousey(int vrWth, int vrHght);

/**
 * Initialise une fenetre graphique (position, taille par defaut, etats) et sa fonction interne
 *
 * - Window *w : pointeur vers la structure Window a initialiser
 * - int x : position initiale X dans l'espace virtuel
 * - int y : position initiale Y dans l'espace virtuel
 */
void InitWindows(Window *w, int x, int y, int type);


/**
 * Gere les interactions souris et clavier sur une fenetre : redimensionnement (bords 1-4 et coins 5-8),
 * deplacement (dragging) et panoramique X/Y dans la courbe (Shift gauche + clic gauche)
 *
 * - Window *w : pointeur vers la fenetre concernee
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - bool *is_global_grab : verrou global evitant de saisir plusieurs fenetres a la fois
 */
void InteractionWindow(Window *w, int vrWth, int vrHght, bool *is_global_grab);


/**
 * Dessine le cadre, le bandeau superieur, calcule les pas/zooms et lance DrawFunction
 *
 * - Function *f : pointeur vers la fonction a afficher dans la fenetre
 * - Window *w : pointeur vers la fenetre a dessiner
 * - int vrWth : largeur virtuelle de reference
 * - int vrHght : hauteur virtuelle de reference
 * - bool stop : etat de pause de la simulation
 * - Color color : couleur de la courbe
 */
void DrawWindow(Window *w, int vrWth, int vrHght, bool stop, Color color);



#endif // RENDER_H
