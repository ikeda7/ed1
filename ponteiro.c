#include<stdio.h>
#include <stdlib.h>

void soma5(int *pvariavel)
{
*pvariavel = *pvariavel + 5;
}

int main(){
    int a;
    scanf("%d",&a);
    printf("\n a: %d", a);
    soma5(&a); //ou soma5(ptr); já que ptr armazena &a
    printf("\n a: %d", a);
}
