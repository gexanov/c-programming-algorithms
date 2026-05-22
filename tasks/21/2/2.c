#include <stdio.h>
#include <stdlib.h>
int A, B, M;
int g[101][101];
int mt[101];
int used[101];

int try_kuhn(int u)
{
    if (used[u]) return 0;
    used[u] = 1;
    for(int v = 1; v<=B; v++)
    {
        if (g[u][v])
        {
            if (mt[v] == -1)
            {
                mt[v] = u;
                return 1;
            }
            else
            {
                if (try_kuhn(mt[v]) == 1)
                {
                    mt[v] = u;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int main()
{
    int ans = 0;
    scanf("%d %d %d", &A, &B, &M);
    
    for (int i = 0; i < M; i++)
    {   
        int u, v;
        scanf("%d %d", &u, &v);
        g[u][v] = 1;
    }
    for (int v = 1; v <= B; v++) mt[v] = -1;
    for (int u = 1; u <= A; u++)
    {
        for (int i = 1; i <= A; i++) used[i] = 0;
        if (try_kuhn(u))
        {
            ans++;
        }
    }
    
    printf("%d\n", ans);
    for (int v = 1; v <= B; v++)
    {
        if (mt[v] != -1) printf("%d %d\n", mt[v], v);
    }
}