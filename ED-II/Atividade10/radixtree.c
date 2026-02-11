#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26

// Definição de uma estrutura de nó da árvore
typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    int isEndOfWord;
} TrieNode;

// Função para criar um novo nó da árvore
TrieNode* createNode() {
    TrieNode* newNode = (TrieNode*)malloc(sizeof(TrieNode));
    newNode->isEndOfWord = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        newNode->children[i] = NULL;
    }
    return newNode;
}

// Função para inserir uma palavra na árvore
void insert(TrieNode* root, const char* word) {
    TrieNode* current = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (!current->children[index]) {
            current->children[index] = createNode();
        }
        current = current->children[index];
    }
    current->isEndOfWord = 1;
}

// Função para verificar se uma palavra existe na árvore
int search(TrieNode* root, const char* word) {
    TrieNode* current = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (!current->children[index]) {
            return 0; // A palavra não está na árvore
        }
        current = current->children[index];
    }
    return (current != NULL && current->isEndOfWord);
}

// Função para imprimir todas as palavras da árvore
void printWords(TrieNode* root, char buffer[], int depth) {
    if (root->isEndOfWord) {
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) {
            buffer[depth] = 'a' + i;
            printWords(root->children[i], buffer, depth + 1);
        }
    }
}

int main() {
    TrieNode* root = createNode();

    insert(root, "apple");
    insert(root, "app");
    insert(root, "banana");
    insert(root, "bat");

    printf("Palavras na árvore:\n");
    char buffer[100];
    printWords(root, buffer, 0);

    printf("Busca por 'apple': %s\n", search(root, "apple") ? "Encontrado" : "Não encontrado");
    printf("Busca por 'orange': %s\n", search(root, "orange") ? "Encontrado" : "Não encontrado");

    return 0;
}
