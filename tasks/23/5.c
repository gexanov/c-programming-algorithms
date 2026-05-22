#include <stdio.h>
#include <stdlib.h>
int m;
int V;
int adj[10][10];
int color[10];

int isPaint(int u, int c)
{
    for (int v = 0; v < V; v++)
    {
        if (adj[u][v] == 1 && color[v] == c) return 0;
    }
    return 1;
}
int paint(int u)
{   
    if(u == V) return 1;
    for (int c = 1;c < m+1; c++)
    {
        if (isPaint(u, c))
        {
            color[u] = c;
            if (paint(u+1))
            {
                return 1;
            } 
            else
            {
                color[u] = 0;
            }
        }
    }
    return 0;
}


int main()
{
    scanf("%d", &m);
    scanf("%d", &V);
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            adj[i][j] = 0;
        }
    }
    int u, v;
    while (scanf("%d %d", &u, &v) == 2)
    {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
    
    for (int i = 0; i < V; i++)
    {
        color[i] = 0;
    }
    if (paint(0)) 
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    return 0;
}