// вычислить вектор (alpha*A*X + beta*Y) длины m, и записать его в Y
// A --- матрица размера m на n, X --- вектор длины n, Y --- вектор длины m
void dgemv(
    int m, int n,
    double alpha, const double *A, const double *X,
    double beta, double *Y) {
    
    // Y = alpha * A * X + beta * Y
    for (int i = 0; i < m; i++) {
        double sum = 0.0;
        // произведение i-й строки матрицы A на вектор X
        for (int j = 0; j < n; j++) {
            sum += A[i * n + j] * X[j];
        }
        //результат в Y[i]
        Y[i] = alpha * sum + beta * Y[i];
    }
}

// вычислить матрицу (alpha*X*Yt + A) и записать её в A
// A --- матрица размера m на n, X --- вектор длины m, Y --- вектор длины n
void dger(
    int m, int n,
    double alpha, const double *X, const double *Y,
    double *A) {
    
    // A = alpha * X * Y^T + A
    // X * Y^T дает матрицу размера m на n, где элемент [i,j] = X[i] * Y[j]
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            A[i * n + j] += alpha * X[i] * Y[j];
        }
    }
}
