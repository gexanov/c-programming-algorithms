#include <stdio.h>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int M, N;
    scanf("%d %d", &M, &N);
    int dist[M + 1];
    int head[M + 1];
    for (int i = 1; i <= M; i++) 
    {
        head[i] = -1;
    }
    int to[N];
    int next[N];
    for (int i = 1; i <= M; i++) 
    {
        dist[i] = -1;
    }
    dist[1] = 0;
    int e = 0;
    for (int i = 0; i< N; i++)
    {
        int u, v;
        scanf("%d %d", &u, &v);
        to[e] = v;
        next[e] = head[u];
        head[u] = e;
        e++;
    }
    int q[M + 1];
    int l = 0, r = 0;
    q[r] = 1;
    r++;
    

    while (l < r)
    {
        int v = q[l];
        l++;
        for (int i = head[v]; i != -1; i = next[i])
        {
            int u = to[i];
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q[r] = u;
                r++;
            }
        }
    }
    for (int i = 1; i <= M; i++)
    {
        printf("%d\n", dist[i]);
    }
    
    return 0;

}