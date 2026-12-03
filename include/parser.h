#ifndef PARSER_H
#define PARSER_H

#include <dirent.h>

#include "common.h"
#include "grafo.h"
#include "utils.h"

typedef struct Problema {
    char* str;
    char* nome;
    char* tipo;
    char* comentario;
    char* dimensao;
    char* custo_tipo;
    char* custo_formato;
    Grafo* grafo;
} Problema;

Problema* criar_problema();
Problema* carregar_problema(const char* path);
char* carregar_valor(const char* valor);
void printar_cabecalho(Problema* problema);

#endif
