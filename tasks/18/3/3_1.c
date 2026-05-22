#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 500005

char s[MAXN];

int cmp(const void *a, const void *b) {
    int i = *(const int *)a;
    int j = *(const int *)b;
    return strcmp(s + i, s + j);
}

int main() {
    scanf("%s", s);
    int n = (int)strlen(s);

    int *p = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        p[i] = i;
    }

    qsort(p, n, sizeof(int), cmp);

    for (int i = 0; i < n; i++) {
        if (i) printf(" ");
        printf("%d", p[i]);
    }
    printf("\n");

    free(p);
    return 0;
}