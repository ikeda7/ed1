#include <stdio.h>
#include <stdlib.h>
#define MAX 200
#define ESPACO " "
#define ASTERISCO "P"

void print_triangulo(char** Matriz, int altura){
    int meio = MAX/2;
    int cont=0;
    int j;
    for(int i=0;i<=MAX;i++){
        if(i>altura){
            break;
        }
        for(j=0; j<=MAX; j++){
            if((j != meio-cont) && (j != meio+cont)){
                Matriz[i][j+meio] = ESPACO;
            }else{
                Matriz[i][j+meio] = ASTERISCO;
            }
        }
        cont++;
        for(int k=0;k<=MAX;k++){
            printf("%c",Matriz[i][k+meio]);
        }
        printf("\n");
    }
    for(int k=0;k<=MAX;k++){
        printf("*");
    }
    libera_matriz(Matriz);
}

char** criar_matriz(){
    char** Matriz = (char **)malloc(MAX+1 * sizeof(char *));
    for (int i = 0; i < MAX+1; ++i){
      Matriz[i] = (char *)malloc(MAX+1 * sizeof(char));
    }
    return Matriz;
}

void libera_matriz(char** Matriz){
    for(int i = 0; i < MAX; i++){
        free(Matriz[i]); // libera cada uma das linhas
    }
    free(Matriz);
}

int main(){
    int altura;
    printf("Digite a altura do triangulo: ");
    scanf("%d",&altura);
    char** Matriz = criar_matriz();
    print_triangulo(Matriz, altura);
    return 0;
}
