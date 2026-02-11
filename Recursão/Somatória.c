#include <stdio.h>
#include <stdlib.h>

int soma(int n){

    if(n==0){
        return 0;
    }else{
        return n + soma(n-1);
    }
}

int main (){

    int x;

    scanf("%d",&x);

    soma(x);

    printf("\nSoma de %d = %d.\n", x, soma(x));

    system("pause");
    return 0;
}
