#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Candidato.h"

int Pesquisar(ListaCandidatos* lista, char *rg){
    for(int i = 0; i < lista->numCandidatos; i++){
        if(strcmp(lista->candidatos[i].rg, rg) == 0){
            return i;
        }
    }
    return -1;
}

void Inserir(ListaCandidatos* lista, Candidato candidato){
    if(lista->numCandidatos == MAX){
        printf("A lista está cheia.\n");
        return;
    }

    if(Pesquisar(lista, candidato.rg) != -1){
        printf("Candidato já registrado.\n");
        return;
    }

    lista->candidatos[lista->numCandidatos] = candidato;
    lista->numCandidatos++;
}

void Remover(ListaCandidatos* lista, char *rg){
    int i = Pesquisar(lista, rg);
    if(i == -1){
        printf("Candidato não encontrado.\n");
        return;
    }
    Candidato candidatoRemovido = lista->candidatos[i];

    printf("Dados do candidato a ser removido:\n");
    printf("RG: %s\n", candidatoRemovido.rg);
    printf("Nome: %s\n", candidatoRemovido.nome);
    printf("Telefone: %s\n", candidatoRemovido.telefone);
    printf("Endereço: %s\n", candidatoRemovido.endereco);

    printf("\nDeseja realmente remover este candidato? (S/N) ");
    char resposta;
    scanf(" %c", &resposta);

    if(resposta == 'S' || resposta == 's'){
        lista->numCandidatos--;
        lista->candidatos[i] = lista->candidatos[lista->numCandidatos];
        printf("Candidato com o RG: %s removido com sucesso.\n", rg);
    }
}

void Alterar(ListaCandidatos* lista, Candidato candidato, char *rg){
    int i = Pesquisar(lista, rg);
    if(i == -1){
        printf("Candidato não encontrado.\n");
        return;
    }

    Candidato candidatoAlterar = lista->candidatos[i];

    printf("\nDados atuais do candidato:\n");
    printf("Nome: %s\n", candidatoAlterar.nome);
    printf("Telefone: %s\n", candidatoAlterar.telefone);
    printf("Endereco: %s\n\n", candidatoAlterar.endereco);

    printf("\nDigite os novos dados do candidato:\n");

    fflush(stdin);

    printf("Nome (atual: %s): ", candidatoAlterar.nome);
    gets(candidatoAlterar.nome);

    printf("Telefone (atual: %s): ", candidatoAlterar.telefone);
    gets(candidatoAlterar.telefone);

    printf("Endereco (atual: %s): ", candidatoAlterar.endereco);
    gets(candidatoAlterar.endereco);

    lista->candidatos[i] = candidatoAlterar;
    printf("Candidato com o RG: %s alterado com sucesso.\n", rg);
}
