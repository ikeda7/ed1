#include <stdio.h>

void Imprimir(int matriz[5][5]){
   int nlin=5, ncol=5;
   for(int i=0;i<nlin;i++){
        for(int j=0;j<ncol;j++){
            printf("|%d|",matriz[i][j]);
        }
   printf("\n");
   }
}

int main(){
    int matriz[5][5];
    Imprimir(matriz);
}
