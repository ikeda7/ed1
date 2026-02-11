#include <stdio.h>
#include <stdlib.h>
#define MAX 100

// Programa para a implementação de uma pilha estática de inteiros positivos

typedef struct Pilha{
    int vNum[MAX];
    int topo;
}Pilha;

void inicializaPilha(Pilha *ptr){
    ptr->topo = 0;
    printf("ptr->topo == %d\n", ptr->topo);
}

int vazia(Pilha *ptr){
    if (ptr->topo == 0){
        return 1;
    }
    return 0;
}

int cheia(Pilha *ptr){
    if (ptr->topo == MAX){
        return 1;
    }
    return 0;
}

void push(Pilha *ptr, int n){
    if (cheia(ptr)){
        printf("Pilha cheia! \n");
    }
    else
    {
        ptr->vNum[ptr->topo] = n;
        ptr->topo++;
    }
}

int pop(Pilha *ptr){
    if (vazia(ptr)){
        printf("Pilha vazia - Nao existem elementos a serem retirados!\n");
        return 0;
    }
    else
    {
        ptr->topo--;
        int elem = ptr->vNum[ptr->topo];
        ptr->vNum[ptr->topo] = -1;
        return elem;
    }
}

void printarPilha(Pilha *ptr){
    printf("Topo -> ");
    for (int cont = ptr->topo-1; cont >= 0 ; cont--){
        printf("%d\t", ptr->vNum[cont]);
    }
    printf("\n");
}

int numElementos(Pilha *ptr){
    int i, cont=0;
    for (i=0; ptr->vNum[i] != -1; i++){
        cont++;
    }
    return cont;
}

int main()
{
    int elemento;
    Pilha p;
    inicializaPilha(&p);
    push(&p, 2);
    push(&p, 3);
    push(&p, 5);
    printarPilha(&p);
    elemento = pop(&p);
    printarPilha(&p);
    int nE = numElementos(&p);
    printf("Numero de elementos na pilha: %d", nE);
    return 0;
}
