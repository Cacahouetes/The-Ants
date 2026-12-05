#include "../include/graph.h"
#include "../include/base.h"
#include <raylib.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>


int virtualWidth = 1280;
int virtualHeight = 720;
Color BACKGROUND_COLOR = (Color){98, 99, 117, 255};

/* j'ai mis ces variables pour raccourcir la
 taille, je voudrais bien remplacer les noms
 virtualWidth et virtualHeight par scrW et scrH */
int scrW = 1280; 
int scrH = 720;

int score = 0;

int main(void) {
    srand(time(NULL));
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(virtualWidth, virtualHeight, "Ants");

    RenderTexture2D target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);

    //--- Initialisation de graphe et noeuds
    Graph test_graph;
    for (int i=0; i<100; i++){
        Vector2 rand_coords = {rand()%scrW, rand()%scrH};
        Color CLR1 = (Color){50, 66, 56, 255};
        Color CLR2 = (Color){36, 43, 48, 255};
        Color clr = ColorLerp(CLR1, CLR2, (double)(rand()%100)/100.0); //ColorLerp permet d'interpoler entre deux couleurs, ici je le fais aléatoirement pour faire des variations
        AddNode(&test_graph, rand_coords, clr);
    }

    //Création de liens aléatoires
    for (int i=0; i<test_graph.nodeNum; i++){
        Node* curr_node = &test_graph.nodes[i];
        int nb_num = rand()%4;
        for (int j=0; j<nb_num; j++){
            int neighour_idx = rand()%test_graph.nodeNum;
            while (neighour_idx == i){
                neighour_idx = rand()%test_graph.nodeNum;
            }
            Node* curr_new_neighbour = &test_graph.nodes[neighour_idx];
            if (!AreNeighbours(curr_node, curr_new_neighbour)){
                AddNeighbour(curr_node, curr_new_neighbour);
                printf("LOG: Added neighbour between %d and %d. \n", curr_node->ID, curr_new_neighbour->ID);
            }
        }
    }
    //---

    while (!WindowShouldClose()) {

        BeginTextureMode(target);
            ClearBackground(BACKGROUND_COLOR);
            for (int i = 0; i < test_graph.nodeNum ; i++){
                Node* curr_node = &test_graph.nodes[i];
                RenderNode(curr_node);
            }

        EndTextureMode();

        BeginDrawing();
            
            
            ClearBackground(BLACK);
            
            DrawScreen(target, virtualWidth, virtualHeight);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
