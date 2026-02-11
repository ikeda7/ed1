#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    bool is_end_of_word;
} TrieNode;

TrieNode* create_node() {
    TrieNode* node = (TrieNode*) malloc(sizeof(TrieNode));
    node->is_end_of_word = false;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }
    return node;
}

void insert(TrieNode* root, char* word) {
    TrieNode* current_node = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (current_node->children[index] == NULL) {
            current_node->children[index] = create_node();
        }
        current_node = current_node->children[index];
    }
    current_node->is_end_of_word = true;
}

bool search(TrieNode* root, char* word) {
    TrieNode* current_node = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (current_node->children[index] == NULL) {
            return false;
        }
        current_node = current_node->children[index];
    }
    return current_node->is_end_of_word;
}

bool is_empty(TrieNode* node) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            return false;
        }
    }
    return true;
}

TrieNode* delete_helper(TrieNode* node, char* word, int depth) {
    if (node == NULL) {
        return NULL;
    }

    if (depth == strlen(word)) {
        if (node->is_end_of_word) {
            node->is_end_of_word = false;
        }

        if (is_empty(node)) {
            free(node);
            node = NULL;
        }

        return node;
    }

    int index = word[depth] - 'a';
    node->children[index] = delete_helper(node->children[index], word, depth + 1);

    if (is_empty(node) && node->is_end_of_word == false) {
        free(node);
        node = NULL;
    }

    return node;
}

void delete(TrieNode* root, char* word) {
    delete_helper(root, word, 0);
}

int main() {
    TrieNode* root = create_node();

    insert(root, "hello");
    insert(root, "world");
    insert(root, "hi");
    insert(root, "hey");

    printf("%d\n", search(root, "hello")); // 1
    printf("%d\n", search(root, "world")); // 1
    printf("%d\n", search(root, "hi")); // 1
    printf("%d\n", search(root, "hey")); // 1
    printf("%d\n", search(root, "h")); // 0
    printf("%d\n", search(root, "he")); // 0
    printf("%d\n", search(root, "hel")); // 0
    printf("%d\n", search(root, "hell")); // 0
    printf("%d\n", search(root, "helloo")); // 0
    printf("%d\n", search(root, "worl")); // 0
    printf("%d\n", search(root, "worldd")); // 0
    printf("%d\n", search(root, "hihi")); // 0
    printf("%d\n", search(root, "heyy")); // 0

    delete(root, "hello");
    delete(root, "hey");

    printf("%d\n", search(root, "hello")); // 0
    printf("%d\n", search(root, "world")); // 1
    printf("%d\n", search(root, "hi")); // 1
    printf("%d\n", search(root, "hey")); // 0

    return 0;
}
