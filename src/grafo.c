#include "grafo.h"

Grafo* criar_grafo(int max_vertices){
  Grafo* grafo = (Grafo*)malloc(sizeof(Grafo));
  if(!grafo){
    printf("Nao foi possivel criar o grafo.\n");
    return NULL;
  }
  grafo->num_vertices = max_vertices;
  grafo->graus = (int*)calloc(max_vertices, sizeof(int));
  if(!grafo->graus){
    printf("Nao foi possivel criar a lista de graus do grafo.\n");
    return NULL;
  }

  grafo->matriz = (int**)malloc(sizeof(int*)*max_vertices);
  if(!grafo->matriz) {
    printf("Nao foi possivel criar a matriz de custos");
    return NULL;
  }

  for(int i=0; i < max_vertices; i++) {
    grafo->matriz[i] = (int*)malloc(sizeof(int)*max_vertices);
    if(!grafo->matriz[i]) {
      printf("Nao foi possivel criar a matriz de custos");
      return NULL;
    }
  }
  return grafo;
}

void printar_grafo(Grafo* grafo) {
  printf("[\n");
  for(int i=0; i<grafo->num_vertices; i++) {
    for(int j=0; j<grafo->num_vertices; j++) {
      printf("%d\t", grafo->matriz[i][j]);
    }
    printf("\n");
  }
  printf("]\n");
}
