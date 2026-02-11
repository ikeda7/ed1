#include <stdio.h>
#include <stdlib.h>

int main(){

    int tempoSimulacao=500, tempoAtual;
int atendimentoCaixa[4]; // Utilizando 4 caixas
while (tempoAtual <=  tempoSimulacao) {
	// chega um cliente em qual unidade tempo ? chegada = random(1);
    if (chegada)
    {
      xfila = random(4); (Caixas de 0 - 3) // em qual fila inserir
      inserir_fila(Caixas[xfila], tempoAtual);
}
// verificando apenas para o caixa 0
if (atendimentoCaixa[0] == 0) // caixa está disponível
{
if (!filaVazia(Caixas[0]))
{
    removerFila(Caixas[0], elemento); // retira elemento fila
// opção 1 do tempo de atendimento (tipo de operação)
              y = random(3); //0 -  saque (5ut) ; 1 - deposito (7 ut); 2 - transacao (10ut)
    if (y == 0) atendimentoCaixa[0] = 5;
    if (y == 1) atendimentoCaixa[0] = 7;
    if (y == 2) atendimentoCaixa[0] = 10;
// opção 2 (sorteia o tempo de atendimento)
  atendimentoCaixa[0] = random(20);
} else atendimentoCaixa[0] = atendimentoCaixa[0] - 1;// decrementa o tempo de atendimento



}
