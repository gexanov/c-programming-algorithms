#include <stdio.h>
#include <stdlib.h>

int main() 
{
    int M, N;
    scanf("%d %d", &M, &N);
    char maze[101][101];
    for(int i = 0; i < M; i++) 
    {
        scanf("%s", maze[i]);
    }
    int visited[101][101] = {0};
    int dist[101][101] = {0};
    int queue[10000][2];
    int front = 0, rear = 0;
    int start_i, start_j;
    for(int i = 0; i < M; i++) 
    {
        for(int j = 0; j < N; j++) 
        {
            if(maze[i][j] == 'S') 
            {
                start_i = i;
                start_j = j;
            }
        }
    }
    queue[rear][0] = start_i;
    queue[rear][1] = start_j;
    rear++;
    visited[start_i][start_j] = 1;
    dist[start_i][start_j] = 0;
    int di[] = {-1, 0, 1, 0};
    int dj[] = {0, 1, 0, -1};
    while(front < rear) 
    {
        int ci = queue[front][0];
        int cj = queue[front][1];
        front++;
        if(maze[ci][cj] == 'F') 
        {
            printf("%d\n", dist[ci][cj]);
            return 0;
        }
        for(int d = 0; d < 4; d++) 
        {
            int ni = ci + di[d];
            int nj = cj + dj[d];
            if(ni >= 0 && ni < M && nj >= 0 && nj < N && maze[ni][nj] != 'X' && !visited[ni][nj]) 
            {
                visited[ni][nj] = 1;
                dist[ni][nj] = dist[ci][cj] + 1;
                queue[rear][0] = ni;
                queue[rear][1] = nj;
                rear++;
            }
        }
    }
    printf("-1\n");
    return 0;
}