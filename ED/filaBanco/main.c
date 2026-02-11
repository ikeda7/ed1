#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define DEPOSITO false
#define SAQUE true

typedef struct elem{
    int tempochegada;
    int operacao;
    char *nome;
}elem;

typedef struct node{
    elem elementos;
    struct node *prox;
}node;

typedef struct fila{
    node *inicio;
    node *fim;
    int atendimentoCaixa;
}fila;

void inicializacao(fila (*ptr)[4]){
    for(int i=0; i<4; i++){
        (*ptr)[i].inicio = NULL;
        printf("caixa[%d]->inicio aponta para NULL\n", i);
        (*ptr)[i].fim = NULL;
        printf("caixa[%d]->fim aponta para NULL\n", i);
        (*ptr)[i].atendimentoCaixa = 0;
        printf("caixa[%d]->atendimentoCaixa == 0\n\n", i);
    }
}

bool vazia(fila fila){
    if ((fila.inicio == NULL) && (fila.fim == NULL)){
        return 1;
    }else{
        return 0;
    }
}

void inserir(fila (*ptr)[4], int tempochegada, int operacao, char nome[]){ // Insere cliente em uma fila aleatoria

    node *no = malloc(sizeof(node));

    if (no == NULL){
        printf("Erro ao alocar no\n");
    }

    no->elementos.nome = nome;
    no->elementos.operacao = operacao;
    no->elementos.tempochegada = tempochegada;
    no->prox = NULL;

    int fila_aleatoria = rand() % 4;

    switch (fila_aleatoria){
        case 0:
            if (vazia((*ptr)[0])) // Se a fila 0 estiver vazia
            {
                (*ptr)[0].inicio = no;
                (*ptr)[0].fim = no;
                printf("Inserido na fila0 (vazia)\n\n");
            }

            else // Se a fila 0 não estiver vazia
            {
                node *aux = (*ptr)[0].inicio;
                while (aux->prox != NULL){
                    aux = aux->prox;
                }
                aux->prox = no;
                (*ptr)[0].fim = no;
                printf("Inserido na fila0 (Nao vazia)\n\n");
            }

            (*ptr)[0].atendimentoCaixa = rand() % 10;
            break;

        case 1:
            if (vazia((*ptr)[1])) // Se a fila 1 estiver vazia
            {
                (*ptr)[1].inicio = no;
                (*ptr)[1].fim = no;
                printf("Inserido na fila1 (vazia)\n\n");
            }

            else // Se a fila 1 não estiver vazia
            {
                node *aux = (*ptr)[1].inicio;
                while (aux->prox != NULL){
                    aux = aux->prox;
                }
                aux->prox = no;
                (*ptr)[1].fim = no;
                printf("Inserido na fila1 (Nao vazia)\n\n");
            }
            (*ptr)[1].atendimentoCaixa = rand() % 10;
            break;

        case 2:
            if (vazia((*ptr)[2])) // Se a fila 2 estiver vazia
            {
                (*ptr)[2].inicio = no;
                (*ptr)[2].fim = no;
                printf("Inserido na fila2 (vazia)\n\n");
            }

            else // Se a fila 2 não estiver vazia
            {
                node *aux = (*ptr)[2].inicio;
                while (aux->prox != NULL){
                    aux = aux->prox;
                }
                aux->prox = no;
                (*ptr)[2].fim = no;
                printf("Inserido na fila2 (Nao vazia)\n\n");
            }
            (*ptr)[2].atendimentoCaixa = rand() % 10;
            break;

        case 3:
            if (vazia((*ptr)[3])) // Se a fila 3 estiver vazia
            {
                (*ptr)[3].inicio = no;
                (*ptr)[3].fim = no;
                printf("Inserido na fila3 (vazia)\n\n");
            }

            else // Se a fila 3 estiver vazia
            {
                node *aux = (*ptr)[3].inicio;
                while (aux->prox != NULL){
                    aux = aux->prox;
                }
                aux->prox = no;
                (*ptr)[3].fim = no;
                printf("Inserido na fila3 (Nao vazia)\n\n");
            }
            (*ptr)[3].atendimentoCaixa = rand() % 10;
            break;
    }
}

/*void print_fila(fila* caixas[4]){

    for (int i=0; i<4; i++){
        if (vazia(caixas[i])){
            printf("fila %d vazia\n\n",i);
        }else{
            node *aux = caixas[i]->inicio;
            int cont=0;
            printf("FILA %d: \n", i);
            while (aux->prox != NULL){
                printf("Nome do %d cliente: %s\n",(cont+1),aux->elementos.nome);
                printf("Operacao do %d cliente: %d\n",(cont+1),aux->elementos.operacao); // 0 é DEPOSITO e 1 é SAQUE;
                printf("Tempo de espera do %d cliente: %d min\n",(cont+1),aux->elementos.tempochegada);
                printf("\n");
                aux = aux->prox;
                cont++;
            }
            printf("Nome do %d cliente: %s\n",(cont+1),aux->elementos.nome);
            printf("Operacao do %d cliente: %d\n",(cont+1),aux->elementos.operacao); // 0 é DEPOSITO e 1 é SAQUE;
            printf("Tempo de espera do %d cliente: %d min\n\n",(cont+1),aux->elementos.tempochegada);
            free(aux);
        }
    }
}
*/

elem popCliente(fila fila) // Fila possui um ou mais clientes (não é vazia (verificada em rodar_programa()))
{
    node *aux = fila.inicio;

    if (fila.inicio == fila.fim) // Se a fila tiver apenas um elemento
    {
        fila.fim = NULL;
        fila.inicio = fila.inicio->prox;
    }

    else // Se a fila tiver mais de um elemento
    {
        fila.inicio = fila.inicio->prox;
    }

    elem infos = aux->elementos;
    free(aux);
    return infos;
}

void rodar_programa(fila (*ptr)[4]){
    int tempoSimulacao=20, tempoAtual=5, num_linhas=0;
    char nome[20];
    FILE *fp;
    fp = fopen("nomes.txt", "r");

    if (fp == NULL){
        printf("Erro ao ler o arquivo 'nomes.txt'\n");
        return;
    }

    while (fgets(nome, 40, fp) != NULL) // Ler número de linhas do arquivo texto
    {
        num_linhas++;
    }

    while (tempoAtual <= tempoSimulacao)
    {
        // Chega um cliente a cada 5 unidades de tempo
        if ((tempoAtual % 5) == 0){ //chegou cliente

            int linhaAleatoria = rand() % num_linhas;

            fseek(fp, 0, SEEK_SET);
            for (int contLinha = 0; contLinha < linhaAleatoria; contLinha++){
                fgets(nome, 20, fp);
            }

            fgets(nome, 20,fp);

            inserir(ptr, tempoAtual, 0, nome);
        }

        // verifica se existe caixa vazio
        for (int i=0; i<4; i++)
        {
            if ((*ptr)[i].atendimentoCaixa == 0) // Caixa esta livre!
            {
                if (!vazia((*ptr)[i])) // Se o caixa estiver livre e a fila não está vazia
                {
                    elem infos = popCliente((*ptr)[i]);
                    printf("FILA %d\n", i);
                    printf("Nome do Cliente: %s \n", infos.nome);
                    printf("Operacao do Cliente: %d\n", infos.operacao);
                    printf("Tempo de chegada do Cliente: %d\n\n", infos.tempochegada);
                }

                else // Se o caixa estiver livre e não tiver ninguém na fila:
                {
                    printf("O caixa %d esta livre, mas nao ha ninguem na fila\n\n", i);
                }
            }

            else // Se o caixa não estiver livre
            {
                (*ptr)[i].atendimentoCaixa -= 1;
            }
        }
        tempoAtual = tempoAtual + 1;
    }

    fclose(fp);
}

int main(){
    srand(time(NULL));
    fila caixas[4];
    inicializacao(&caixas);
    rodar_programa(&caixas);
    printf("\n");
    //print_fila(caixas);
    return 0;
}
