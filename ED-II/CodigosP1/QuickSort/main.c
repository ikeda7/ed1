#include <stdio.h>
#include <stdlib.h>
#define MAX 100000

void quick_sort(int *a, int left, int right) {
    int i, j, x, y;

    i = left;
    j = right;
    x = a[(left + right) / 2];

    while (i <= j) {
        while (a[i] < x && i < right) {
            i++;
        }
        while (a[j] > x && j >= left) { // Correção aqui
            j--;
        }
        if (i <= j) {
            y = a[i];
            a[i] = a[j];
            a[j] = y;
            i++;
            j--;
        }
    }

    if (j > left) {
        quick_sort(a, left, j);
    }
    if (i < right) {
        quick_sort(a, i, right);
    }
}

int main() {
    int vet[MAX];
    for (int i = 0; i < MAX; i++) {
        vet[i] = rand() % 100000;
    }
    quick_sort(vet, 0, MAX - 1); // Correção aqui
    for (int i = 0; i < MAX; i++) {
        printf("%d ", vet[i]);
    }
    return 0;
}
