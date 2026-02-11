#include <stdio.h>
#include <stdlib.h>

#define T 3

typedef struct Node {
    int keys[2 * T - 1];
    struct Node* children[2 * T];
    int isLeaf;
    int numKeys;
} Node;

Node* createNode() {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->isLeaf = 1;
    newNode->numKeys = 0;
    return newNode;
}

void splitChild(Node* parent, int index, Node* child) {
    Node* newChild = createNode();
    newChild->isLeaf = child->isLeaf;
    newChild->numKeys = T - 1;

    for (int i = 0; i < T - 1; i++) {
        newChild->keys[i] = child->keys[i + T];
    }

    if (!child->isLeaf) {
        for (int i = 0; i < T; i++) {
            newChild->children[i] = child->children[i + T];
        }
    }

    child->numKeys = T - 1;

    for (int i = parent->numKeys; i > index; i--) {
        parent->children[i + 1] = parent->children[i];
    }

    parent->children[index + 1] = newChild;

    for (int i = parent->numKeys - 1; i >= index; i--) {
        parent->keys[i + 1] = parent->keys[i];
    }

    parent->keys[index] = child->keys[T - 1];
    parent->numKeys++;
}

void insertNonFull(Node* node, int key) {
    int i = node->numKeys - 1;

    if (node->isLeaf) {
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->numKeys++;
    } else {
        while (i >= 0 && key < node->keys[i]) {
            i--;
        }
        i++;

        if (node->children[i]->numKeys == 2 * T - 1) {
            splitChild(node, i, node->children[i]);

            if (key > node->keys[i]) {
                i++;
            }
        }

        insertNonFull(node->children[i], key);
    }
}

void insert(Node** root, int key) {
    Node* rootCopy = *root;

    if (rootCopy->numKeys == 2 * T - 1) {
        Node* newRoot = createNode();
        newRoot->children[0] = rootCopy;
        *root = newRoot;
        splitChild(newRoot, 0, rootCopy);
        insertNonFull(newRoot, key);
    } else {
        insertNonFull(rootCopy, key);
    }
}

void inorderTraversal(Node* node) {
    if (node) {
        int i;
        for (i = 0; i < node->numKeys; i++) {
            inorderTraversal(node->children[i]);
            printf("%d ", node->keys[i]);
        }
        inorderTraversal(node->children[i]);
    }
}

void preorderTraversal(Node* node) {
    if (node) {
        int i;
        for (i = 0; i < node->numKeys; i++) {
            printf("%d ", node->keys[i]);
            preorderTraversal(node->children[i]);
        }
        preorderTraversal(node->children[i]);
    }
}

Node* search(Node* node, int key) {
    int i = 0;

    while (i < node->numKeys && key > node->keys[i]) {
        i++;
    }

    if (i < node->numKeys && key == node->keys[i]) {
        return node;
    }

    if (node->isLeaf) {
        return NULL;
    } else {
        return search(node->children[i], key);
    }
}

void removeFromLeaf(Node* node, int index) {
    for (int i = index + 1; i < node->numKeys; i++) {
        node->keys[i - 1] = node->keys[i];
    }
    node->numKeys--;
}

void removeFromNonLeaf(Node* node, int index) {
    int key = node->keys[index];

    if (node->children[index]->numKeys >= T) {
        int pred = node->children[index]->keys[node->children[index]->numKeys - 1];
        node->keys[index] = pred;
        removeFromTree(&node->children[index], pred);
    } else if (node->children[index + 1]->numKeys >= T) {
        int succ = node->children[index + 1]->keys[0];
        node->keys[index] = succ;
        removeFromTree(&node->children[index + 1], succ);
    } else {
        merge(node, index);
        removeFromTree(&node->children[index], key);
    }
}

void removeFromTree(Node** root, int key) {
    Node* node = *root;
    int index = 0;

    while (index < node->numKeys && key > node->keys[index]) {
        index++;
    }

    if (index < node->numKeys && key == node->keys[index]) {
        if (node->isLeaf) {
            removeFromLeaf(node, index);
        } else {
            removeFromNonLeaf(node, index);
        }
    } else {
        if (node->isLeaf) {
            printf("A chave %d não está presente na árvore.\n", key);
            return;
        }

        int flag = (index == node->numKeys) ? 1 : 0;

        if (node->children[index]->numKeys < T) {
            fill(node, index);
        }

        if (flag && index > node->numKeys) {
            removeFromTree(&node->children[index - 1], key);
        } else {
            removeFromTree(&node->children[index], key);
        }
    }
}

void fill(Node* node, int index) {
    if (index != 0 && node->children[index - 1]->numKeys >= T) {
        borrowFromPrev(node, index);
    } else if (index != node->numKeys && node->children[index + 1]->numKeys >= T) {
        borrowFromNext(node, index);
    } else {
        if (index != node->numKeys) {
            merge(node, index);
        } else {
            merge(node, index - 1);
        }
    }
}

void borrowFromPrev(Node* node, int index) {
    Node* child = node->children[index];
    Node* sibling = node->children[index - 1];

    for (int i = child->numKeys - 1; i >= 0; i--) {
        child->keys[i + 1] = child->keys[i];
    }

    if (!child->isLeaf) {
        for (int i = child->numKeys; i >= 0; i--) {
            child->children[i + 1] = child->children[i];
        }
    }

    child->keys[0] = node->keys[index - 1];

    if (!child->isLeaf) {
        child->children[0] = sibling->children[sibling->numKeys];
    }

    node->keys[index - 1] = sibling->keys[sibling->numKeys - 1];
    child->numKeys++;
    sibling->numKeys--;
}

void borrowFromNext(Node* node, int index) {
    Node* child = node->children[index];
    Node* sibling = node->children[index + 1];

    child->keys[child->numKeys] = node->keys[index];

    if (!child->isLeaf) {
        child->children[child->numKeys + 1] = sibling->children[0];
    }

    node->keys[index] = sibling->keys[0];

    for (int i = 1; i < sibling->numKeys; i++) {
        sibling->keys[i - 1] = sibling->keys[i];
    }

    if (!sibling->isLeaf) {
        for (int i = 1; i <= sibling->numKeys; i++) {
            sibling->children[i - 1] = sibling->children[i];
        }
    }

    child->numKeys++;
    sibling->numKeys--;
}

void merge(Node* node, int index) {
    Node* child = node->children[index];
    Node* sibling = node->children[index + 1];

    child->keys[T - 1] = node->keys[index];

    for (int i = 0; i < sibling->numKeys; i++) {
        child->keys[i + T] = sibling->keys[i];
    }

    if (!child->isLeaf) {
        for (int i = 0; i <= sibling->numKeys; i++) {
            child->children[i + T] = sibling->children[i];
        }
    }

    for (int i = index + 1; i < node->numKeys; i++) {
        node->keys[i - 1] = node->keys[i];
    }

    for (int i = index + 2; i <= node->numKeys; i++) {
        node->children[i - 1] = node->children[i];
    }

    child->numKeys += sibling->numKeys + 1;
    node->numKeys--;

    free(sibling);
}

int main() {
    Node* root = createNode();

    int choice, key;

    while (1) {
        printf("1. Inserir chave\n");
        printf("2. Remover chave\n");
        printf("3. Busca em ordem\n");
        printf("4. Busca pré-ordem\n");
        printf("5. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Digite a chave a ser inserida: ");
                scanf("%d", &key);
                insert(&root, key);
                break;
            case 2:
                printf("Digite a chave a ser removida: ");
                scanf("%d", &key);
                removeFromTree(&root, key);
                break;
            case 3:
                printf("Busca em ordem: ");
                inorderTraversal(root);
                printf("\n");
                break;
            case 4:
                printf("Busca pré-ordem: ");
                preorderTraversal(root);
                printf("\n");
                break;
            case 5:
                exit(0);
            default:
                printf("Opção inválida.\n");
        }
    }

    return 0;
}
