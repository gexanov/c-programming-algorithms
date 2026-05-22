typedef struct Factors
{
    int k;
    int primes[32];
    int powers[32];
} Factors;

int power(int *X, int p)
{
    int cnt = 0;
    while(*X % p == 0)
    {
        cnt++;
        *X /= p;
    }
    return cnt;
}
void Factorize(int X, Factors *res)
{
    res->k = 0;
    int cnt = power(&X, 2);
    if (cnt > 0)
    {
        res->primes[res->k] = 2;
        res->powers[res->k] = cnt;
        res->k++;
    }
    for (int p = 3; p*p <= X; p+=2)
    {
        cnt = power(&X, p);
        if (cnt > 0)
        {
            res->primes[res->k] = p;
            res->powers[res->k] = cnt;
            res->k++;
        }
    }
    if (X > 1)
    {
        res->primes[res->k] = X;
        res->powers[res->k] = 1;
        res->k++;
    }
}