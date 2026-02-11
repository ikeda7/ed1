#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Programa para a implementação de uma pilha dinâmica que armazena inteiros*/

typedef struct node{
    int n;
    struct node *prox;
}node;

typedef struct pilha{
    struct node *topo;
}pilha;

void inicializaPilha(pilha* ptr){
    ptr->topo = NULL;
}

bool vazia(pilha *pilha){
    if (pilha->topo == NULL){
        return 1;
    }
    return 0;
}

void push(pilha *pilha, int num){
    node *novoNo = malloc(sizeof(node));
    novoNo->n = num;
    novoNo->prox = pilha->topo; // Se a pilha estiver vazia, novoNo->prox aponta para NULL; Senão, novoNo->prox aponta para o antigo topo
    pilha->topo = novoNo;
}

int pop(pilha *pilha){
    if (vazia(pilha)){
        return 0;
    }

    int elem = pilha->topo->n;
    node *aux = pilha->topo;
    pilha->topo = pilha->topo->prox;
    free(aux);
    return elem;
}

void printPilha(pilha *pilha){
    node *aux = pilha->topo;
    printf("Valores armazenados na Pilha\n");
    printf("Topo -> ");
    while (aux != NULL){
        printf("%d", aux->n);
        aux = aux->prox;
    }
}

int main()
{
    pilha P;
    inicializaPilha(&P);
    int opcao=0, num, elem=0;
    for (;opcao!=4;){
        printf("\nMENU:\n");
        printf("1) Empilhar um numero na pilha\n");
        printf("2) Printar pilha\n");
        printf("3) Desempilhar um numero da pilha\n");
        printf("4) Sair\n\nR: ");
        scanf("%d",&opcao);
        if (opcao == 4){
            printf("Obrigado por usar o programa!\n");
            return 0;
        }else{
            switch (opcao)
            {
                case 1:
                    printf("Digite o numero que deseja inserir na pilha: ");
                    scanf("%d",&num);
                    push(&P, num);
                    break;

                case 2:
                    printPilha(&P);
                    break;

                case 3:
                    elem = pop(&P);
                    printf("Elemento removido da pilha: %d\n", elem);
                    break;

                case 4:
                    printf("Obrigado por usar o programa!\n");
                    break;
            }
        }
    }
    return 0;
}
