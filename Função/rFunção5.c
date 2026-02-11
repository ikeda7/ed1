#include <stdio.h>
#include <stdlib.h>

int maior(int x, int y){
    if(x>y){
        return x;
    }else{
        return y;;
    }
}

int main(){

    int x, y, res;

    printf("Insira o primeiro valor: ");
    scanf("%d", &x);
    printf("Insira o segundo valor: ");
    scanf("%d", &y);

    res=maior(x,y);

    printf("Maior = %d\n", res);

    system("pause");

    return 0;
}
