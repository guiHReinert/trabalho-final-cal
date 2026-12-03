#include "database.h"

char** arquivos_dir(char* database_path, int* num_arquivos) {

  *num_arquivos = 0;
  char file_path[BUFFER] = "\0";

  char** lista_arquivos = (char**)malloc(sizeof(char*));
  if(!lista_arquivos){
    printf("Nao foi possivel criar a lista de arquivos.\n");
    return NULL;
  }

  struct dirent* database;

  DIR *dir = opendir(database_path);
  if(!dir) {
    printf("\tNao foi possivel abrir o diretorio.\n");
    return 0;
  }

  while ((database = readdir(dir))) {
    // Subdiretorio
    if(database->d_type == 4) {
      continue;
    }

    strcpy(file_path, database->d_name);
    (*num_arquivos)++;

    lista_arquivos = (char**)realloc(
      lista_arquivos, sizeof(char*)*(*num_arquivos)
    );
    if(!lista_arquivos){
      printf("Nao foi possivel realocar a lista de arquivos.\n");
      return NULL;
    }
    lista_arquivos[(*num_arquivos)-1] = (char*)malloc(sizeof(char)*BUFFER);
    if(!lista_arquivos[(*num_arquivos)-1]) {
      printf("Nao foi possivel criar memoria para um arquivo da lista.\n");
      return NULL;
    }

    strcpy(lista_arquivos[(*num_arquivos)-1], file_path);
  }
  closedir(dir);
  return lista_arquivos;
}

// Bubble sort
void sort_arquivos(char** lista_arquivos, int num_arquivos){

  char* temp;
  for(int i = 0; i < num_arquivos-1; i++){
    for(int j = 0; j < num_arquivos-i-1; j++){
      if(strcmp(lista_arquivos[j], lista_arquivos[j+1]) > 0){
        temp = lista_arquivos[j];
        lista_arquivos[j] = lista_arquivos[j+1];
        lista_arquivos[j+1] = temp;
      }
    }
  }
}

void printar_arquivos(char* arquivos_path) {
  int num_arquivos;
  char** lista_arquivos = arquivos_dir(arquivos_path, &num_arquivos);
  sort_arquivos(lista_arquivos, num_arquivos);
  for(int i=0; i<num_arquivos; i++) {
    printf("[%d]\t%s\n", i+1, lista_arquivos[i]);
  }
}
