#ifndef BASE_H
#define BASE_H

#include <raylib.h>

typedef struct {
    int length;
    Vector2 pos;
    Vector2 velocity;
    double vitesse;
    double vitesse_max;

} Player;

/**
 * Affiche le rendu mise à l'echelle de l'ecran
 *
 * target est la structure de RenderTexture2D.
 */
void DrawScreen(RenderTexture2D target, int virtualWidth,int virtualHeight);

#endif // BASE_H
