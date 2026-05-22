#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Используем long double для борьбы с большими степенями в матрице Вандермонда
// Это критически важно для N=100
typedef long double ld;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // Выделяем память. A - матрица Вандермонда, y - вектор значений
    ld A[105][105];
    ld y_vec[105];

    // 1. Чтение данных и построение матрицы Вандермонда
    // F(x) = c1 + c2*x + ... + cn*x^(n-1)
    for (int i = 0; i < n; i++) {
        double x_in, y_in;
        scanf("%lf %lf", &x_in, &y_in);
        y_vec[i] = (ld)y_in;
        
        ld p = 1.0;
        ld x_val = (ld)x_in;
        for (int j = 0; j < n; j++) {
            A[i][j] = p;
            p *= x_val;
        }
    }

    // 2. Формирование Нормальных уравнений: (A^T * A) * c = (A^T * y)
    // M = A^T * A (размер n x n)
    // rhs = A^T * y (размер n)
    ld M[105][105];
    ld rhs[105];

    for (int i = 0; i < n; i++) {
        // Вычисляем i-й элемент вектора правой части (rhs)
        ld sum_y = 0.0;
        for (int k = 0; k < n; k++) {
            sum_y += A[k][i] * y_vec[k];
        }
        rhs[i] = sum_y;

        // Вычисляем строку i матрицы M
        for (int j = 0; j < n; j++) {
            ld sum_a = 0.0;
            for (int k = 0; k < n; k++) {
                sum_a += A[k][i] * A[k][j];
            }
            M[i][j] = sum_a;
        }
    }

    // 3. LUP-разложение матрицы M (реализация из лекции) [cite: 296-298]
    // M - симметричная положительно определенная (почти всегда), 
    // к ней применима логика дополнения Шура.
    
    int P[105]; // Матрица перестановок
    for (int i = 0; i < n; i++) P[i] = i;

    for (int k = 0; k < n; k++) {
        // Pivoting (Выбор главного элемента)
        ld p_val = 0.0;
        int k_prime = k;
        for (int i = k; i < n; i++) {
            if (fabsl(M[i][k]) > p_val) {
                p_val = fabsl(M[i][k]);
                k_prime = i;
            }
        }

        // Если матрица вырождена (даже A^T*A), то это фатально, 
        // но в рамках задачи просто продолжаем (или можно выдать 0)
        if (p_val < 1e-30) continue; 

        // Обмен строк в матрице перестановки
        int tmp_p = P[k]; P[k] = P[k_prime]; P[k_prime] = tmp_p;

        // Обмен строк в матрице M
        for (int i = 0; i < n; i++) {
            ld temp = M[k][i];
            M[k][i] = M[k_prime][i];
            M[k_prime][i] = temp;
        }

        // Вычисление дополнения Шура [cite: 268-273]
        for (int i = k + 1; i < n; i++) {
            M[i][k] = M[i][k] / M[k][k]; // Элементы L
            for (int j = k + 1; j < n; j++) {
                M[i][j] = M[i][j] - M[i][k] * M[k][j]; // Обновление U
            }
        }
    }

    // 4. Решение системы Mc = rhs
  // Прямая подстановка (Forward substitution) Ly = Pb [cite: 256-257]
    ld z[105];
    for (int i = 0; i < n; i++) {
        ld sum = 0;
        for (int j = 0; j < i; j++) {
            sum += M[i][j] * z[j];
        }
        // Применяем перестановку P к вектору rhs
        z[i] = rhs[P[i]] - sum;
    }

    ld c[105];
    for (int i = n - 1; i >= 0; i--) {
        ld sum = 0;
        for (int j = i + 1; j < n; j++) {
            sum += M[i][j] * c[j];
        }
        if (fabsl(M[i][i]) < 1e-30) c[i] = 0;
        else c[i] = (z[i] - sum) / M[i][i];
    }

    // 5. Вывод результата
    for (int i = 0; i < n; i++) {
        // Очистка от "минус нуля"
        if (fabsl(c[i]) < 1e-9) c[i] = 0.0;
        printf("%.10f%s", (double)c[i], (i == n - 1 ? "" : " "));
    }
    printf("\n");

    return 0;
}