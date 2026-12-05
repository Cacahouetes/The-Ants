#ifndef GRAPH_H
#define GRAPH_H

#include <raylib.h>
#define MAX_NODES 1000
#define MAX_NEIGHBORS 100

typedef struct Node Node;

typedef struct Node{
    unsigned int ID;//hahhhahhhh unsigned int 
    Color color;
    Node* neighbours[MAX_NEIGHBORS];
    int neighbour_num;
    Vector2 vPos; //à modifier ou remplacer plus tard?? on pourrait faire placer les noeuds automatiquement 
    bool is_selected;
    double size;
} Node;

typedef struct {
    int nodeNum;
    Node nodes[MAX_NODES];
} Graph;

//graph functions
void AddNode(Graph* graph, Vector2 vPos, Color clr);

//node functions
bool AreNeighbours(Node* node, Node* new_neighbour);
void AddNeighbour(Node* node, Node* new_neighbour);
void RenderNode(Node* node);

#endif // GRAPH_H