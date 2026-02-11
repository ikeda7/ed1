#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Candidato.c"
#include <conio.h>

int main(){

    ListaCandidatos lista;
    lista.numCandidatos = 0;

    Candidato candidato1 = {"11111111-1", "Joao", "12345678", "Rua A"};
    Candidato candidato2 = {"22222222-2", "Maria", "98765432", "Rua B"};
    Candidato candidato3 = {"33333333-3", "Pedro", "55556666", "Rua C"};

    Inserir(&lista, candidato1);
    Inserir(&lista, candidato2);
    Inserir(&lista, candidato3);

    printf("Candidatos registrados:\n");
    for(int i = 0; i < lista.numCandidatos; i++){
        printf("RG: %s\n", lista.candidatos[i].rg);
        printf("Nome: %s\n", lista.candidatos[i].nome);
        printf("Telefone: %s\n", lista.candidatos[i].telefone);
        printf("Endereco: %s\n\n", lista.candidatos[i].endereco);
    }

    Remover(&lista, "22222222-2");

    printf("Candidatos registrados:\n");
    for(int i = 0; i < lista.numCandidatos; i++){
        printf("RG: %s\n", lista.candidatos[i].rg);
        printf("Nome: %s\n", lista.candidatos[i].nome);
        printf("Telefone: %s\n", lista.candidatos[i].telefone);
        printf("Endereco: %s\n\n", lista.candidatos[i].endereco);
    }

    Candidato candidato4;
    Alterar(&lista, candidato4, "11111111-1");

    printf("Candidatos registrados:\n");
    for(int i = 0; i < lista.numCandidatos; i++){
        printf("RG: %s\n", lista.candidatos[i].rg);
        printf("Nome: %s\n", lista.candidatos[i].nome);
        printf("Telefone: %s\n", lista.candidatos[i].telefone);
        printf("Endereco: %s\n\n", lista.candidatos[i].endereco);
    }

    return 0;

}
