#include <stdio.h>
#include <stdlib.h>
#define MAX 11

//Em relação a programação, meu conhecimento é mediano. Fiz ATP 1 muito bem, mas ATP 2 nem tanto, o que me dificultou muito.
//A parte de implementação em ED é a mais difícil para mim, a teoria eu entendi bem, mas a prática sempre me dificulta.
//Isso foi tudo que consegui pensar professor, estou muito mal de programação

int fhash(int chave){
    return chave % MAX;
}

struct reg{
    int chave;
    struct reg *ant;
    struct reg *prox;
};

void inserir(tabHash *tab, int elemento){
    int x = fhash(elemento);
    if(tab->vet[x] == NULL){
        noTab *novo;
        novo = (noTab*) malloc(sizeof(noTab));
        novo->chave = elemento;
        novo->prox = NULL;
        novo->ant = NULL;
        tab->vet[x] = novo;
    }else{
        noTab *aux, *novo;
        novo = (noTab*) malloc(sizeof(noTab));
        aux = tab;
        while(aux->prox != NULL){
            aux = aux->prox;
        }
        novo->chave = elemento;
        aux->prox = novo;
        novo->ant = aux;
        novo prox = NULL;
    }

}


