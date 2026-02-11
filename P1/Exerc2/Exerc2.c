#include <stdio.h>
#include <stdlib.h>

#define n 5
#define m 5

typedef struct no{
    int info, linha, coluna;
    struct no* baixo;
    struct no* direita;
} elemento;

typedef struct{
    elemento* linha[n];
    elemento* coluna[m];
} MatrizEsparsa;

MatrizEsparsa* criarMatrizEsparsa(){

    MatrizEsparsa* matriz = malloc(sizeof(MatrizEsparsa));

    for(int i = 0; i < n; i++){
        matriz->linha[i] = NULL;
    }

    for(int i = 0; i < m; i++){
        matriz->coluna[i] = NULL;
    }

    return matriz;
}

void inserirElemento(MatrizEsparsa* matriz, int info, int linha, int coluna) {
    if(linha < 0 || linha >= n || coluna < 0 || coluna >= m){
        printf("Posição inválida na matriz.\n");
        return;
    }

    elemento* novoElemento = malloc(sizeof(elemento));
    novoElemento->info = info;
    novoElemento->linha = linha;
    novoElemento->coluna = coluna;
    novoElemento->baixo = NULL;
    novoElemento->direita = NULL;

    // Inserir elemento na linha
    if(matriz->linha[linha] == NULL){
        matriz->linha[linha] = novoElemento;
    }else{
        elemento* atual = matriz->linha[linha];
        while(atual->direita != NULL){
            atual = atual->direita;
        }
        atual->direita = novoElemento;
    }

    // Inserir elemento na coluna
    if(matriz->coluna[coluna] == NULL){
        matriz->coluna[coluna] = novoElemento;
    }else{
        elemento* atual = matriz->coluna[coluna];
        while(atual->baixo != NULL){
            atual = atual->baixo;
        }
        atual->baixo = novoElemento;
    }
}

void removerElemento(MatrizEsparsa* matriz, int linha, int coluna){
    if(linha < 0 || linha >= n || coluna < 0 || coluna >= m){
        printf("Posição inválida na matriz.\n");
        return;
    }

    elemento* atual = matriz->linha[linha];
    elemento* anterior = NULL;

    // Procurar elemento na linha
    while(atual != NULL && atual->coluna != coluna){
        anterior = atual;
        atual = atual->direita;
    }

    if(atual == NULL){
        printf("Elemento não encontrado.\n");
        return;
    }

    // Remover elemento da linha
    if(anterior == NULL){
        matriz->linha[linha] = atual->direita;
    }else{
        anterior->direita = atual->direita;
    }

    free(atual);

    atual = matriz->coluna[coluna];
    anterior = NULL;

    // Procurar elemento na coluna
    while(atual != NULL && atual->linha != linha){
        anterior = atual;
        atual = atual->baixo;
    }

    if(atual == NULL){
        printf("Elemento não encontrado.\n");
        return;
    }

    // Remover elemento da coluna
    if(anterior == NULL){
        matriz->coluna[coluna] = atual->baixo;
    }else{
        anterior->baixo = atual->baixo;
    }

    free(atual);
}

void somark(MatrizEsparsa* matriz, int linha, int k) {
    if (linha < 0 || linha >= n) {
        printf("Linha inválida.\n");
        return;
    }

    for (int coluna = 0; coluna < m; coluna++) {
        elemento* atual = matriz->linha[linha];
        elemento* anterior = NULL;
        int encontrado = 0;

        while (atual != NULL) {
            if (atual->coluna == coluna) {
                encontrado = 1;
                break;
            }

            anterior = atual;
            atual = atual->direita;
        }

        if (encontrado) {
            // Elemento encontrado na posição (linha, coluna)
            atual->info += k;

            if (atual->info == 0) {
                if (anterior == NULL) {
                    matriz->linha[linha] = atual->direita;
                } else {
                    anterior->direita = atual->direita;
                }
                removerElemento(matriz, linha, coluna);
            }
        } else {
            // Elemento não encontrado na posição (linha, coluna)
            if (k != 0) {
                inserirElemento(matriz, k, linha, coluna);
            }
        }
    }
}

void imprimirMatriz(MatrizEsparsa* matriz) {

    printf("Matriz:\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            elemento* atual = matriz->linha[i];
            while(atual != NULL){
                if(atual->coluna == j){
                    printf("%d ", atual->info);
                    break;
                }
                atual = atual->direita;
            }
            if(atual == NULL){
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main(){
    MatrizEsparsa* matriz = criarMatrizEsparsa();

    // Inserir alguns elementos na matriz
    inserirElemento(matriz, 1, 0, 0);
    inserirElemento(matriz, 2, 0, 2);
    inserirElemento(matriz, 3, 1, 1);
    inserirElemento(matriz, 4, 2, 0);
    inserirElemento(matriz, 5, 2, 2);

    // Imprimir matriz inicial
    imprimirMatriz(matriz);

    // Testar função somark
    somark(matriz, 0, 10);
    somark(matriz, 1, 5);
    somark(matriz, 2, -4);

    // Imprimir matriz após a soma
    imprimirMatriz(matriz);

    // Liberar memória da matriz esparsa
    for(int i = 0; i < n; i++){
        elemento* atual = matriz->linha[i];
        while(atual != NULL){
            elemento* proximo = atual->direita;
            free(atual);
            atual = proximo;
        }
    }
    free(matriz);

    return 0;
}
