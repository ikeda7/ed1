#include <stdio.h>
#include <stdlib.h>

struct string {
    char elem;
    struct string* prox;
};

struct string* criarString() {
    struct string* str = (struct string*)malloc(sizeof(struct string));
    str->elem = '\0';
    str->prox = NULL;
    return str;
}

int main() {
    struct string* s = criarString();
    printf("%c\n", s->elem);
    free(s);
    return 0;
}
