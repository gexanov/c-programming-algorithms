#include <stdio.h>

int N;
char arr[1000][1002];
int used[1000][1000];

void dfs(int x, int y) {
    used[x][y] = 1;
    if (x > 0 && arr[x - 1][y] == ' ' && !used[x - 1][y]) {
        dfs(x - 1, y);
    }
    if (x < N - 1 && arr[x + 1][y] == ' ' && !used[x + 1][y]) {
        dfs(x + 1, y);
    }
    if (y > 0 && arr[x][y - 1] == ' ' && !used[x][y - 1]) {
        dfs(x, y - 1);
    }
    if (y < N - 1 && arr[x][y + 1] == ' ' && !used[x][y + 1]) {
        dfs(x, y + 1);
    }
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    scanf("%d", &N);
    getchar();
    int start;
    for (int i = 0; i < N; i++)
    {
        fgets(arr[i], N + , stdin);
        if (arr[0][i] == ' ')
        {
            start = i;
        }
    }
    int unreached = 0;
    dfs(0, start);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (arr[i][j] == ' ' && !used[i][j]) {
                dfs(i, j);
                unreached++;
            }
        }
    }
    printf("%d\n", unreached);
    return 0;
}