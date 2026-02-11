#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 10

typedef struct tipoString
{
    char c;
    struct tipoString *prox;
} tpString;

typedef struct STRING
{
    tpString *inicio;
    tpString *fim;
    int tam;
} String;

const tpString * const NULO = NULL;

void inicia(String *palavra)
{
    palavra->inicio = NULL;
    palavra->inicio = NULL;
    palavra->tam = 0;
}

void inserir_palavra(String *str, char letra)
{
    tpString *novo = malloc(sizeof(tpString));
    novo->c = letra;
    novo->prox = NULL;

    if (str->inicio == NULL)
    {
        str->inicio = novo;
        str->fim = novo;
    }
    else
    {
        str->fim->prox = novo;
        str->fim = novo;
    }
}

void limpa_String(String *str)
{
    tpString *aux = str->inicio;
    while (aux != NULL)
    {
        tpString *prox = aux->prox;
        free(aux);
        aux = prox;
    }

    str->inicio = NULL;
    str->fim = NULL;
    str->tam = 0;
}

void imprime_palavra(String *str)
{
    tpString *aux = str->inicio;
    if (aux == NULL)
    {
        printf("\nNao ha elementos na String para serem impressos");
        return 0;
    }

    while (aux != NULL)
    {
        printf("%c", aux->c);
        aux = aux->prox;
    }
}

int tamanho_String(String *str)
{
    int cont = 0;

    tpString *aux = str->inicio;
    while (aux != NULL)
    {

        aux = aux->prox;
        cont++;
    }
    return cont;
}

void copia_palavra(String *str1, String *str2)
{
    tpString *aux = str2->inicio;
    while (aux != NULL)
    {
        inserir_palavra(str1, aux->c);
        aux = aux->prox;
    }
}

void concatenaStrings(String *str1, String *str2, String *str3)
{
    tpString *aux = str2->inicio;
    tpString *aux2 = str3->inicio;

    while (aux != NULL)
    {
        inserir_palavra(str1, aux->c);
        aux = aux->prox;
    }

    if (str3 != NULL)
    {
        while (aux2 != NULL)
        {
            inserir_palavra(str1, aux2->c);
            aux2 = aux2->prox;
        }
    }
}

void remocao(String *str, int num, int start)
{
    tpString *aux = str->inicio;
    tpString *aux2, *aux3;

    if (tamanho_String(str) < start)
    {
        printf("\nO start eh maior que a palavra");
    }
    else if ((tamanho_String(str) - start) <= num)
    {
        printf("\nO num a ser excluido a partir do 'star' excede o tamanho de elementos apos ele");
    }
    else
    {
        for (int i = 0; i < start - 1; i++)
        {
            aux = aux->prox;
        }
        aux3 = aux;
        for (int i = 0; i <= num; i++)
        {
            aux2 = aux->prox;
            free(aux);
            aux = aux2;
        }
        aux3->prox = aux;
    }
}

void insere_substring(String *str){
    String sub;
    inicia(&sub);
    int start;
    char vet[50];
    printf("\nPALAVRA:\n");
    imprime_palavra(str);
    printf("\nDigite algo para ser inserido entre a string acima: ");
    fgets(vet, 50,stdin);
    vet[strcspn(vet, "\n")] = '\0'; ///fgets pega o \n tambem então isso serve para tirar ele

    for(int i=0; i<strlen(vet); i++){
        inserir_palavra(&sub, vet[i]);
    }

    printf("\nVoce deseja inserir a substring a partir de qual posicao?");
    // fflush(stdin);
    scanf("%d", &start);

    if(tamanho_String(str)<start){
        printf("\nTamanho inserido eh maior que a string");
    } else
    if (tamanho_String(str) == start){
        concatenaStrings(str, &sub, NULL);
    }
    else{
        tpString *aux = str->inicio;
        for(int i=0; i<start-1; i++){
            aux = aux->prox; //percorre ate chegar na posicao do start, que eh a posicao requerida
        }

        tpString *proximo = aux->prox;
        aux->prox = sub.inicio;
        tpString  *aux2 = sub.inicio;

        while(aux2->prox != NULL){
            aux2 = aux2->prox;
        }
        aux2->prox = proximo;
    }
}

int compara_tamanho(String *str1, String *str2){
    if(tamanho_String(str1) == tamanho_String(str2)){
        return 0;
    }
    else
        if (tamanho_String(str1)<tamanho_String(str2)){
            return 1;
        } else {
            if(tamanho_String(str1)>tamanho_String(str2)){
                return 2;
            }
        }
}

void comparar_palavras(String *str1, String *str2){
    tpString *aux = str1->inicio;
    tpString *aux2 = str2->inicio;

    int cont = 0;

    while(aux!= NULL && aux2!= NULL){
        if(aux->c != aux2->c){
            printf("\nnao sao iguais");
            cont++;
            return;
        }
        aux = aux->prox;
        aux2 = aux2->prox;
    }

    if(aux == NULL && aux2 == NULL){
        printf("\nSao iguais");
    } else{
        printf("\nNao sao iguais");
    }
}

void buscar(String *palavra){
    char v[MAX];
    int index = 0;
    int cont = -1;
    fflush(stdin);
    printf("\nDigite o que voce quer buscar: ");
    fgets(v, MAX, stdin);
    v[strcspn(v, "\n")] = '\0';
    tpString *aux = palavra->inicio;
    while(aux!= NULL && aux->c == v[index]){
        aux = aux->prox;
        cont++;
        index++;
    }
    if(aux==NULL){
        printf("\n1.Substring '%s' nao encontrada", v);
    } else{
        int i = 0;
        while(aux->c == v[i]){
            aux = aux->prox;
            i++;
        }
        printf("\nCont = %d", cont);
        if(i != strlen(v)){
            printf("\n2.Substring %s nao encontrada", v);
        } else {
            if(cont == -1){
                printf("\nSubstring encontrada na posicao 0");
            } else if(cont+1 == strlen(v)){
                printf("\nSubstring encontrada na posicao %d", strlen(v));
            } else {
                printf("\nSubstring encontrada na posicao %d",cont);
            }
        }
    }

}


int main()
{
    String string_teste, string_teste2, string_teste3;
    inicia(&string_teste);
    inicia(&string_teste2);
    inicia(&string_teste3);
    char v[50] = "Lais";
    char v2[50] = "Isabella";

    for (int i = 0; i < strlen(v); i++)
    {
        inserir_palavra(&string_teste, v[i]);
    }

    for (int i = 0; i < strlen(v2); i++)
    {
        inserir_palavra(&string_teste2, v2[i]);
    }

    imprime_palavra(&string_teste);
    /*copia_palavra(&string_teste, &string_teste2);
    printf("\n");
     imprime_palavra(&string_teste);

    int x = tamanho_String(&string_teste);
    printf("\nO tamanho da string eh: %d", x);
    limpa_String(&string_teste2);
    imprime_palavra(&string_teste2);*/

    /*concatenaStrings(&string_teste3, &string_teste2, &string_teste);
    printf("\n");
    imprime_palavra(&string_teste3);
    printf("\nRemocao\n");
    remocao(&string_teste3, 5, 3);
    imprime_palavra(&string_teste3);
    insere_substring(&string_teste);
    imprime_palavra(&string_teste);
    int x = compara_tamanho(&string_teste, &string_teste3);
    switch(x){
        case 0:
            printf("\nSão iguais");
            break;
        case 1:
            printf("\nString 1 eh menor");
            break;
        case 2:
            printf("\nString 1 eh maior");
    }*/
    buscar(&string_teste2);

    return 0;
}

