#include <stdio.h>
#include <stdlib.h>

int m, n;
char **matrix;
int used_col[12];
int used_diag1[25];
int used_diag2[25];
int pos[12];

int dfs(int row)
{
    if (row == m)
    {
        return 1;
    }
    for (int col = 0; col < n; col++)
    {
        if (matrix[row][col] == '?' && used_col[col] == 0 && used_diag1[row - col + (n - 1)] == 0 && used_diag2[row + col] == 0)
        {
            pos[row] = col;
            used_col[col] = 1;
            used_diag1[row - col + (n - 1)] = 1;
            used_diag2[row + col] = 1;
            if (dfs(row+1) == 1)
            {
                return 1;
            } 
            else 
            {
                used_col[col] = 0;
                used_diag1[row - col + (n - 1)] = 0;
                used_diag2[row + col] = 0;
                pos[row] = -1; 
            }
        } 
    }
    return 0;
}


int main()
{
    scanf("%d %d", &m, &n);
    matrix = (char **)malloc(m * sizeof(char *));
    for (int i = 0; i < m; i++)
    {
        matrix[i] = (char *)malloc(n * sizeof(char)+1);
        scanf("%s", matrix[i]);
    }
    for (int i = 0; i < n+1; i++)
    {
        used_col[i] = 0;
    }
    for (int i = 0; i < m+n+1; i++)
    {
        used_diag1[i] = 0;
        used_diag2[i] = 0;
    }
    for (int i = 0; i < m; i++)
    {
        pos[i] = -1;
    }
    int row = 0;
    if (dfs(row))
    {
        printf("YES\n");
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (pos[i] == j)
                {
                    printf("X");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }
    } 
    else
    {
        printf("NO\n");
    }
    // Don't forget to free the allocated memory
    for (int i = 0; i < m; i++)
    {
        free(matrix[i]);
    }
    free(matrix);
    return 0;

}