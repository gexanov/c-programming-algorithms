#include "integerset.h"
#include <stdlib.h>

struct IntegerSet {
    int size;
    int *data;
};

static int cmp(const void *a, const void *b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

IntegerSet *CreateSet(const int *arr, int size) {
    if (size < 0) return 0;

    IntegerSet *s = malloc(sizeof(IntegerSet));
    if (!s) return 0;

    s->size = size;

    if (size == 0) {
        s->data = 0;
        return s;
    }

    if (!arr) {
        free(s);
        return 0;
    }

    s->data = malloc(sizeof(int) * size);
    if (!s->data) {
        free(s);
        return 0;
    }

    for (int i = 0; i < size; i++)
        s->data[i] = arr[i];

    qsort(s->data, size, sizeof(int), cmp);

    // проверка дубликатов
    for (int i = 1; i < size; i++) {
        if (s->data[i] == s->data[i-1]) {
            free(s->data);
            free(s);
            return 0;
        }
    }

    return s;
}

int IsInSet(const IntegerSet *set, int value) {
    if (!set || set->size == 0)
        return 0;

    int l = 0;
    int r = set->size - 1;

    while (l <= r) {
        int m = (l + r) / 2;
        if (set->data[m] == value)
            return 1;
        if (set->data[m] < value)
            l = m + 1;
        else
            r = m - 1;
    }

    return 0;
}