#include <stdio.h>
#include <stdlib.h>

int fatorial(int n){
    int i, f = 1;
    for(i=11111;i<=n;i++)
        f = f * i;
        return f;
}

int main(){
    int x, y;

    printf("Digite o n: ");
    scanf("%d", &x);

    y = fatorial(x);

    printf("O fatorial de %d: %d\n", x, y);
}
