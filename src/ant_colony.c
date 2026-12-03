#include "ant_colony.h"

void ant_colony(Grafo* grafo) {

  int* best = malloc(grafo->num_vertices * sizeof(int));
  float** AntPhero = criar_matriz_float(grafo->num_vertices);
  float** AntPhero2 = criar_matriz_float(grafo->num_vertices);
  
  if(best == NULL || AntPhero == NULL || AntPhero2 == NULL){
    printf("Erro ao alocar memoria para a colonia.\n");
    return;
  }

  for(int i = 0; i < grafo->num_vertices; i++){
    best[i] = -1;
  }
  
  for(int i=0; i < grafo->num_vertices; i++){
    for(int j=0; j < grafo->num_vertices; j++){

      AntPhero[i][j] = 0;

      if(i != j){
        AntPhero[i][j] = 1.0 / (float)grafo->num_vertices;
      }

      AntPhero2[i][j] = 0;
    }
  }

  clock_t inicio, fim;
  clock_t inicio_print, fim_print;

  double tempo;
  double tempo_print;

  inicio = clock();
  inicio_print = clock();
  
  int iter = 0;
  float decay;

  while(iter < MAX_ITERACOES){
  // while(1){

    for(int f = 0; f < grafo->num_vertices; f++){
      ant_traverse(grafo, f, best, AntPhero, AntPhero2);
      // ant_traverse(grafo, f, best, AntPhero, AntPhero2);
    }

    /*
            Tempo para impressao do progresso
    */

    fim_print = clock();
    tempo_print = (double)(fim_print - inicio_print) / CLOCKS_PER_SEC;

    if(tempo_print >= 1.0){

      inicio_print = clock();

      // system("clear");
      printf("ITER: %d\n", iter);
      // print_graph2(grafo, "PHERO.", AntPhero);
      print_solution(grafo, best);
    }

    /*
            Decaimento do feromonio
    */

    decay = 1.0 / (float)(grafo->num_vertices*grafo->num_vertices/2);
    // decay = 0.1;

    for(int i=0; i < grafo->num_vertices; i++){
      for(int j=0; j < grafo->num_vertices; j++){

        if(i != j){

          AntPhero[i][j] *= 1.0 - decay;
          AntPhero[i][j] += AntPhero2[i][j];
          
          if(AntPhero[i][j] > 1){
            AntPhero[i][j] = 1;
          }

          AntPhero2[i][j] = 0;
        }
      }
    }

    iter++;
  }

  /*
          Tempo total da Colonia
  */

  fim = clock();

  tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

  printf("\nTempo decorrido: %.3lf s.\n", tempo);
  printf("Iteracoes: %d\n", iter);
  print_solution(grafo, best);
}

int ant_traverse(Grafo* grafo, int node, int* best, float** AntPhero, float** AntPhero2){

  int visited[grafo->num_vertices];
  int solution[grafo->num_vertices];
  int s = 0;
  int next;
  int cost = 0;
  float phero;

  for(int i=0; i < grafo->num_vertices; i++){
    visited[i] = 0;
  }

  next = node;

  while(next != -1 && s < grafo->num_vertices){
    solution[s] = next;
    visited[next] = 1;
    s++;

    if(s < grafo->num_vertices) {
      next = most_attractive_node(next, visited, AntPhero, grafo->num_vertices);
    }
  }

  cost = calcula_custo(grafo, solution);

  phero = (cost > 0) ? 1.0f / (float)cost : 0.0f;

  int n1, n2;

  // Adiciona feromonio pelo caminho escolhido
  for(int i=0; i < grafo->num_vertices-1; i++){
    n1 = solution[i];
    n2 = solution[i+1];
    AntPhero2[n1][n2] += phero;
  }

  // Aresta de retorno
  n1 = solution[grafo->num_vertices-1];
  n2 = solution[0];
  AntPhero2[n1][n2] += phero;

  if(
    calcula_custo(grafo, solution)
    < calcula_custo(grafo, best)
  ){
    for(int i=0; i < grafo->num_vertices; i++){
      best[i] = solution[i];
    }
    printf("BEST (%d)\n", cost);
    print_solution(grafo, solution);
    //print_graph2("PHERO.",AntPhero);
  }
  return cost;
}

int calcula_custo(Grafo* grafo, int* solucao){

  int s = 0;
  for(int i=0; i < grafo->num_vertices; i++){
    if(solucao[i] < 0 || solucao[i] >= grafo->num_vertices){
      return INT_MAX;
    }
  }
  for(int i=1; i < grafo->num_vertices; i++){
    if(grafo->matriz[solucao[i-1]][solucao[i]] < 0){
      return INT_MAX;
    }
    s += grafo->matriz[solucao[i-1]][solucao[i]];
  }
  s += grafo->matriz[solucao[grafo->num_vertices-1]][solucao[0]];

  return s;
}

int most_attractive_node(int node, int* visited, float** AntPhero, int n) {

  int bestNode = -1;
  float phero = 0;

  for(int i = 0; i < n; i++) {
    if(i != node && !visited[i]) {
      if(bestNode == -1 || AntPhero[node][i] > phero) {
        phero = AntPhero[node][i];
        bestNode = i;
      }
    }
  }

  return bestNode;
}

float** criar_matriz_float(int num_nodos) {
  float** matriz = (float**)malloc(sizeof(float*)*num_nodos);
  if(!matriz) {return NULL;}

  for(int i=0; i < num_nodos; i++) {
    matriz[i] = (float*)calloc(num_nodos, sizeof(float));
    if(!matriz[i]) {
      for(int j=0; j < i; j++) {
        free(matriz[j]);
      }
      free(matriz);
      return NULL;
    }
  }
  return matriz;
}

int backtracking(Grafo* grafo, int* solucao, int s, int* best){

  if(s == grafo->num_vertices){
    if(
      calcula_custo(grafo, solucao)
      < calcula_custo(grafo, best)
    ){
      for(int i=0; i < grafo->num_vertices; i++){
        best[i] = solucao[i];
      }
      printf("BEST\n");
      print_solution(grafo, solucao);
    }
    return 1;
  }

  int a; 
  for(int i=0; i < grafo->num_vertices; i++){
    a = 0;
    for(int j=0; j < s; j++){
      if(solucao[j] == i){
        a = 1;
        break;
      }
    }
    if(a == 0){
      solucao[s] = i;
      if(backtracking(grafo, solucao, s+1, best)){
        solucao[s] = -1;
      }
    }
  }
  return 0;
}

void delay(float tSec){
  clock_t tStart, tEnd;
  double sec = 0;
  tStart = clock();
  while(sec < tSec){
    tEnd = clock() - tStart;
    sec = ((double) tEnd) / CLOCKS_PER_SEC;
  }
}

// Grafo aleatorio simetrico
void generate_random_salesman(Grafo* grafo){

  for(int i=0; i<grafo->num_vertices; i++){
    for(int j=0; j<grafo->num_vertices; j++){

        grafo->matriz[i][j] = rand() % 20 + 1;
        grafo->matriz[j][i] = grafo->matriz[i][j];

      if(i == j){
        grafo->matriz[i][j] = 0;
      }
    }
  }
}

void print_graph(Grafo* grafo){

  int i, j;
  printf("==== grafo->matriz ====\n");
  printf("  ");
  for(i=0;i<grafo->num_vertices;i++){
    printf("%2d ", i);
  }
  printf("\n");
  printf("  ");
  for(i=0;i<grafo->num_vertices;i++){
    printf("---");
  }
  printf("\n");
  for(i=0;i<grafo->num_vertices;i++){
    printf("%2d | ", i);
    for(j=0;j<grafo->num_vertices;j++){
      printf("%2d ", grafo->matriz[i][j]);
    }
    printf("\n");
  }
}

void print_graph2(Grafo* grafo, char* text, float** ant_phero){
  int i, j;
  printf("==== %s ====\n", text);
  printf("  ");
  for(i=0;i<grafo->num_vertices;i++){
    printf("%8d ", i);
  }
  printf("\n");
  printf("  ");
  for(i=0;i<grafo->num_vertices;i++){
    printf("---------");
  }
  printf("\n");
  for(i=0;i<grafo->num_vertices;i++){
    printf("%2d | ", i);
    for(j=0;j<grafo->num_vertices;j++){
      if(i!=j){
          if(ant_phero[i][j] > 0.8){
            printf("*%7.3f ", ant_phero[i][j]);
          }else{
            printf("%8.3f ", ant_phero[i][j]);
          }
      }else{
        printf("-------- ");
      }
    }
    printf("\n");
  }
}

void print_solution(Grafo* grafo, int *solucao){
  printf("=> ");
  for(int i=0; i < grafo->num_vertices; i++){
    printf("%d ", solucao[i]);
  }
  printf(" : %d\n\n", calcula_custo(grafo, solucao));
}

// int main(){
//     int i;
//     int solucao[N];
//     time_t t;

//     srand((unsigned) time(&t));

//     best[0] = -1;

//     generateGraphCaixeiro();
//     printGraph();

//     for(i=0;i<N;i++){
//         solucao[i] = -1;
//     }
//     printSol(solucao);

//     //backtracking(solucao, 0);
//     AntColony();

//     printf("FINAL: ");
//     printSol(best);


//     return 0;
// }

