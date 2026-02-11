#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct tpvetor
{
    int vetor [MAX];
    int n; // número de elementos
};

void impvet(struct tpvetor v, int i)
{
   if (i < v.n)
   {
    printf("%d",v.vetor[i]);
    impvet(v,i+1);
   }
}

main()
{
struct tpvetor vetor;
vetor.vetor [0] = 10;
vetor.vetor [1] = 5;
vetor.vetor [2] = 4;
vetor.vetor [3] = 15;
vetor.vetor [4] = 65;
vetor.vetor [5] = 52;
vetor.vetor [6] = 7;
vetor.vetor [7] = 9;
vetor.vetor [8] = 35;
vetor.vetor [9] = 115;
vetor.vetor [MAX-1] = -1;
vetor.n = 10;
impvetor(vetor, 0);
}

