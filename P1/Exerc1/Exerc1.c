#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct no{
    char letra;
    struct no *ant;
    struct no *prox;
} No;

typedef struct{
    No *inicio;
    No *fim;
    int tam;
} StringDinamica;

StringDinamica* criarStringDinamica(){

    StringDinamica *str = (StringDinamica*) malloc(sizeof(StringDinamica));

    str->inicio = NULL;
    str->fim = NULL;
    str->tam = 0;

    return str;
}

void inserirCaractere(StringDinamica *str, char letra){

    No *novo = (No*) malloc(sizeof(No));

    novo->letra = letra;
    novo->ant = NULL;
    novo->prox = NULL;

    if(str->inicio == NULL){
        str->inicio = novo;
        str->fim = novo;
    }else{
        str->fim->prox = novo;
        novo->ant = str->fim;
        str->fim = novo;
    }

    str->tam++;
}

bool verificarIgualdade(StringDinamica *str1, StringDinamica *str2){

    if(str1->tam != str2->tam){
        return false;
    }

    No *noStr1 = str1->inicio;
    No *noStr2 = str2->inicio;

    while(noStr1 != NULL){
        if(noStr1->letra != noStr2->letra){
            return false;
        }
        noStr1 = noStr1->prox;
        noStr2 = noStr2->prox;
    }

    return true;
}

int main(){

    StringDinamica *str1 = criarStringDinamica();
    StringDinamica *str2 = criarStringDinamica();

    char texto1[100];
    printf("Digite a primeira string: ");
    fgets(texto1, sizeof(texto1), stdin);

    char texto2[100];
    printf("Digite a segunda string: ");
    fgets(texto2, sizeof(texto2), stdin);

    for(int i = 0; i < strlen(texto1); i++){
        inserirCaractere(str1, texto1[i]);
    }

    for(int i = 0; i < strlen(texto2); i++){
        inserirCaractere(str2, texto2[i]);
    }

    if(verificarIgualdade(str1, str2)){
        printf("As strings sao iguais\n");
    }else{
        printf("As strings sao diferentes\n");
    }

    return 0;
}
