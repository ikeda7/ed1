#include <stdio.h>
#include <stdlib.h>

#define t 2

typedef struct Node {
    int n;
    int keys[2 * t - 1];
    struct Node *child[2 * t];
    int leaf;
} Node;

Node *createNode() {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->n = 0;
    newNode->leaf = 1;
    return newNode;
}

void splitChild(Node *x, int i) {
    Node *z = createNode();
    Node *y = x->child[i];
    z->leaf = y->leaf;
    z->n = t - 1;

    for (int j = 0; j < t - 1; j++)
        z->keys[j] = y->keys[j + t];

    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->child[j] = y->child[j + t];
    }

    y->n = t - 1;

    for (int j = x->n; j > i; j--)
        x->child[j + 1] = x->child[j];

    x->child[i + 1] = z;

    for (int j = x->n - 1; j >= i; j--)
        x->keys[j + 1] = x->keys[j];

    x->keys[i] = y->keys[t - 1];
    x->n++;
}

void insertNonFull(Node *x, int k) {
    int i = x->n - 1;

    if (x->leaf) {
        while (i >= 0 && k < x->keys[i]) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }

        x->keys[i + 1] = k;
        x->n++;
    } else {
        while (i >= 0 && k < x->keys[i])
            i--;

        i++;

        if (x->child[i]->n == 2 * t - 1) {
            splitChild(x, i);

            if (k > x->keys[i])
                i++;
        }

        insertNonFull(x->child[i], k);
    }
}


Node *insert(Node *root, int k) {
    if (root->n == 2 * t - 1) {
        Node *s = createNode();
        s->child[0] = root;
        splitChild(s, 0);
        insertNonFull(s, k);
        return s;
    } else {
        insertNonFull(root, k);
        return root;
    }
}

// Função para imprimir a árvore em ordem
void inorderTraversal(Node *x) {
    if (x != NULL) {
        int i;
        for (i = 0; i < x->n; i++) {
            inorderTraversal(x->child[i]);
            printf("%d ", x->keys[i]);
        }
        inorderTraversal(x->child[i]);
    }
}

int main() {
    Node *root = createNode();

    int keys[] = {3, 7, 1, 5, 4, 2, 6};
    int numKeys = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < numKeys; i++)
        root = insert(root, keys[i]);

    printf("B-tree em ordem: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}
