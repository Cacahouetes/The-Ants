#ifndef BASE_H
#define BASE_H

#include <raylib.h>

typedef struct {
    int lenght;
    double pos_x;
    double pos_y;
    double vel_x;
    double vel_y;
    double vitesse;
    double vitesse_max;

} Player;

/**
 * Affiche le rendu mise à l'echelle de l'ecran
 *
 * target est la structure de RenderTexture2D.
 */
void drawscreen(RenderTexture2D target, int virtualWidth,int virtualHeight);

#endif // BASE_H
