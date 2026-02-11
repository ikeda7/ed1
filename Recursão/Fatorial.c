#include <stdio.h>
#include <stdlib.h>

int fatorial (int N){

    if(N==0){
        return 1;
    }else{
        return N * fatorial(N - 1);
    }

}

int main (){

    int n;

    scanf("%d",&n);
    fatorial(n);

    printf("\nFatorial de %d: %d\n", n, fatorial(n));

    system("pause");
    return 0;
}
