#include <stdio.h>

int main() {
    // Calcular a expressão
    float resultado = 3 + 4 * (6 - 7) / 5 + 3;

    // Abrir o arquivo binário para escrita
    FILE *arquivo = fopen("expressao.bin", "wb");
    if (arquivo == NULL) {
        printf("Não foi possível criar o arquivo.\n");
        return 1;
    }

    // Escrever o resultado no arquivo
    fwrite(&resultado, sizeof(float), 1, arquivo);

    // Fechar o arquivo
    fclose(arquivo);

    printf("Expressão calculada e escrita no arquivo 'expressao.bin'.\n");

    return 0;
}
