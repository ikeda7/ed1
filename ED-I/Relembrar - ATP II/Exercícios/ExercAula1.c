#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX 2
#define MAX_LOGIN 12
#define MAX_PASSWORD 6

struct Controle{

    char login[MAX_LOGIN];
    char senha[MAX_PASSWORD];
    int priv_armamento, priv_navegacao, priv_comunicacoes;
    int nUsuarios;
};

void cadastro(struct Controle* controle){

    printf("\n\nCadastro de usuários\n\n");

    if(controle->nUsuarios == MAX){
        printf("Tabela de controle de acessos cheia.\n");
    }

    for(int i = controle->nUsuarios; i < MAX; i++) {
        printf("\nDigite o login do usuário %d: ", i + 1);
        scanf("%s", &controle[i].login);
        printf("Digite a senha do usuário %d: ", i + 1);
        scanf("%s", &controle[i].senha);
        printf("Digite o privilégio de armamento (de 0 a 9) do usuário %d: ", i+1);
        scanf("%d", &controle[i].priv_armamento);
        printf("Digite o privilégio de navegação (de 0 a 9) do usuário %d: ", i+1);
        scanf("%d", &controle[i].priv_navegacao);
        printf("Digite o privilégio de comunicações (de 0 a 9) do usuário %d: ", i+1);
        scanf("%d", &controle[i].priv_comunicacoes);

        controle->nUsuarios++;
    }

}

void lista(struct Controle* controle, int nUsuarios){

    if(controle->nUsuarios == 0){
        printf("Nenhum usuário cadastrado.\n");
        return;
    }

    printf("\nUsuarios cadastrados: ");

    for(int i = 0; i < controle->nUsuarios; i++){
        printf("\nAcessos do usuário %s: \n", controle[i].login);
        printf("Privilégios de armamento: %d\n", controle[i].priv_armamento);
        printf("Privilégios de navegação: %d\n", controle[i].priv_navegacao);
        printf("Privilégios de comunicações: %d\n", controle[i].priv_comunicacoes);
    }
}

void mensagem(struct Controle* controle, int subsistema, int numSubsistema){

    int priv;

    printf("Valor do subsistema: %d", subsistema);

    switch(subsistema) {
        case 1:
            priv = controle->priv_armamento;
            break;
        case 2:
            priv = controle->priv_navegacao;
            break;
        case 3:
            priv = controle->priv_comunicacoes;
            break;
        default:
            printf("Subsistema inválido!\n");
            return;
    }

    if(priv >= 5) {
        printf("Acesso permitido ao subsistema %d.\n", numSubsistema);
    } else {
        printf("Acesso negado ao subsistema %d.\n", numSubsistema);
    }
}

int pedirAcesso(struct Controle* controle, char login[MAX_LOGIN], char senha[MAX_PASSWORD]){

    printf("Insira o login: ");
    scanf("%s", login);
    printf("Insira a senha: ");
    scanf("%s", senha);

    for(int i = 0; i < controle->nUsuarios; i++){
        if(strcmp(login, controle[i].login) == 0 && strcmp(senha, controle[i].senha) == 0){
            printf("Sucesso!\n");
            printf("\nInsira qual subsistema deseja verificar os privlégios(1 - Armamento, 2- Navegação, 3 - Comunicações): ");
            int subsistema;
            scanf("%d", &subsistema);

            switch(subsistema){
            case 1:
                mensagem(controle, controle[i].priv_armamento, subsistema);
                return;
            case 2:
                mensagem(controle, controle[i].priv_navegacao, subsistema);
                return;
            case 3:
                mensagem(controle, controle[i].priv_comunicacoes, subsistema);
                return;
            default:
                printf("\nOpção inválida.\n");
                return -1;
            }

        }
    }
    printf("\nUsuário não encontrado.\n");
    return -1;
}

int main(){

    setlocale(LC_ALL, "portuguese");

    struct Controle controle = { .nUsuarios = 0 };
    char login[MAX_LOGIN], senha[MAX_PASSWORD];
    int subsistema;

    int escolha = -1;

    while(escolha != 0){

        printf("\n-- Controle de Acesso --\n");
        printf("1 - Cadastrar usuário\n");
        printf("2 - Listar usuários\n");
        printf("3 - Pedir acesso\n");
        printf("0 - Sair\n");
        printf("------------------------\n");
        printf("Escolha: ");
        scanf("%d", &escolha);

        switch(escolha){
            case 1:
                cadastro(&controle);
                break;
            case 2:
                lista(&controle, controle.nUsuarios);
                break;
            case 3:
                pedirAcesso(&controle, login, senha);
                break;
            case 0:
                printf("\nSaindo...\n");
                break;
            default:
                printf("\nOpção inválida!\n");
                break;
        }
    }
    return 0;
}

