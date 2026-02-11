#include <stdio.h>
#include <stdlib.h>

struct tp_endereco{

    char rua[40];
    int numero;
    char bairro[40];
    char cidade[40];
    char estado[40];
    int cep;
};

struct tp_data_nascimento{

    int dia;
    int mes;
    int ano;
};

struct cadastro_cliente{

    char nome_cliente[40];
    int telefone;

    struct tp_endereco endereco;
    struct tp_data_nascimento data_nascimento;
}

cad_cliente[2];

int main(void){

    int i;

    printf("\n----------- Cadastro dos clientes -----------\n\n\n");

    for(i=0;i<2;i++){

        printf("\n\nNome do cliente: ");
        fflush(stdin);
        gets(cad_cliente[i].nome_cliente);

        printf("\nDigite o telefone do cliente: ");
        scanf("%d", &cad_cliente[i].telefone);

        printf("\nDigite a rua: ");
        fflush(stdin);
        gets(cad_cliente[i].endereco.rua);

        printf("\nDigite o numero: ");
        scanf("%d", &cad_cliente[i].endereco.numero);

        printf("\nBairro: ");
        fflush(stdin);
        gets(cad_cliente[i].endereco.bairro);

        printf("\nCidade: ");
        fflush(stdin);
        gets(cad_cliente[i].endereco.cidade);

        printf("\nEstado: ");
        fflush(stdin);
        gets(cad_cliente[i].endereco.estado);

        printf("\nCEP: ");
        scanf("%d", &cad_cliente[i].endereco.cep);



        printf("\nDia do nascimento: ");
        scanf("%d", &cad_cliente[i].data_nascimento.dia);

        printf("\nMes de nascimento: ");
        scanf("%d", &cad_cliente[i].data_nascimento.mes);

        printf("\nAno do nascimento: ");
        scanf("%d", &cad_cliente[i].data_nascimento.ano);

    }

    printf("\n----------- Dados dos clientes -----------\n\n\n");

    for(i=0;i<2;i++){

        printf("\nNome: %s", cad_cliente[i].nome_cliente);
        printf("\nRua: %s", cad_cliente[i].endereco.rua);
        printf("\nNumero: %d", cad_cliente[i].endereco.numero);
        printf("\nBairro: %s", cad_cliente[i].endereco.bairro);
        printf("\nCidade: %s", cad_cliente[i].endereco.cidade);
        printf("\nCEP: %d", cad_cliente[i].endereco.cep);

        printf("\nDia de nascimento: %d", cad_cliente[i].data_nascimento.dia);
        printf("\nMes de nascimento: %d", cad_cliente[i].data_nascimento.mes);
        printf("\nAno de nascimento: %d\n", cad_cliente[i].data_nascimento.ano);
    }






}
