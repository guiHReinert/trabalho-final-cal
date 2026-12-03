#ifndef GRAFO_H
#define GRAFO_H

#include "common.h"

typedef struct{
    int num_vertices;
    int* graus;
    int** matriz; // Matriz de custos
} Grafo;

int main();

Grafo* criar_grafo(int max_vertices);
void printar_grafo(Grafo* grafo);



#endif
