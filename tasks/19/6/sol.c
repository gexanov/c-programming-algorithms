#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 5005
#define MAXM 100005

int N, M;
int indegree[MAXN];
int adj[MAXM][2]; 
int adj_size[MAXN];
int adj_list[MAXN][MAXN]; 


int heap[MAXN];
int heap_size = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heapify_up(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index] < heap[parent]) {
            swap(&heap[index], &heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void heapify_down(int index) {
    int size = heap_size;
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < size && heap[left] < heap[smallest]) smallest = left;
        if (right < size && heap[right] < heap[smallest]) smallest = right;
        if (smallest != index) {
            swap(&heap[index], &heap[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

void insert(int val)
{
    heap[heap_size] = val;
    heapify_up(heap_size);
    heap_size++;
}

int extract_min()
{
    if (heap_size == 0) return -1;
    int min_val = heap[0];
    heap[0] = heap[heap_size - 1];
    heap_size--;
    heapify_down(0);
    return min_val;
}

void init() {
    memset(indegree, 0, sizeof(indegree));
    memset(adj_size, 0, sizeof(adj_size));
    heap_size = 0;
}

int main() {
    scanf("%d %d", &N, &M);
    init();
    for(int i = 0; i < M; i++) {
        int b, a;
        scanf("%d %d", &b, &a);
        adj[i][0] = b;
        adj[i][1] = a;
        indegree[a]++;
        adj_list[b][adj_size[b]++] = a;
    }
    
    for(int i = 1; i <= N; i++) {
        if(indegree[i] == 0) {
            insert(i);
        }
    }
    int order[MAXN];
    int order_size = 0;
    while(heap_size > 0) {
        int u = extract_min();
        order[order_size++] = u;
        for(int j = 0; j < adj_size[u]; j++) {
            int v = adj_list[u][j];
            indegree[v]--;
            if(indegree[v] == 0) {
                insert(v);
            }
        }
    }
    if(order_size != N) {
        printf("bad course\n");
    } else {
        for(int i = 0; i < N; i++) {
            printf("%d ", order[i]);
        }
        printf("\n");
    }
    return 0;
}
