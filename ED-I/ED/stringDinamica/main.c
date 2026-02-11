#include <stdio.h>
#include <stdlib.h>

typedef struct elemento{
    char c;
    struct elemento *prox;
}Elem;

typedef struct elemento* String;

/*String* criar_string(){
    String* str = (String*) malloc(sizeof(String));
    if(str != NULL){
        *str = NULL;
        return str;
    }else{
        printf("Erro ao criar string");
        return 0;
    }
}*/

void reset_string (String *str){
    String atual = *str;
    while (atual != NULL){
        String aux = atual->prox;
        free(atual);
        atual = aux;
    }
    *str = NULL;
}

void print_string (String str){
    while (str != NULL){
        printf("%c", str->c);
        str = str->prox;
    }
}

int tamanho_string (String* str){
    if (str == NULL){
        return 0;
    }
    int i=0;
    Elem* aux = *str;
    while (aux != NULL){
        i++;
        aux = aux->prox;
    }
    return i;
}

int inserir_caractere (String* str, char carac){
    if(str == NULL){
        printf("Lista nao criada!\n");
        return 0;
    }
    Elem *no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL){
        printf("No nao criado!\n");
        return 0;
    }
    no->c = carac;
    no->prox = NULL;
    if ((*str) == NULL){ //inserindo em uma lista vazia (primeiro elemento da lista é NULL)
        *str = no;
        printf("Caractere inserido com sucesso (1)\n");
    }else{
        Elem *aux = *str;
        while (aux->prox != NULL){
            aux = aux->prox;
        }
        aux->prox = no;
        printf("Caractere inserido com sucesso (2)\n");
    }
    return 1;
}

int string_vazia (String* str){
    if (str == NULL){
        return 1;
    }
    if (*str == NULL){
        return 1;
    }
    return 0;
}

int main(){
    int stop = 0;
    char caractere;
    String* str = (String*) malloc(sizeof(String));
    if (str == NULL){
        printf("Erro ao alocar str");
    }
    printf("Tamanho da string: %d\n",tamanho_string(str));
    printf("String vazia? %d\n", string_vazia(str));
    for (;1;){
        printf("\nMENU:\n");
        printf("1) Inserir um caractere na string\n");
        printf("2) Sair\n\nR: ");
        scanf("%d",&stop);
        if (stop == 2){
            break;
        }else{
            if (stop == 1){
                printf("Qual caractere deseja inserir: ");
                fflush(stdin);
                scanf("%c",&caractere);
                inserir_caractere(str, caractere);
                printf("Tamanho da string depois: %d\n",tamanho_string(str));
            }else{
                printf("\nInsira uma opcao valida!\n");
            }
        }
    }
    return 0;
}
