#include <stdio.h>

#define MAX 15

struct lista{
    int elementos[MAX];
    int quantElem;
};

void inserir(struct lista *L1, int i, int x){

    if(L1->quantElem < MAX && i >= 0 && i <= L1->quantElem){
        for (int j = L1->quantElem; j > i; j--) {
            L1->elementos[j] = L1->elementos[j-1];
        }

        L1->elementos[i] = x;
        L1->quantElem++;
    }
}

void remover(struct lista *L1, int i){

    if(i >= 0 && i < L1->quantElem){
        for(int j = i; j < L1->quantElem - 1; j++){
            L1->elementos[j] = L1->elementos[j+1];
        }

        L1->elementos[L1->quantElem - 1] = 0;
        L1->quantElem--;
    }
}

void imprimir_recursivo(struct lista L1, int i){

    if(i == L1.quantElem){ //caso baso: lista vazia
        printf("\n");
        return;
    }

    printf("%d ", L1.elementos[i]);
    imprimir_recursivo(L1, i+1); // chama a si mesma para imprimir o restante da lista
}

int main() {
    struct lista L1 = { {1, 2, 3, 4, 5}, 5 }; // cria uma lista com 5 elementos
    imprimir_recursivo(L1, 0); // imprime a lista
    inserir(&L1, 3, 10); // insere o elemento 10 na posição 3 da lista
    imprimir_recursivo(L1, 0); // imprime a lista novamente
    remover(&L1, 2); // remove o elemento da posição 2 da lista
    imprimir_recursivo(L1, 0); // imprime a lista novamente
    return 0;
}
