#include "sol.h"
#include <stdlib.h>
#include <stdio.h>
static Edge** adj;
static int* sizes;
static int N;

void init() {
    N = getVerticesCount();
    int M = 0;
    Edge* edges = NULL;
    Edge e;
    while (readEdge(&e)) {
        edges = (Edge*) realloc(edges, (M + 1) * sizeof(Edge));
        edges[M] = e;
        M++;
    }
    sizes = (int*) calloc(N, sizeof(int));
    for (int i = 0; i < M; i++) {
        int u = edges[i].from;
        int v = edges[i].to;
        sizes[u]++;
        sizes[v]++;
    }
    adj = (Edge**) malloc(N * sizeof(Edge*));
    int* current = (int*) calloc(N, sizeof(int));
    for (int i = 0; i < N; i++) {
        adj[i] = (Edge*) malloc(sizes[i] * sizeof(Edge));
    }
    for (int i = 0; i < M; i++) {
        int u = edges[i].from;
        int v = edges[i].to;
        int w = edges[i].weight;
        adj[u][current[u]++] = (Edge){u, v, w};
        adj[v][current[v]++] = (Edge){v, u, w};
    }
    free(edges);
    free(current);
}

int getEdgesCount(int iVertex) {
    return sizes[iVertex];
}

Edge getIncidentEdge(int iVertex, int iIndex) {
    return adj[iVertex][iIndex];
}
