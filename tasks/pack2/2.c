#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
void gauss_solve(int N, double **mat, double *x) {
    // Прямой ход
    for (int k = 0; k < N; k++) {
        // выбор максимального чтобы точность выше иначе елси мелкий далб умрет
        int max_row = k;
        for (int i = k + 1; i < N; i++) {
            if (fabs(mat[i][k]) > fabs(mat[max_row][k])) max_row = i;
        }

        
        double *temp_ptr = mat[k];
        mat[k] = mat[max_row];
        mat[max_row] = temp_ptr;

        for (int i = k + 1; i < N; i++) {
            double factor = mat[i][k] / mat[k][k];
            for (int j = k; j <= N; j++) {
                mat[i][j] -= factor * mat[k][j];
            }
        }
    }

    // Обратный ход когда подставление и у нас в каждой строчке только 1 неизвестный
    for (int i = N - 1; i >= 0; i--) {
        double sum = 0;
        for (int j = i + 1; j < N; j++) {
            sum += mat[i][j] * x[j];
        }
        x[i] = (mat[i][N] - sum) / mat[i][i];
    }
}
void seidel_solve(int N, double **mat, double *x) 
{
    int max_iterations = 10000;
    double epsilon = 0.0001;

    // все икс пока 0
    for (int i = 0; i < N; i++) x[i] = 0;

    for (int iter = 0; iter < max_iterations; iter++) 
    {
        double max_diff = 0;

        for (int i = 0; i < N; i++) {
            double old_xi = x[i]; // для проверки ошибки
            double sum = 0;

            for (int j = 0; j < N; j++) 
            {
                if (i != j) { // пропускаем тот элемент который хотим найти
                    sum += mat[i][j] * x[j]; // сама сумма
                }
            }
            
            
            x[i] = (mat[i][N] - sum) / mat[i][i];

            // разница для выхода
            double diff = fabs(x[i] - old_xi);
            if (diff > max_diff) max_diff = diff;
        }

        if (max_diff < epsilon) break; 
    }
}
//гауса хуже так как мы храним все эти строки а в итеративном нет
int main() 
{
    int N;
    scanf("%d", &N); 
    double **mat = (double **)malloc(N * sizeof(double *));
    for (int i = 0; i < N; i++) {
        mat[i] = (double *)malloc((N + 1) * sizeof(double));
        for (int j = 0; j <= N; j++) {
            scanf("%lf", &mat[i][j]); 
        }
    }

    double *x = malloc(sizeof(sizeof(double) * N));
    if (N < 50)
    {
        gauss_solve(N, mat, x);
    } else
    {
        seidel_solve(N, mat, x);
    }
    for (int i = 0; i < N; i++)
    {
        printf("%lf\n", x[i]);
    }
    for (int i = 0; i < N; i++)
    {
        free(mat[i]);
    }
    free(mat);
    free(x);
    return 0;
}