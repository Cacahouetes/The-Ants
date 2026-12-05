#include "../include/graph.h"
#include "../include/base.h"
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>

int NODE_SIZE = 10;
int virtualWidth = 1280;
int virtualHeight = 720;
Color BACKGROUND_COLOR = (Color){31, 31, 32, 255};

/* j'ai mis ces variables pour raccourcir la
 taille, je voudrais bien remplacer les noms
 virtualWidth et virtualHeight par scrW et scrH */
int scrW = 1280; 
int scrH = 720;

int score = 0;

int main(void) {
    int selected_node_ID = -1; //ID du noeud choisi avec la souris, pour l'identifier 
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
        Color CLR1 = (Color){150, 166, 156, 255};
        Color CLR2 = (Color){136, 143, 148, 255};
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

        Vector2 mousePos = GetMousePosition();
        
        //----------UPDATE---------
        //mettre à jour chaque noeud, possible de le mettre en une fonction
        for (int i = 0; i < test_graph.nodeNum ; i++){
            Node* curr_node = &test_graph.nodes[i];

            bool is_touching_mouse = CheckCollisionPointCircle(mousePos, curr_node->vPos, curr_node->size);
            
            curr_node->size = curr_node->is_selected ? NODE_SIZE*1.5 : NODE_SIZE; //opérateur if en un seul ligne (taille = 15 si selectionné, sinon 10), c'est assez stylé
            
            if (!curr_node->is_selected && selected_node_ID == -1){
                curr_node->is_selected = is_touching_mouse && (selected_node_ID != curr_node->ID);
                selected_node_ID = curr_node->ID;
            }else{
                if (!IsMouseButtonDown(0) && !is_touching_mouse){
                    curr_node->is_selected = false;
                    selected_node_ID = -1;
                }
            }
            
            if (curr_node->is_selected){
                if(IsMouseButtonDown(0)){
                    curr_node->vPos = mousePos;
                }
            }

            
        }
        //----------UPDATE---------

        BeginTextureMode(target);
            ClearBackground(BACKGROUND_COLOR);
            //trace chaque chemin entre les noeuds
            for (int i = 0; i < test_graph.nodeNum ; i++){
                Node* curr_node = &test_graph.nodes[i];
                for (int i=0; i < curr_node->neighbour_num; i++){
                    Node* curr_nbr = curr_node->neighbours[i];
                    double dist = Vector2Distance(curr_node->vPos, curr_nbr->vPos);
                    dist = fmin(1.0, fmax(0.0, dist/scrW));

                    //Color line_clr = ColorLerp((Color){189, 112, 117, 200}, (Color){112, 118, 189, 200}, dist);
                    Color line_clr = (Color){100, 100, 100, 150};
                    if (curr_node->is_selected || curr_nbr->is_selected){
                        line_clr = (Color){175, 80, 80, 210};
                    }
                    DrawLineEx(curr_node->vPos, curr_nbr->vPos, 2.0, line_clr);
                    
                }
            }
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
