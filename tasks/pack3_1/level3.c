// вычислить матрицу (alpha*A*B + beta*C) и записать её в C
// A --- матрица размера m на k, B --- матрица размера k на n,
// C --- матрица размера m на n
void dgemm(
    int m, int n, int k,
    double alpha, const double *A, const double *B,
    double beta, double *C) {
    
    // C = alpha * A * B + beta * C
    // A[m x k] * B[k x n] = C[m x n]
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            // произведение i-й строки A на j-й столбец B
            for (int p = 0; p < k; p++) {
                sum += A[i * k + p] * B[p * n + j];
            }
            // результат в C[i][j]
            C[i * n + j] = alpha * sum + beta * C[i * n + j];
        }
    }
}
