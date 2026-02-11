#include <stdio.h>
#include <stdlib.h>

int main(void){

    int x, *ptrx, **pptrx;

    x = 0;

    printf("Valor de x: %d\n",x);
    printf("Endereco de x: %x\n\n", &x);

    ptrx = &x;
    pptrx = &ptrx;

    printf("Valor de x: %d\n",x);
    printf("Endereco de memoria apontado por ptr: %x\n", ptrx);
    printf("Endereco de memoria de ptr: %x\n\n", pptrx);

    system("pause");

    return 0;
}
