#include <stdio.h>

#define MAX 100

struct Lista{

    int elementos[MAX];
    int quantElem;
    struct Lista* proximo;
};

int retornarNumElemLista (struct Lista *L1){

    int numElem = 0;

    for(int i = 0; i < L1->quantElem; i++){
        if(L1->elementos[i] != 0){ //verifica se o elemento na posição i é diferente de zero
            numElem++;
        }
    }

    return numElem;
}

int contarElementosRecursivamente(struct Lista* L1) {
    if (L1 == NULL) {
        return 0;
    } else {
        return 1 + contarElementosRecursivamente(L1->proximo);
    }
}

int contarNosComValorX(struct Lista* lista, int x) {
    int cont = 0;
    struct Lista* L1;
    while (L1 != NULL) {
        for (int i = 0; i < L1->quantElem; i++) {
            if (L1->elementos[i] == x) {
                cont++;
            }
        }
        L1 = L1->proximo;
    }
    return cont;
}

int main(){

    return 0;
}
