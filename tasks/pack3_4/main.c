#include <stdio.h>

// структура должна совпадать с factorize.c
typedef struct Factors
{
    int k;
    int primes[32];
    int powers[32];
} Factors;

// прототип функции из factorize.c
void Factorize(int X, Factors *res);

int main(void)
{
    int M;
    if (scanf("%d", &M) != 1) return 0;

    for (int i = 0; i < M; i++) {
        int X;
        scanf("%d", &X);

        Factors f;
        Factorize(X, &f);

        // вывод в формате примера
        printf("%d = ", X);
        if (f.k == 0) {
            printf("1\n");
        } else {
            for (int j = 0; j < f.k; j++) {
                if (j > 0) printf(" * ");
                printf("%d^%d", f.primes[j], f.powers[j]);
            }
            printf("\n");
        }
    }

    return 0;
}