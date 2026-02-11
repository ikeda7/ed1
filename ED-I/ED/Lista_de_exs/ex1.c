#include <stdio.h>
#include <stdlib.h>
#define MAX_NOS 10

typedef struct Nos {
	char esta_vazio;
	int valor;
	int indice_proximo;
} Nos;

typedef struct Lista {
	Nos nos[MAX_NOS]
	int dispo;
	int prim;
} Lista;



Lista* criar_lista() {
	Lista* ptr_lista = malloc(sizeof(Lista));
	ptr_lista->prim = -1;
    ptr_lista->dispo = 0;
	for (int i = 0; i < MAX_NOS; i++) {
		ptr_lista->nos[i].indice_proximo = -1;
		ptr_lista->nos[i].esta_vazio = 1;
	}
	return ptr_lista;
}

int tamanho_lista(Lista *ptr_lista){

}

int main(){
    Lista *lista;
    lista = criar_lista();
    return 0;
}
