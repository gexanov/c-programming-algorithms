#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int size;
    int cap;
} IntVec;

void iv_init(IntVec *v, int cap) {
    v->size = 0;
    v->cap = cap;
    v->data = (int*)malloc(sizeof(int)*cap);
}
void iv_push(IntVec *v, int x) {
    if (v->size == v->cap) {
        v->cap = v->cap ? v->cap*2 : 4;
        v->data = (int*)realloc(v->data, sizeof(int)*v->cap);
    }
    v->data[v->size++] = x;
}
void iv_free(IntVec *v) {
    free(v->data);
    v->data = NULL;
    v->size = v->cap = 0;
}

int *heap;
int heap_sz;

void insert(int val)
{
    int i = heap_sz++;
    heap[i] = val;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (heap[p] <= heap[i]) break;
        int t = heap[p]; heap[p] = heap[i]; heap[i] = t;
        i = p;
    }
}

int extract_min()
{
    int r = heap[0];
    heap[0] = heap[--heap_sz];
    int i = 0;
    while (1) {
        int l = 2*i + 1;
        int rch = 2*i + 2;
        if (l >= heap_sz) break;
        int mn = l;
        if (rch < heap_sz && heap[rch] < heap[l]) mn = rch;
        if (heap[mn] >= heap[i]) break;
        int t = heap[i]; heap[i] = heap[mn]; heap[mn] = t;
        i = mn;
    }
    return r;
}

int main(void) {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    IntVec *adj = (IntVec*)malloc(sizeof(IntVec)*(N+1));
    for (int i = 1; i <= N; i++) iv_init(&adj[i], 2);

    int *indeg = (int*)calloc(N+1, sizeof(int));

    for (int i = 0; i < M; i++) {
        int b, a;
        scanf("%d %d", &b, &a);
        iv_push(&adj[b], a);
        indeg[a]++;
    }

    heap = (int*)malloc(sizeof(int)*(N+5));
    heap_sz = 0;

    for (int i = 1; i <= N; i++) {
        if (indeg[i] == 0) insert(i);
    }

    int *order = (int*)malloc(sizeof(int)*(N+5));
    int out_sz = 0;

    while (heap_sz > 0) {
        int u = extract_min();
        order[out_sz++] = u;
        IntVec *v = &adj[u];
        for (int j = 0; j < v->size; j++) {
            int w = v->data[j];
            indeg[w]--;
            if (indeg[w] == 0) insert(w);
        }
    }

    if (out_sz != N) {
        printf("bad course\n");
    } else {
        for (int i = 0; i < N; i++) {
            printf("%d", order[i]);
            if (i + 1 < N) putchar(' ');
        }
        putchar('\n');
    }

    for (int i = 1; i <= N; i++) iv_free(&adj[i]);
    free(adj);
    free(indeg);
    free(order);
    free(heap);
    return 0;
}
