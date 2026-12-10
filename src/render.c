#include "../include/render.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

void DrawScreen(RenderTexture2D target, int vrWth, int vrHght) {
    // Ratio minimal pour conserver les proportions sans deformer l'image
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);

    // Hauteur negative sur sourceRec : corrige l'inversion verticale d'OpenGL/RenderTexture
    Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height };

    // Centrage avec bandes noires si le ratio de l'ecran change
    Rectangle destRec = {
        (GetScreenWidth() - ((float)vrWth * scale)) * 0.5f,
        (GetScreenHeight() - ((float)vrHght * scale)) * 0.5f,
        (float)vrWth * scale,
        (float)vrHght * scale
    };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(target.texture, sourceRec, destRec, origin, 0.0f, WHITE);
}

float RealMousex(int vrWth, int vrHght) {
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);
    float offsetX = (GetScreenWidth() - (vrWth * scale)) * 0.5f;
    return (GetMouseX() - offsetX) / scale;
}

float RealMousey(int vrWth, int vrHght) {
    float scale = fminf((float)GetScreenWidth() / vrWth, (float)GetScreenHeight() / vrHght);
    float offsetY = (GetScreenHeight() - (vrHght * scale)) * 0.5f;
    return (GetMouseY() - offsetY) / scale;
}



void InitWindows(Window *w, int x, int y, int type){
    w->x = x;
    w->y = y;
    w->with = 280;
    w->height = 230;
    w->offset_x = 0.0;
    w->offset_y = 0.0;
    w->is_dragging = false;
    w->is_panning = false;
    w->pan_start_x = 0.0;
    w->pan_start_y = 0.0;
    w->pan_start_molette = 0;
    w->pan_start_decalage_y = 0;
    w->is_growth = 0;
    w->molette = 0;
    w->molette_zoom = 0;
    w->molette_zoomy = 0;
    w->decalage_y = 0;

    w -> type = type;
}



void InteractionWindow(Window *w, int vrWth, int vrHght, bool *is_global_grab) {
    float virtualMouseX = RealMousex(vrWth, vrHght);
    float virtualMouseY = RealMousey(vrWth, vrHght);

    // Reinitialisation rapide du panoramique X et Y avec R
    if (IsKeyPressed(KEY_R)) {
            w -> molette = 0;
            w -> decalage_y = 0;
    }

    double right_edge = w->x + w->with;
    double bottom_edge = w->y + w->height;
    const double margin = 7.0;

    if (!(*is_global_grab) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        // 4 coins (prioritaires sur les bords) : 5=HG, 6=HD, 7=BG, 8=BD
        bool on_top_left = (fabs(virtualMouseX - w->x) <= margin) && (fabs(virtualMouseY - w->y) <= margin);
        bool on_top_right = (fabs(virtualMouseX - right_edge) <= margin) && (fabs(virtualMouseY - w->y) <= margin);
        bool on_bottom_left = (fabs(virtualMouseX - w->x) <= margin) && (fabs(virtualMouseY - bottom_edge) <= margin);
        bool on_bottom_right = (fabs(virtualMouseX - right_edge) <= margin) && (fabs(virtualMouseY - bottom_edge) <= margin);

        // 4 bords : 1=gauche, 2=haut, 3=droite, 4=bas
        bool on_left = (fabs(virtualMouseX - w->x) <= margin) &&
                       (virtualMouseY > w->y + margin && virtualMouseY < bottom_edge - margin);

        bool on_top = (fabs(virtualMouseY - w->y) <= margin) &&
                      (virtualMouseX > w->x + margin && virtualMouseX < right_edge - margin);

        bool on_right = (fabs(virtualMouseX - right_edge) <= margin) &&
                        (virtualMouseY > w->y + margin && virtualMouseY < bottom_edge - margin);

        bool on_bottom = (fabs(virtualMouseY - bottom_edge) <= margin) &&
                         (virtualMouseX > w->x + margin && virtualMouseX < right_edge - margin);

        // Interieur de la fenetre
        bool inside = (virtualMouseX > w->x + margin && virtualMouseX < right_edge - margin) &&
                      (virtualMouseY > w->y + margin && virtualMouseY < bottom_edge - margin);

        if (on_top_left) {
            w->is_growth = 5;
            w->offset_x = virtualMouseX - w->x;
            w->offset_y = virtualMouseY - w->y;
            *is_global_grab = true;
        } else if (on_top_right) {
            w->is_growth = 6;
            w->offset_y = virtualMouseY - w->y;
            *is_global_grab = true;
        } else if (on_bottom_left) {
            w->is_growth = 7;
            w->offset_x = virtualMouseX - w->x;
            *is_global_grab = true;
        } else if (on_bottom_right) {
            w->is_growth = 8;
            *is_global_grab = true;
        } else if (on_left) {
            w->is_growth = 1;
            w->offset_x = virtualMouseX - w->x;
            *is_global_grab = true;
        } else if (on_top) {
            w->is_growth = 2;
            w->offset_y = virtualMouseY - w->y;
            *is_global_grab = true;
        } else if (on_right) {
            w->is_growth = 3;
            *is_global_grab = true;
        } else if (on_bottom) {
            w->is_growth = 4;
            *is_global_grab = true;
        } else if (inside) {
            w->is_dragging = true;
            w->offset_x = virtualMouseX - w->x;
            w->offset_y = virtualMouseY - w->y;
            *is_global_grab = true;
        }
    }

    // 1. Activation du panoramique (clic droit a l'interieur)
    if (!(*is_global_grab) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        bool insides = (virtualMouseX > w->x + margin && virtualMouseX < right_edge - margin) &&
                       (virtualMouseY > w->y + margin && virtualMouseY < bottom_edge - margin);

        if (insides) {
            w->is_panning = true;
            w->pan_start_x = virtualMouseX;
            w->pan_start_y = virtualMouseY;
            w->pan_start_molette = w->molette;
            w->pan_start_decalage_y = w->decalage_y;
            *is_global_grab = true;
        }
    }
    // 2. Mise a jour du panoramique tant que le clic droit est maintenu
    if (w->is_panning) {
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            int pas_x = (int)(w->with / (20 + w->molette_zoom));
            if (pas_x < 1) pas_x = 1;

            int delta_index = (int)((virtualMouseX - w->pan_start_x) / pas_x);
            w->molette = w->pan_start_molette + delta_index;

            int delta_y = (int)(virtualMouseY - w->pan_start_y);
            w->decalage_y = w->pan_start_decalage_y + delta_y;

            int max_pan_y = (int)w->height * 10;
            if (w->decalage_y < -max_pan_y) w->decalage_y = -max_pan_y;
            if (w->decalage_y > max_pan_y) w->decalage_y = max_pan_y;
        } else {
            w->is_panning = false;
            *is_global_grab = false;
        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if (w->is_growth == 1) {
            double new_x = virtualMouseX - w->offset_x;
            double new_with = right_edge - new_x;
            if (new_with >= 80.0) {
                w->x = new_x;
                w->with = new_with;
            }
        } else if (w->is_growth == 2) {
            double new_y = virtualMouseY - w->offset_y;
            double new_height = bottom_edge - new_y;
            if (new_height >= 80.0) {
                w->y = new_y;
                w->height = new_height;
            }
        } else if (w->is_growth == 3) {
            double new_with = virtualMouseX - w->x;
            w->with = (new_with < 80.0) ? 80.0 : new_with;
        } else if (w->is_growth == 4) {
            double new_height = virtualMouseY - w->y;
            w->height = (new_height < 80.0) ? 80.0 : new_height;
        } else if (w->is_growth == 5) {
            // Coin haut-gauche : ajuste X, Y, largeur et hauteur (bords droit et bas fixes)
            double new_x = virtualMouseX - w->offset_x;
            double new_with = right_edge - new_x;
            if (new_with >= 80.0) {
                w->x = new_x;
                w->with = new_with;
            }

            double new_y = virtualMouseY - w->offset_y;
            double new_height = bottom_edge - new_y;
            if (new_height >= 80.0) {
                w->y = new_y;
                w->height = new_height;
            }
        } else if (w->is_growth == 6) {
            // Coin haut-droit : ajuste largeur et Y/hauteur (bords gauche et bas fixes)
            double new_with = virtualMouseX - w->x;
            w->with = (new_with < 80.0) ? 80.0 : new_with;

            double new_y = virtualMouseY - w->offset_y;
            double new_height = bottom_edge - new_y;
            if (new_height >= 80.0) {
                w->y = new_y;
                w->height = new_height;
            }
        } else if (w->is_growth == 7) {
            // Coin bas-gauche : ajuste X/largeur et hauteur (bords droit et haut fixes)
            double new_x = virtualMouseX - w->offset_x;
            double new_with = right_edge - new_x;
            if (new_with >= 80.0) {
                w->x = new_x;
                w->with = new_with;
            }

            double new_height = virtualMouseY - w->y;
            w->height = (new_height < 80.0) ? 80.0 : new_height;
        } else if (w->is_growth == 8) {
            // Coin bas-droit : ajuste largeur et hauteur (bords gauche et haut fixes)
            double new_with = virtualMouseX - w->x;
            w->with = (new_with < 80.0) ? 80.0 : new_with;

            double new_height = virtualMouseY - w->y;
            w->height = (new_height < 80.0) ? 80.0 : new_height;
        } else if (w->is_dragging) {
            w->x = virtualMouseX - w->offset_x;
            w->y = virtualMouseY - w->offset_y;
        }
    } else if (!w->is_panning) {
            w->is_dragging = false;
            w->is_growth = 0;
            w->is_panning = false;
            *is_global_grab = false;
    }

}


void DrawWindow(Window *w, int vrWth, int vrHght, bool stop, Color color) {

    Color borderColor = BLUE;
    if (w->is_growth != 0) {
        borderColor = ORANGE;
    } else if (w->is_dragging || w->is_panning) {
        borderColor = SKYBLUE;
    }

    // Cadre exterieur, fond sombre et bandeau superieur
    DrawRectangle((int)w->x - 4, (int)w->y - 4, (int)w->with + 8, (int)w->height + 8, borderColor);
    DrawRectangle((int)w->x, (int)w->y, (int)w->with, (int)w->height, (Color){15, 17, 22, 255});
    DrawRectangle((int)w->x, (int)w->y, (int)w->with, 20, (Color){32, 38, 52, 255});

    // Poignees visuelles discretes aux 4 coins pour le redimensionnement
    const int c_size = 6;
    Color corner_col = (w->is_growth >= 5) ? YELLOW : (Color){120, 175, 255, 180};
    DrawRectangle((int)w->x - 3, (int)w->y - 3, c_size, c_size, corner_col);
    DrawRectangle((int)(w->x + w->with) - 3, (int)w->y - 3, c_size, c_size, corner_col);
    DrawRectangle((int)w->x - 3, (int)(w->y + w->height) - 3, c_size, c_size, corner_col);
    DrawRectangle((int)(w->x + w->with) - 3, (int)(w->y + w->height) - 3, c_size, c_size, corner_col);

    // Informations compactes dans le bandeau du haut
    const char *modeLabel = stop ? "PAUSE" : "LIVE";
    DrawText(TextFormat("%s | X:%d Y:%d", modeLabel, w->molette, w->decalage_y), (int)w->x + 8, (int)w->y + 5, 10, RAYWHITE);

}
