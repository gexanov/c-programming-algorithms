#include <stdio.h>

int main() {
    int N;
    scanf("%d", &N);
    char graph[501][501];
    for(int i = 0; i < N; i++) {
        scanf("%s", graph[i]);
    }
    // Algorithm Warshall
    for(int k = 0; k < N; k++) {
        for(int i = 0; i < N; i++) {
            graph[i][i] = '1';
            for(int j = 0; j < N; j++) {
                if(graph[i][k] == '1' && graph[k][j] == '1') {
                    graph[i][j] = '1';
                }
            }
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf("%c", graph[i][j]);
        }
        printf("\n");
    }
    return 0;
}