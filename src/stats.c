
#include "../include/stats.h"
#include "../include/render.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>



void InitFunction(Function *f) {
    f->capacity = 2;
    f->size = 0;
    f->variable = 0.0;
    f->stat_stock = malloc((size_t)f->capacity * sizeof(double));
    f->val_max = 0.0;
    f->val_min = 0.0;
    f->point = false;
}

void FreeFunction(Function *f) {
    if (f->stat_stock != NULL) {
        free(f->stat_stock);
        f->stat_stock = NULL;
    }
    f->size = 0;
    f->capacity = 0;
}

void ValMax(Function *f) {


    if (f->size <= 0) return;

    f->val_max = f->stat_stock[0];
    f->val_min = f->stat_stock[0];

    for (int i = 1; i < f->size; i++) {
        if (f->stat_stock[i] > f->val_max) {
            f->val_max = f->stat_stock[i];
        }
        if (f->stat_stock[i] < f->val_min) {
            f->val_min = f->stat_stock[i];
        }
    }
}

void Modification(Function *f) {
    if (f->size >= f->capacity) {
        int new_capacity = f->capacity * 2;
        double *temp = realloc(f->stat_stock, (size_t)new_capacity * sizeof(double));

        if (temp == NULL) {
            printf("Erreur de reallocation !\n");
            return;
        }

        f->stat_stock = temp;
        f->capacity = new_capacity;
    }

    f->stat_stock[f->size] = f->variable;
    f->size += 1;

    ValMax(f);
}

void DrawFunction(Function *f, Window *w, int start_x, int start_y, int step_x, double scale_y, int *offset_i, int vrWth, int vrHght, Color color) {
    if (f->size < 2) return;

    float virtualMouseX = RealMousex(vrWth, vrHght);
    float virtualMouseY = RealMousey(vrWth, vrHght);

    int start_index = *offset_i - w->molette;
    if (start_index < 0) start_index = 0;
    if (start_index >= f->size - 1) start_index = f->size - 2;

    int end_index = f->size - 1 - w->molette;
    if (end_index > f->size - 1) end_index = f->size - 1;

    BeginScissorMode((int)w->x, (int)w->y, (int)w->with, (int)w->height);

    double safe_scale_y = (scale_y > 0.00001) ? scale_y : 0.00001;
    double raw_step_val = 24.0 / safe_scale_y;

    double val_step = 1.0;
    const double steps[3] = {1.0, 2.0, 5.0};
    int idx = 0;
    double magnitude = 1.0;

    while (val_step < raw_step_val) {
        idx++;
        if (idx >= 3) {
            idx = 0;
            magnitude *= 10.0;
        }
        val_step = steps[idx] * magnitude;
    }

    double top_val = (start_y - (w->y + 22.0)) / safe_scale_y;
    double bottom_val = (start_y - (w->y + w->height)) / safe_scale_y;
    if (top_val < bottom_val) {
        double tmp = top_val;
        top_val = bottom_val;
        bottom_val = tmp;
    }

    double first_tick = floor(bottom_val / val_step) * val_step;
    for (double v = first_tick; v <= top_val + (val_step * 0.5); v += val_step) {
        int gy = start_y - (int)round(v * safe_scale_y);
        if (gy < (int)w->y + 22 || gy > (int)(w->y + w->height)) continue;

        bool is_zero = (fabs(v) < 1e-6);
        Color grid_col = is_zero ? (Color){120, 200, 255, 110} : (Color){255, 255, 255, 24};
        DrawLine((int)w->x + 10, gy, (int)(w->x + w->with), gy, grid_col);

        DrawLine((int)w->x + 7, gy, (int)w->x + 13, gy, is_zero ? SKYBLUE : (Color){200, 210, 225, 170});
        const char *label = (fabs(v - round(v)) < 1e-3) ? TextFormat("%.0f", v) : TextFormat("%.1f", v);
        DrawText(label, (int)w->x + 15, gy - 5, 10, is_zero ? SKYBLUE : (Color){175, 185, 200, 200});
    }

    // 2. Axe des abscisses (X) : pas d'index adapte a step_x (au moins ~34 px entre deux labels)
    int safe_step_x = (step_x > 0) ? step_x : 1;
    int raw_index_step = (int)ceil(34.0 / (double)safe_step_x);
    if (raw_index_step < 1) raw_index_step = 1;

    // Arrondit a une valeur propre (1, 2, 5, 10, 20, 50, 100...)
    int index_step = 1;
    int factors[3] = {2, 5, 10};
    int f_idx = 0;
    while (index_step < raw_index_step) {
        int mult = factors[f_idx % 3];
        if (f_idx % 3 == 0 && f_idx > 0) {
            index_step *= 10;
            f_idx = 0;
        }
        int candidate = (f_idx == 0) ? index_step * 2 : (f_idx == 1) ? index_step * 5 : index_step * 10;
        (void)mult;
        if (f_idx < 2) {
            index_step = candidate;
            f_idx++;
            if (index_step >= raw_index_step) break;
        } else {
            index_step *= 10;
            f_idx = 0;
        }
    }

    // Premier multiple de index_step visible dans la plage [start_index, end_index]
    int first_x_tick = ((start_index + index_step - 1) / index_step) * index_step;
    int bottom_y = (int)(w->y + w->height);

    // Ligne de base horizontale en bas de la fenetre
    DrawLine((int)w->x + 10, bottom_y - 1, (int)(w->x + w->with), bottom_y - 1, (Color){255, 255, 255, 90});

    for (int k = first_x_tick; k <= end_index; k += index_step) {
        int gx = start_x + (k * safe_step_x);
        if (gx < (int)w->x + 10 || gx > (int)(w->x + w->with)) continue;

        bool is_major = (k % (index_step * 2) == 0);
        Color v_grid_col = is_major ? (Color){255, 255, 255, 36} : (Color){255, 255, 255, 18};
        DrawLine(gx, bottom_y, gx, (int)w->y + 20, v_grid_col);

        int tick_h = is_major ? 9 : 5;
        DrawLine(gx, bottom_y, gx, bottom_y - tick_h, is_major ? RAYWHITE : (Color){180, 190, 205, 160});
        DrawText(TextFormat("%d", k), gx + 2, bottom_y - 19, 10, is_major ? LIGHTGRAY : (Color){155, 165, 180, 180});
    }

    // 3. Trace de la courbe et points optionnels
    for (int i = start_index; i < end_index; i++) {
        int x1 = start_x + (i * safe_step_x);
        int y1 = start_y - (int)(f->stat_stock[i] * safe_scale_y);
        int x2 = start_x + ((i + 1) * safe_step_x);
        int y2 = start_y - (int)(f->stat_stock[i + 1] * safe_scale_y);

        if (f->point) {
            DrawCircle(x1, y1, 3.0f, WHITE);
        }

        DrawLineEx((Vector2){(float)x1, (float)y1}, (Vector2){(float)x2, (float)y2}, 2.0f, color);
    }

    // Resume compact des bornes min / max de la courbe
    DrawText(TextFormat("MAX %.1f | MIN %.1f", f->val_max, f->val_min),
             (int)(w->x + w->with) - 135, (int)w->y + 25, 10, (Color){180, 195, 215, 210});

    // Lecture de la valeur sous le curseur lors d'un clic simple dans la zone utile
    bool reading_value = IsMouseButtonDown(KEY_LEFT_SHIFT) && !w->is_dragging && !w->is_panning && w->is_growth == 0;
    if (reading_value) {
        for (int i = start_index; i < end_index; i++) {
            int x1 = start_x + (i * safe_step_x);
            int x2 = start_x + ((i + 1) * safe_step_x);

            if (virtualMouseX >= x1 && virtualMouseX <= x2 &&
                virtualMouseY >= w->y + 22 && virtualMouseY <= w->y + w->height - 6) {
                int y1 = start_y - (int)(f->stat_stock[i] * safe_scale_y);
                DrawCircle(x1, y1, 5.0f, YELLOW);
                DrawRectangle((int)w->x + 16, (int)w->y + 42, 175, 22, (Color){20, 25, 35, 225});
                DrawText(TextFormat("#%d : %.2f", i, f->stat_stock[i]), (int)w->x + 21, (int)w->y + 47, 20, YELLOW);
                break;
            }
        }
    }

    EndScissorMode();
}


void CalculDrawFunction(Window *w, int vrWth, int vrHght, bool stop, Color color){

    float virtualMouseX = RealMousex(vrWth, vrHght);
    float virtualMouseY = RealMousey(vrWth, vrHght);
    // Affichage des points de donnees avec Entree
    if (IsKeyPressed(KEY_ENTER)) {
        w -> f.point = !w -> f.point;
    }

    if (w->is_panning) {
        if (w->molette < 0) w->molette = 0;
        if (w -> f.size > 2 && w->molette > w -> f.size - 2) {
            w->molette = w -> f.size - 2;
        }
    }
    // Calcul des pas X et Y selon la taille, les bornes min/max et les zooms
    int denom_x = 20 + w->molette_zoom;
    if (denom_x < 1) denom_x = 1;
    int pas_x = (int)(w->with / denom_x);
    if (pas_x < 5) pas_x = 5;




    // Permet un dezoom vertical prononce (ex. jusqu'a -100)
    if (w->molette_zoomy < -100) w->molette_zoomy = -100;
    if (w->molette_zoomy > 200)  w->molette_zoomy = 200;



    // Axe vertical gauche a l'interieur de la zone de trace
    DrawLine((int)w->x + 10, (int)w->y + 20, (int)w->x + 10, (int)(w->y + w->height), (Color){255, 255, 255, 120});

    int origin_x = (int)w->x + (int)w->with + (2 * pas_x) - (pas_x * (w -> f.size  - w->molette));
    int origin_y = (int)w->y + (int)(w->height / 2) + w->decalage_y;

    int base_i = w -> f.size  - (int)(w->with / pas_x) - pas_x;
    if (base_i < 0) base_i = 0;

    double range_y = w -> f.val_max - w -> f.val_min;
    double base_scale_y = (range_y > 0.0) ? ((w->height - 40.0) / (2.0 * range_y)) : 20.0;

    float wheel = GetMouseWheelMove();
    bool hover_window = (virtualMouseX >= w->x + 6 && virtualMouseX <= w->x + w->with - 6 &&
                         virtualMouseY >= w->y + 6 && virtualMouseY <= w->y + w->height - 6);

    if (stop && hover_window && wheel != 0.0f) {
        if (IsKeyDown(KEY_LEFT_SHIFT)) {
            w->molette_zoom += (int)wheel * 2;
            if (w->molette_zoom < -10) w->molette_zoom = -10;
            if (w->molette_zoom > (int)(w->with / 2)) w->molette_zoom = (int)(w->with / 2);
        } else if (IsKeyDown(KEY_RIGHT_SHIFT)) {
            // Molette vers le bas (wheel < 0) diminue molette_zoomy -> dezoom
            w->molette_zoomy += (int)wheel * 2;
            if (w->molette_zoomy < -80) w->molette_zoomy = -80;
            if (w->molette_zoomy > 80)  w->molette_zoomy = 80;
        } else {
            w->molette += (int)wheel * 2;
            if (w->molette < 0) w->molette = 0;
            if (w -> f.size > 2 && w->molette > w -> f.size  - 2) w->molette = w -> f.size  - 2;
        }
    } else if (!stop && !w->is_panning) {
        w->molette = 0;
    }

    double zoom_factor_y = pow(1.12, (double)w->molette_zoomy);
    double scale_y = base_scale_y * zoom_factor_y;
    if (scale_y < 0.0001) scale_y = 0.0001;

    DrawFunction(&w -> f,w, origin_x, origin_y, pas_x, scale_y, &base_i, vrWth, vrHght, color);
}
