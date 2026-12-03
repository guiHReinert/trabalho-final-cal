#ifndef DATABASE_H
#define DATABASE_H

#include "common.h"
#include "dirent.h"

char** arquivos_dir(char* database_path, int* num_arquivos);
void sort_arquivos(char** lista_arquivos, int num_arquivos);
void printar_arquivos(char* arquivos_path);

#endif