#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int info;
    struct No *esq;
    struct No *dir;
}No;

No *criaNo(int info){
    No *novo = (No*)malloc(sizeof(No));
    novo->info = info;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

void insere(No **raiz, int info){
    if(raiz == NULL){
        return;
    }
    if(*raiz == NULL){
        No *novo = criaNo(info);
        *raiz = novo;
        return;
    }
    if(info < (*raiz)->info){
        insere(&((*raiz)->esq), info);
        return;
    }else if(info > ((*raiz)->info)){
        insere(&((*raiz)->dir), info);
        return;
    }else{
        printf("Valor ja existe na arvore\n");
        return;
    }
}

No *encontrarMin(No *raiz) {
    while (raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

void exclusao(No **raiz, int info) {
    if (*raiz == NULL) {
        return;
    }
    if (info < (*raiz)->info) {
        exclusao(&((*raiz)->esq), info);
        return;
    } else if (info > (*raiz)->info) {
        exclusao(&((*raiz)->dir), info);
        return;
    } else {
        No *temp = *raiz;
        if ((*raiz)->esq == NULL) {
            *raiz = (*raiz)->dir;
        } else if ((*raiz)->dir == NULL) {
            *raiz = (*raiz)->esq;
        } else {
            No *minDireita = encontrarMin((*raiz)->dir);
            (*raiz)->info = minDireita->info;
            exclusao(&((*raiz)->dir), minDireita->info);
        }
        free(temp);
        return;
    }
}

void preOrdem(No *raiz){
    if(raiz == NULL){
        return;
    }
    if(raiz != NULL){
        printf("%d\n", raiz->info);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
        return;
    }

}

int main() {
    No *raiz = criaNo(10);
    insere(&raiz, 5);
    insere(&raiz, 15);
    insere(&raiz, 3);
    insere(&raiz, 7);
    preOrdem(raiz);
    exclusao(&raiz, 3);
    printf("\n");
    preOrdem(raiz);
    return 0;
}
