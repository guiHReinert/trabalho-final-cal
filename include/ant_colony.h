#ifndef ANT_COLONY_H
#define ANT_COLONY_H

#include <limits.h>
#include <time.h>

#include "common.h"
#include "grafo.h"

#define MAX_ITERACOES 10000

void ant_colony(Grafo* grafo);
int ant_traverse(Grafo* grafo, int node, int* best, float** AntPhero, float** AntPhero2);
int calcula_custo(Grafo* grafo, int* solucao);
int most_attractive_node(int node, int* visited, float** AntPhero, int n);
int backtracking(Grafo* grafo, int* solucao, int s, int* best);

float** criar_matriz_float(int num_nodos);
void generate_random_salesman(Grafo* grafo);
void print_graph(Grafo* grafo);
void print_graph2(Grafo* grafo, char* text, float** ant_phero);
void print_solution(Grafo* grafo, int* solucao);

void delay(float tSec);

#endif
