#include <stdio.h>
#include <stdlib.h>

long long power(long long x, long long y, long long MOD) 
{
    long long res = 1;
    x %= MOD;
    while (y > 0) 
    {
        if (y % 2 == 1) res = (res * x) % MOD;
        x = (x * x) % MOD;
        y /= 2;
    }
    return res;
}

void gauss_solve(int n, int k, long long **mat, long long *x, long long P) 
{
    int r = 0;
    for (int col = 0; col < n && r < k; col++) 
    {
        int max_row = r;
        for (int i = r + 1; i < k; i++) 
        {
            if (mat[i][col] > mat[max_row][col]) max_row = i;
        }

        if (mat[max_row][col] == 0) continue;

        long long *temp_ptr = mat[r];
        mat[r] = mat[max_row];
        mat[max_row] = temp_ptr;

        long long inv = power(mat[r][col], P - 2, P);
        for (int i = r + 1; i < k; i++) 
        {
            long long factor = (mat[i][col] * inv) % P;
            for (int j = col; j <= n; j++) 
            {
                mat[i][j] = (mat[i][j] - (factor * mat[r][j]) % P + P) % P;
            }
        }
        r++;
    }

    for (int i = 0; i < k; i++) 
    {
        int all_zeros = 1;
        for (int j = 0; j < n; j++) 
        {
            if (mat[i][j] != 0) 
            {
                all_zeros = 0;
                break;
            }
        }
        if (all_zeros && mat[i][n] != 0) 
        {
            printf("0\n");
            return;
        }
    }

    if (r < n) 
    {
        printf("%lld\n", power(P, n - r, 1000000007));
    } 
    else 
    {
        for (int i = n - 1; i >= 0; i--) 
        {
            long long sum = 0;
            for (int j = i + 1; j < n; j++) 
            {
                sum = (sum + mat[i][j] * x[j]) % P;
            }
            long long inv = power(mat[i][i], P - 2, P);
            x[i] = ((mat[i][n] - sum + P) % P * inv) % P;
        }
        printf("%lld\n", 1);
        for (int i = 0; i < n; i++) 
        {
            printf("%lld\n", x[i]);
        }
    }
}

int main() 
{
    int n, k;
    long long P;
    if (scanf("%d %d %lld", &n, &k, &P) != 3) return 0;

    long long **mat = malloc(k * sizeof(long long *));
    for (int i = 0; i < k; i++) 
    {
        mat[i] = malloc((n + 1) * sizeof(long long));
        for (int j = 0; j <= n; j++) 
        {
            scanf("%lld", &mat[i][j]);
            mat[i][j] %= P;
        }
    }

    long long *x = calloc(n, sizeof(long long));
    
    gauss_solve(n, k, mat, x, P);

    return 0;
}