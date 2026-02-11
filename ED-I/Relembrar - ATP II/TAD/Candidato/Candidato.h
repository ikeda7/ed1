#define TAM_RG 15
#define TAM_NOME 16
#define TAM_TEL 14
#define TAM_END 60
#define MAX 200

typedef struct{
    char rg[TAM_RG];
    char nome[TAM_NOME];
    char telefone[TAM_TEL];
    char endereco[TAM_END];
} Candidato;

typedef struct{
    Candidato candidatos[MAX];
    int numCandidatos;
} ListaCandidatos;

int Pesquisar(ListaCandidatos* lista, char *rg);

void Inserir(ListaCandidatos* lista, Candidato candidato);

void Remover(ListaCandidatos* lista, char *rg);

void Alterar(ListaCandidatos* lista, Candidato candidato, char *rg);
