#include <stdio.h>
#include <locale.h>

int main(){

    setlocale(LC_ALL,"portuguese");

    float x, y, soma, sub, mult, div;
    char sinal;

    printf("CALCULADORA SIMPLES\n\n");

    printf("Insira o primeiro número\n");
    scanf("%f",&x);
    printf("\nInsira o sinal de operação (+, -, * ou /)\n");
    scanf(" %c",&sinal);
    printf("\nInsira o segundo número\n");
    scanf("%f",&y);


    if(sinal=='+'){
        soma = x + y;
        printf("\n%.2f + %.2f = %.2f\n", x, y, soma);
    }
    if(sinal=='-'){
        sub = x - y;
        printf("\n%.2f - %.2f = %.2f\n", x, y, sub);
    }
    if(sinal=='*'){
        mult = x * y;
        printf("\n%.2f * %.2f = %.2f\n", x, y, mult);
    }
    if(sinal=='/'){
        div = x / y;
        printf("\n%.2f / %.2f = %.2f\n", x, y, div);
    }if(sinal != '+' && sinal != '-' && sinal != '*' && sinal != '/'){
        printf("\nSinal de operação inválido.\n");
    }

    return 0;

}
