#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó da árvore binária heterogênea
struct tipono {
    short int tipoinfo;
    union {
        char operacao;
        float numero;
    } info;
    struct tipono *esq;
    struct tipono *dir;
};

// Função para avaliar a expressão da árvore
float avalia(struct tipono *no) {
    float num1, num2;
    char operacao;

    if (no->tipoinfo == 1) { // Se o nó contém um número
        return no->info.numero;
    } else { // Se o nó contém uma operação
        operacao = no->info.operacao;
        num1 = avalia(no->esq);
        num2 = avalia(no->dir);

        // Realizar o cálculo da operação
        switch (operacao) {
            case '+':
                return num1 + num2;
            case '-':
                return num1 - num2;
            case '*':
                return num1 * num2;
            case '/':
                return num1 / num2;
            default:
                printf("Operação inválida.\n");
                return 0.0;
        }
    }
}

// Função para criar um nó com operação
struct tipono* criaOperacao(char operacao, struct tipono* esq, struct tipono* dir) {
    struct tipono *novoNo = (struct tipono *)malloc(sizeof(struct tipono));
    novoNo->tipoinfo = 0; // Tipo 0 indica uma operação
    novoNo->info.operacao = operacao;
    novoNo->esq = esq;
    novoNo->dir = dir;
    return novoNo;
}

// Função para criar um nó com número
struct tipono* criaNumero(float numero) {
    struct tipono *novoNo = (struct tipono *)malloc(sizeof(struct tipono));
    novoNo->tipoinfo = 1; // Tipo 1 indica um número
    novoNo->info.numero = numero;
    novoNo->esq = NULL;
    novoNo->dir = NULL;
    return novoNo;
}

// Função para apresentar a árvore em ordem in-ordem
void apresentaInOrdem(struct tipono *no) {
    if (no != NULL) {
        apresentaInOrdem(no->esq);
        if (no->tipoinfo == 1) {
            printf("%.2f ", no->info.numero);
        } else {
            printf("%c ", no->info.operacao);
        }
        apresentaInOrdem(no->dir);
    }
}

// Função para apresentar a árvore em ordem pré-ordem
void apresentaPreOrdem(struct tipono *no) {
    if (no != NULL) {
        if (no->tipoinfo == 1) {
            printf("%.2f ", no->info.numero);
        } else {
            printf("%c ", no->info.operacao);
        }
        apresentaPreOrdem(no->esq);
        apresentaPreOrdem(no->dir);
    }
}

// Função para apresentar a árvore em ordem pós-ordem
void apresentaPosOrdem(struct tipono *no) {
    if (no != NULL) {
        apresentaPosOrdem(no->esq);
        apresentaPosOrdem(no->dir);
        if (no->tipoinfo == 1) {
            printf("%.2f ", no->info.numero);
        } else {
            printf("%c ", no->info.operacao);
        }
    }
}


int main() {
    // Criar a árvore
    struct tipono *arvore = criaOperacao('+',
        criaOperacao('+', criaNumero(3),
            criaOperacao('/', criaOperacao('*', criaNumero(4), criaOperacao('-', criaNumero(6), criaNumero(7))), criaNumero(5))),
        criaNumero(3));

    // Avaliar a expressão e imprimir o resultado
    float resultado = avalia(arvore);
    printf("Resultado: %.2f\n", resultado);

    // Apresentar a árvore nas três ordens
    printf("\nÁrvore em ordem in-ordem: ");
    apresentaInOrdem(arvore);
    printf("\nÁrvore em ordem pré-ordem: ");
    apresentaPreOrdem(arvore);
    printf("\nÁrvore em ordem pós-ordem: ");
    apresentaPosOrdem(arvore);
    printf("\n");

    // Liberar a memória da árvore
    free(arvore);

    return 0;
}
