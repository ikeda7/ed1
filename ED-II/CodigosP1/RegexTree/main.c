#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum{
    false,
    true
}boolean;

typedef struct no{
    char *palavra;
    struct no *baixo;
    struct no *direita;
    struct no *esquerda;
    boolean final;
}No;

typedef struct regex{
    No *raiz;
}Regex;

No *adicionarNo(char *palavra, boolean fim){
    No *novo = (No*)malloc(sizeof(No));
    strcpy(novo->palavra, palavra);
    novo->baixo = NULL;
    novo->direita = NULL;
    novo->esquerda = NULL;
    novo->final = fim;
    return novo;
}

void inicializarArv(Regex *a){
    a->raiz = adicionarNo("", false);
}

int main() {
    printf("Hello, World!\n");
    return 0;
}
