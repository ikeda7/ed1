#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

struct NO {
    int chave;
    int ind_esq;
    int ind_dir;
    int ind_pai;
};

int buscaBinaria(struct NO *arvore, int indice_atual, int valor_busca) {
    if (indice_atual == -1) {
        return -1; // Valor não encontrado
    }

    if (arvore[indice_atual].chave == valor_busca) {
        return indice_atual; // Valor encontrado no nó atual
    }

    if (valor_busca < arvore[indice_atual].chave) {
        return buscaBinaria(arvore, arvore[indice_atual].ind_esq, valor_busca); // Busca na subárvore esquerda
    } else {
        return buscaBinaria(arvore, arvore[indice_atual].ind_dir, valor_busca); // Busca na subárvore direita
    }
}

void escreverPreOrdem(FILE *arquivo, struct NO *arvore, int indice) {
    if (indice == -1) {
        return;
    }

    fwrite(&arvore[indice].chave, sizeof(int), 1, arquivo);
    escreverPreOrdem(arquivo, arvore, arvore[indice].ind_esq);
    escreverPreOrdem(arquivo, arvore, arvore[indice].ind_dir);
}

void escreverInOrdem(FILE *arquivo, struct NO *arvore, int indice) {
    if (indice == -1) {
        return;
    }

    escreverInOrdem(arquivo, arvore, arvore[indice].ind_esq);
    fwrite(&arvore[indice].chave, sizeof(int), 1, arquivo);
    escreverInOrdem(arquivo, arvore, arvore[indice].ind_dir);
}

void escreverPosOrdem(FILE *arquivo, struct NO *arvore, int indice) {
    if (indice == -1) {
        return;
    }

    escreverPosOrdem(arquivo, arvore, arvore[indice].ind_esq);
    escreverPosOrdem(arquivo, arvore, arvore[indice].ind_dir);
    fwrite(&arvore[indice].chave, sizeof(int), 1, arquivo);
}

int main() {

    setlocale(LC_ALL, "Portuguese");

    struct NO arvore[7] = {
        {4, 1, 2, -1},  // 0
        {2, 3, 4, 0},   // 1
        {6, 5, 6, 0},   // 2
        {1, -1, -1, 1}, // 3
        {3, -1, -1, 1}, // 4
        {5, -1, -1, 2}, // 5
        {7, -1, -1, 2}  // 6
    };

    FILE *preOrdem = fopen("pre_ordem.bin", "wb");
    FILE *inOrdem = fopen("in_ordem.bin", "wb");
    FILE *posOrdem = fopen("pos_ordem.bin", "wb");

    if (preOrdem == NULL || inOrdem == NULL || posOrdem == NULL) {
        perror("Erro ao abrir os arquivos");
        return 1;
    }

    escreverPreOrdem(preOrdem, arvore, 0);
    escreverInOrdem(inOrdem, arvore, 0);
    escreverPosOrdem(posOrdem, arvore, 0);

    fclose(preOrdem);
    fclose(inOrdem);
    fclose(posOrdem);

    // Leitura e impressão das sequências para verificação
    preOrdem = fopen("pre_ordem.bin", "rb");
    inOrdem = fopen("in_ordem.bin", "rb");
    posOrdem = fopen("pos_ordem.bin", "rb");

    if (preOrdem == NULL || inOrdem == NULL || posOrdem == NULL) {
        perror("Erro ao abrir os arquivos");
        return 1;
    }

    int chave;

    printf("Sequência Pré-Ordem: ");
    while (fread(&chave, sizeof(int), 1, preOrdem) > 0) {
        printf("%d ", chave);
    }
    printf("\n");

    printf("Sequência In-Ordem: ");
    while (fread(&chave, sizeof(int), 1, inOrdem) > 0) {
        printf("%d ", chave);
    }
    printf("\n");

    printf("Sequência Pós-Ordem: ");
    while (fread(&chave, sizeof(int), 1, posOrdem) > 0) {
        printf("%d ", chave);
    }
    printf("\n");

    fclose(preOrdem);
    fclose(inOrdem);
    fclose(posOrdem);

    int valor_busca = 1; // Valor que queremos buscar
    int indice_encontrado = buscaBinaria(arvore, 0, valor_busca);

    if (indice_encontrado != -1) {
        printf("Valor %d encontrado no nó %d\n", valor_busca, indice_encontrado);
    } else {
        printf("Valor %d não encontrado na árvore\n", valor_busca);
    }

    return 0;
}
