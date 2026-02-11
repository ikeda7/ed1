#include <stdio.h>
#include <stdlib.h>

#define T 3 // Número mínimo de chaves em um nó interno
#define MAX_RECORDS (2 * T - 1)

// Estrutura de um registro
struct Record {
    int key;
    // Outros campos do registro
};

// Estrutura de um nó da árvore B+
struct Node {
    struct Record records[MAX_RECORDS];
    struct Node* children[MAX_RECORDS + 1];
    int num_records;
    int is_leaf;
};

// Protótipos de funções
struct Node* create_node(int leaf);
void external_quick_sort(struct Record arr[], int num_records);
void insert_in_leaf(struct Node* node, struct Record record);
void insert_in_internal(struct Node* node, struct Record record, struct Node* right_child);
void split_leaf(struct Node* parent, int index);
struct Node* insert(struct Node* root, struct Record record);
void print_tree(struct Node* root);

// Função para criar um novo nó
struct Node* create_node(int leaf) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->num_records = 0;
    new_node->is_leaf = leaf;
    return new_node;
}

// Função QuickSort para ordenar registros
void quick_sort(struct Record arr[], int low, int high) {
    if (low < high) {
        int pi = low + (high - low) / 2;
        struct Record pivot = arr[pi];
        int i = low;
        int j = high;

        while (i <= j) {
            while (arr[i].key < pivot.key) {
                i++;
            }

            while (arr[j].key > pivot.key) {
                j--;
            }

            if (i <= j) {
                struct Record temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++;
                j--;
            }
        }

        if (low < j) {
            quick_sort(arr, low, j);
        }

        if (i < high) {
            quick_sort(arr, i, high);
        }
    }
}

// Função para ordenar os registros em um nó folha usando QuickSort
void external_quick_sort(struct Record arr[], int num_records) {
    quick_sort(arr, 0, num_records - 1);
}

// Função para inserir um registro em um nó folha
void insert_in_leaf(struct Node* node, struct Record record) {
    int i = node->num_records - 1;
    while (i >= 0 && record.key < node->records[i].key) {
        node->records[i + 1] = node->records[i];
        i--;
    }
    node->records[i + 1] = record;
    node->num_records++;
}

// Função para inserir um registro em um nó interno
void insert_in_internal(struct Node* node, struct Record record, struct Node* right_child) {
    int i = node->num_records - 1;
    while (i >= 0 && record.key < node->records[i].key) {
        node->records[i + 1] = node->records[i];
        node->children[i + 2] = node->children[i + 1];
        i--;
    }
    node->records[i + 1] = record;
    node->children[i + 2] = right_child;
    node->num_records++;
}

// Função para dividir um nó folha
void split_leaf(struct Node* parent, int index) {
    struct Node* child = parent->children[index];
    struct Node* new_leaf = create_node(1);

    // Mova metade dos registros para o novo nó folha
    for (int i = T; i < MAX_RECORDS; i++) {
        new_leaf->records[i - T] = child->records[i];
        child->num_records--;
    }

    // Atualize o número de registros nos nós
    child->num_records = T;
    new_leaf->num_records = T;

    // Insira a chave média no pai
    struct Record median = child->records[T - 1];
    insert_in_internal(parent, median, new_leaf);

    // Ajuste os ponteiros dos filhos do pai
    for (int i = parent->num_records; i > index; i--) {
        parent->children[i + 1] = parent->children[i];
    }
    parent->children[index + 1] = new_leaf;
}

// Função para inserir um registro na árvore B+
struct Node* insert(struct Node* root, struct Record record) {
    if (root == NULL) {
        // Cria uma nova raiz se a árvore estiver vazia
        struct Node* new_root = create_node(1); // A raiz é uma folha
        new_root->records[0] = record;
        new_root->num_records++;
        return new_root;
    } else if (root->is_leaf) {
        // Inserção em um nó folha
        if (root->num_records < MAX_RECORDS) {
            insert_in_leaf(root, record);
        } else {
            // Divide o nó folha e atualiza a árvore
            struct Node* new_root = create_node(0); // A raiz não é mais uma folha
            new_root->children[0] = root;
            split_leaf(new_root, 0);
            root = insert(root, record);
        }
        return root;
    } else {
        // Encontre o filho apropriado e insira recursivamente
        int i = 0;
        while (i < root->num_records && record.key > root->records[i].key) {
            i++;
        }
        root->children[i] = insert(root->children[i], record);

        // Verifique se é necessário dividir o filho
        if (root->children[i]->num_records > MAX_RECORDS) {
            // Divide o filho e atualiza a árvore
            split_leaf(root, i);
        }
        return root;
    }
}

// Função para imprimir todas as chaves da árvore B+
void print_tree(struct Node* root) {
    if (root != NULL) {
        if (root->is_leaf) {
            for (int i = 0; i < root->num_records; i++) {
                printf("%d ", root->records[i].key);
            }
        } else {
            for (int i = 0; i < root->num_records; i++) {
                print_tree(root->children[i]);
                printf("%d ", root->records[i].key);
            }
            print_tree(root->children[root->num_records]);
        }
    }
}

int main() {
    struct Node* root = NULL;
    struct Record records[] = {{3}, {7}, {2}, {8}, {5}, {1}, {9}, {4}, {6}};
    int num_records = sizeof(records) / sizeof(records[0]);

    for (int i = 0; i < num_records; i++) {
        root = insert(root, records[i]);
    }

    // Ordena registros em nós folha usando QuickSort Externo
    external_quick_sort(records, num_records);

    // Imprime a árvore B+ ordenada
    printf("Árvore B+ ordenada: ");
    print_tree(root);
    printf("\n");

    return 0;
}
