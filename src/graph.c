#include "../include/graph.h"
#include <stdbool.h>

void AddNode(Graph* graph, Vector2 vPos, Color clr){
        
    Node test_node = {graph->nodeNum, clr, { 0 }, 0, vPos}; 
    graph->nodes[graph->nodeNum] = test_node;
    graph->nodeNum++;
}

bool AreNeighbours(Node* node, Node* new_neighbour){
    for (int i=0; i<node->neighbour_num; i++){
        if(node->neighbours[i]->ID == new_neighbour->ID){
            return true;
        }
    }
    return false;
}

void AddNeighbour(Node* node, Node* new_neighbour){
    node->neighbours[node->neighbour_num] = new_neighbour;
    node->neighbour_num++;
}


void RenderNode(Node* node){
    for (int i=0; i <node->neighbour_num; i++){
        //TODO: faire un système de couche pour tracer tous les chemins avant de dessiner les noeuds
        Node* curr_nbr = node->neighbours[i];
        DrawLine(node->vPos.x, node->vPos.y, curr_nbr->vPos.x, curr_nbr->vPos.y, WHITE);
    }
    DrawCircle(node->vPos.x, node->vPos.y, 10, node->color);
}