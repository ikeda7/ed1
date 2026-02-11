#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura para um nó da Árvore Binária
typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
} Node;

// Função para gerar um vetor randômico com 7 posições
void generateRandomVector(int vector[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        vector[i] = rand() % 100; // Números de 0 a 99 para exemplo
    }
}

// Função para salvar um vetor em um arquivo TXT
void saveVectorToTxt(int vector[], int size, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo TXT");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "%d\n", vector[i]);
    }

    fclose(file);
}

// Função para salvar um vetor em um arquivo binário
void saveVectorToBinary(int vector[], int size, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo binário");
        exit(EXIT_FAILURE);
    }

    fwrite(vector, sizeof(int), size, file);

    fclose(file);
}

// Função para inserir um valor em uma Árvore Binária
Node* insert(Node* root, int key) {
    if (root == NULL) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->key = key;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }

    return root;
}

// Função para construir uma Árvore Binária a partir de um vetor
Node* buildBinaryTree(int vector[], int size) {
    Node* root = NULL;
    for (int i = 0; i < size; i++) {
        root = insert(root, vector[i]);
    }
    return root;
}

// Função para realizar o HeapSort em uma Árvore Binária
void heapSort(Node* root) {
    // Implemente o HeapSort aqui
}

// Função para exibir graficamente a Árvore Binária (utilizando SDL para exemplo)
void displayTree(Node* root) {
    // Implemente a lógica de exibição gráfica aqui
}

int main() {
    const char* txtFilename = "random_vector.txt";
    const char* binFilename = "random_vector.bin";
    int vector[7];

    // 1. Gerar vetor randômico
    generateRandomVector(vector, 7);

    // 2. Salvar vetor em arquivo TXT
    saveVectorToTxt(vector, 7, txtFilename);

    // 3. Salvar vetor em arquivo binário
    saveVectorToBinary(vector, 7, binFilename);

    // 4. Construir Árvore Binária
    Node* root = buildBinaryTree(vector, 7);

    // 5. Ordenar Árvore Binária com HeapSort
    heapSort(root);

    // 6. Exibir graficamente a Árvore Binária
    displayTree(root);

    return 0;
}
