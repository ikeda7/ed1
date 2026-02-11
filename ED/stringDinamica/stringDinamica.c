#include <stdio.h>
#include <stdlib.h>

typedef struct string {
    char c;
    struct string *prox;
}String;

void cria_string (String **str){
    *str = NULL;
}

void reset_string (String** str){
    String* aux = *str;
    while (aux != NULL){
        String* prox = aux->prox;
        free(aux);
        aux = prox;
    }
    *str = NULL;
}

