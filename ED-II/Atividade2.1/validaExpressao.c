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

int main() {
    // Leitura da expressão do usuário
    char expressao[100];
    printf("Digite a expressão: ");
    fgets(expressao, sizeof(expressao), stdin);

    // Criar arquivo binário com a expressão do usuário
    FILE *arquivoExpressao = fopen("expressao_usuario.bin", "wb");
    if (arquivoExpressao == NULL) {
        printf("Não foi possível criar o arquivo.\n");
        return 1;
    }
    fwrite(expressao, sizeof(char), sizeof(expressao), arquivoExpressao);
    fclose(arquivoExpressao);

    // Abrir o arquivo binário com a expressão do usuário
    arquivoExpressao = fopen("expressao_usuario.bin", "rb");
    if (arquivoExpressao == NULL) {
        printf("Não foi possível abrir o arquivo.\n");
        return 1;
    }
    fseek(arquivoExpressao, 0, SEEK_END);
    long tamanho = ftell(arquivoExpressao);
    fseek(arquivoExpressao, 0, SEEK_SET);
    char expressao_lida[tamanho];
    fread(expressao_lida, sizeof(char), tamanho, arquivoExpressao);
    fclose(arquivoExpressao);

    // Imprimir a expressão lida
    printf("Expressão lida do arquivo: %s\n", expressao_lida);

    // Criar a árvore
    struct tipono *arvore = criaOperacao('+',
        criaOperacao('+', criaNumero(3),
            criaOperacao('/', criaOperacao('*', criaNumero(4), criaOperacao('-', criaNumero(6), criaNumero(7))), criaNumero(5))),
        criaNumero(3));

    // Avaliar a expressão e imprimir o resultado
    float resultado = avalia(arvore);
    printf("Resultado: %.2f\n", resultado);

    // Liberar a memória da árvore
    free(arvore);

    return 0;
}

