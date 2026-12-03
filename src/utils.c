#include "utils.h"

// Retira os espacos e identacoes antes e depois de uma string
char* strip(char* str) {
  while(*str == ' ' || *str == '\t') {
    str++;
  }
  size_t len = strlen(str);
  while(len>0 && (str[len-1] == ' ' || str[len-1] == '\t')) {
    str[--len] = '\0';
  }
  return str;
}
