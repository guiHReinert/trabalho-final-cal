#include "ant_colony.h"
#include "database.h"
#include "grafo.h"
#include "parser.h"

int main(int argc, char** argv){

  printf("\n=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  printf("\n\t\t\t CAIXEIRO  VIAJANTE\n");
  printf("\t\t\t\t POR\n");
  printf("\t\t\tCOLONIA  DE  FORMIGAS\n");
  printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

  char* database_path = "problems/ALL_atsp/";
  char* arquivo_path = malloc(BUFFER);
  strcpy(arquivo_path, database_path);

  /*
          Entrada do Arquivo .atsp
  */

  // Sem arquivo de entrada
  if(argc == 1) {
    int num_arquivos, indice;
    char** arquivos = arquivos_dir(database_path, &num_arquivos);
    sort_arquivos(arquivos, num_arquivos);

    printf("\n");
    printar_arquivos(database_path);
    printf("\nDigite o indice correspondente a um dos arquivos acima:\n\n >> ");
    scanf("%d", &indice);
    while(indice < 1 || indice > num_arquivos) {
      printf("\t Digite um indice correto. >> ");
      scanf("%d", &indice);
    }
    strcat(arquivo_path, arquivos[indice-1]);
  } else {
    strcat(arquivo_path, argv[1]);
  }
  printf("\nArquivo carregado.\n\n");

  /*
          Aplicacao dos Algoritmos
  */

  Problema* problema = carregar_problema(arquivo_path);
  printar_cabecalho(problema);

  time_t t;
  srand((unsigned) time(&t));

  Grafo* grafo = problema->grafo;

  ant_colony(grafo);

  return 0;
}
