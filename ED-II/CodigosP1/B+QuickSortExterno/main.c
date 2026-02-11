#include <stdio.h>
#include <stdlib.h>

#define T 3 // Número mínimo de chaves em um nó interno

// Estrutura de um nó da árvore B+
struct Node {
    int keys[2 * T - 1];
    struct Node* children[2 * T];
    int num_keys;
    int is_leaf;
};

// Função para criar um novo nó
struct Node* create_node(int leaf) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->num_keys = 0;
    new_node->is_leaf = leaf;
    return new_node;
}

// Função para inserir uma chave em um nó
void insert_in_node(struct Node* node, int key) {
    int i = node->num_keys - 1;
    while (i >= 0 && key < node->keys[i]) {
        node->keys[i + 1] = node->keys[i];
        i--;
    }
    node->keys[i + 1] = key;
    node->num_keys++;
}

// Função para dividir um nó em dois
struct Node* split(struct Node* parent, int index) {
    struct Node* new_node = create_node(parent->children[index]->is_leaf);
    struct Node* child = parent->children[index];
    parent->num_keys--;

    // Move metade das chaves e filhos para o novo nó
    for (int i = T; i < 2 * T - 1; i++) {
        new_node->keys[i - T] = child->keys[i];
        child->keys[i] = 0; // Limpa as chaves no nó antigo
        new_node->children[i - T] = child->children[i];
        child->children[i] = NULL;
        new_node->num_keys++;
        child->num_keys--;
    }

    // Move a chave do meio para o nó pai
    int mid_key = child->keys[T - 1];
    insert_in_node(parent, mid_key);

    // Ajusta os ponteiros dos filhos do nó pai
    for (int i = parent->num_keys; i > index; i--) {
        parent->children[i + 1] = parent->children[i];
    }
    parent->children[index + 1] = new_node;

    return parent;
}

// Função de mesclagem para mesclar duas partes ordenadas em um nó interno
void mergeInternal(struct Node* node, int left, int middle, int right) {
    int n1 = middle - left + 1;
    int n2 = right - middle;

    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = node->keys[left + i];
    }
    for (int i = 0; i < n2; i++) {
        R[i] = node->keys[middle + 1 + i];
    }

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            node->keys[k] = L[i];
            i++;
        } else {
            node->keys[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        node->keys[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        node->keys[k] = R[j];
        j++;
        k++;
    }
}

// Função de classificação QuickSort externa em um nó interno
void quickSortInternal(struct Node* node, int left, int right) {
    if (left < right) {
        int middle = (left + right) / 2;
        quickSortInternal(node, left, middle);
        quickSortInternal(node, middle + 1, right);
        mergeInternal(node, left, middle, right);
    }
}

// Função para realizar a ordenação QuickSort externa em um nó interno da árvore B+
void quickSortExternal(struct Node* root) {
    if (!root->is_leaf) {
        // Se não for uma folha, ordene os nós filhos primeiro
        for (int i = 0; i <= root->num_keys; i++) {
            quickSortExternal(root->children[i]);
        }

        // Em seguida, ordene as chaves internas usando o QuickSort
        quickSortInternal(root, 0, root->num_keys - 1);
    }
}

// Função para inserir uma chave na árvore B+
struct Node* insert(struct Node* root, int key) {
    if (root == NULL) {
        // Cria uma nova raiz se a árvore estiver vazia
        struct Node* new_root = create_node(1); // A raiz é uma folha
        new_root->keys[0] = key;
        new_root->num_keys++;
        return new_root;
    } else if (root->is_leaf) {
        // Inserção em uma folha
        if (root->num_keys < 2 * T - 1) {
            insert_in_node(root, key);
        } else {
            // Divide a folha e atualiza a árvore
            struct Node* new_root = create_node(0); // A raiz não é mais uma folha
            new_root->children[0] = root;
            split(new_root, 0);
            root = insert(root, key);
        }
        return root;
    } else {
        // Encontra o filho apropriado e insere recursivamente
        int i = 0;
        while (i < root->num_keys && key > root->keys[i]) {
            i++;
        }
        root->children[i] = insert(root->children[i], key);

        // Verifica se é necessário dividir o filho
        if (root->children[i]->num_keys >= 2 * T - 1) {
            root = split(root, i);
        }
        return root;
    }
}

// Função para imprimir todas as chaves da árvore B+
void print_tree(struct Node* root) {
    if (root != NULL) {
        if (root->is_leaf) {
            for (int i = 0; i < root->num_keys; i++) {
                printf("%d ", root->keys[i]);
            }
        } else {
            for (int i = 0; i < root->num_keys; i++) {
                print_tree(root->children[i]);
                printf("%d ", root->keys[i]);
            }
            print_tree(root->children[root->num_keys]);
        }
    }
}

int main() {
    struct Node* root = NULL;

    int keys[] = {2, 5, 3, 7, 1};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, keys[i]);
    }

    // Ordena os nós internos da árvore B+
    quickSortExternal(root);

    printf("Árvore B+ após ordenação dos nós internos:\n");
    print_tree(root);
    printf("\n");

    return 0;
}
