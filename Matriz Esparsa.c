#include <stdio.h>
#include <stdlib.h>

#define l 20
#define c 20

typedef struct no{
    int inf, linha, coluna;
    struct no *direita;
    struct no *baixo;
}elemento;

typedef struct{
    elemento *linha[l];
    elemento *coluna[c];
}MatrizEsparsa;

typedef struct MatrizEsparsa no;

void ImprimirLinha (MatrizEsparsa *no, int x){

    elemento *aux;
    aux = no->linha[x];
    while(aux!=NULL){
        if(aux==NULL){
        printf("0");
    }
        printf("%d", aux->inf);}
        aux = aux->direita;
}

void ImprimirColuna (MatrizEsparsa *no, int y){

    elemento *aux;
    aux = no->coluna[y];
    while(aux!= NULL){
        if(aux!= NULL){
            printf("0");
        }
        printf("%d", aux->inf);
        aux = aux->baixo;
    }
}


void main(){



    return 0;
}
