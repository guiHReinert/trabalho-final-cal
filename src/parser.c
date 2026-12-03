#include "parser.h"

/*
  Todos os arquivos .atsp de problemas devem seguir o formato:
  
  NAME: ...
  TYPE: ...
  COMMENT: ...
  DIMENSION: ...
  EDGE_WEIGHT_TYPE: ...
  EDGE_WEIGHT_FORMAT: ... 
  EDGE_WEIGHT_SECTION
    ...
    (vertices do grafo)
    ...
  EOF
*/

Problema* criar_problema() {
  Problema* problema = (Problema*)calloc(1, sizeof(Problema));
  if(!problema) {
    return NULL;
  }
  return problema;
}

Problema* carregar_problema(const char* path) {

  FILE* file = fopen(path, "r");
  if(!file){
      printf("Erro ao abrir o arquivo \"%s\"\n", path);
      return NULL;
  }

  Problema* problema = criar_problema();
  char linha[BUFFER];
  while(fgets(linha, BUFFER, file)) {

    linha[strcspn(linha, "\r\n")] = '\0';
    char* texto = strip(linha);

    if(strcmp(texto, "\n") == 0 || *texto =='\0') {
      continue;
    } else if(strcmp(strip(texto), "EOF") == 0) {
      break;
    }

    char* campo = strtok(texto, ": ");
    char* valor = strtok(NULL, "\r\n");
    if(!campo) {
      continue;
    }

    if(strcmp(campo, "NAME") == 0){
      problema->nome = carregar_valor(valor);
    } else if(strcmp(campo, "TYPE") == 0) {
      problema->tipo = carregar_valor(valor);
    } else if(strcmp(campo, "COMMENT") == 0) {
      problema->comentario = carregar_valor(valor);
    } else if(strcmp(campo, "DIMENSION") == 0) {
      problema->dimensao = carregar_valor(valor);
    } else if(strcmp(campo, "EDGE_WEIGHT_TYPE") == 0) {
      problema->custo_tipo = carregar_valor(valor);
    } else if(strcmp(campo, "EDGE_WEIGHT_FORMAT") == 0) {
      problema->custo_formato = carregar_valor(valor);
    } else if(strcmp(campo, "EDGE_WEIGHT_SECTION") == 0) {

      int n = problema->dimensao ? atoi(problema->dimensao) : 0;
      if(n <= 0) {
        printf("DIMENSION invalida.\n");
        fclose(file);
        return NULL;
      }

      Grafo* grafo = criar_grafo(atoi(problema->dimensao));
      for(int i=0; i<grafo->num_vertices; i++) {
        for(int j=0; j<grafo->num_vertices; j++) {
          fscanf(file, "%d", &grafo->matriz[i][j]);
        }
      }
      problema->grafo = grafo;  
      break;
    }
  }
  fclose(file);
  return problema;
}

char* carregar_valor(const char* valor) {
  char* destino = malloc(strlen(valor) + 1);
  if(!destino) {
    return NULL;
  }
  strcpy(destino, valor);
  return strip(destino);
}

void printar_cabecalho(Problema* problema) {
  printf("\tNome:\t\t\t%s\n", problema->nome);
  printf("\tTipo:\t\t\t%s\n", problema->tipo);
  printf("\tComentario:\t\t%s\n", problema->comentario);
  printf("\tDimensao:\t\t%s\n", problema->dimensao);
  printf("\tTipo de custo:\t\t%s\n", problema->custo_tipo);
  printf("\tFormato de custo:\t%s\n\n", problema->custo_formato);
}
