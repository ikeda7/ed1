#include <stdio.h>
#include <string.h>

#define MAX 50

int main(void){
    char str1[MAX], str2[MAX], str3[MAX];
    int i;

    printf("Digite a primeira string: ");
    fgets(str1, MAX, stdin);
    printf("Digite a primeira string: ");
    fgets(str2, MAX, stdin);

    strcat(str1, str2);

    printf("STRING CONCATENADA: %s", str1);


return 0;
}
