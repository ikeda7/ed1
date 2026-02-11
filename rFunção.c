#include <stdio.h>
#include <stdlib.h>

int quadrado(int a){

    return a*a;
}

int main(){

    int x, y;

    printf("Digite o x: ");
    scanf("%d",&x);

    y=quadrado(x);

    printf("y = %d\n", y);
    system("pause");

    return 0;
}
