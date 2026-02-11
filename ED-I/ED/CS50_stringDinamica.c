#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    char c;
    struct node *prox;
}node;

void criar_string(node** ptr_list){
    *ptr_list == NULL;
}

int main(){
    node *list;
    criar_string(&list);
    node *n = malloc(sizeof(node));
    if (n == NULL){
        printf("Erro ao alocar n");
        return 1;
    }

}
