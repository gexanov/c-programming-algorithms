#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXN 1000005
#define MAXD 100000
#define MAXF 32
#define MAXP 80000
#define SIEVE_MAX 1000000
#define HASHSIZE 262144
#define BUFSIZE 1048576

typedef long long ll;

int n;
ll a[MAXN];

ll divs[MAXD];
ll temp[MAXD];
int exact_count[MAXD];
int divisor_count[MAXD];
int div_count;

ll factor_primes[MAXF];
int powers[MAXF];
int gcd_powers[MAXF];
int factor_count;

int small_primes[MAXP];
int small_prime_count;
char composite[SIEVE_MAX + 1];

ll hash_key[HASHSIZE];
int hash_value[HASHSIZE];

char input_buffer[BUFSIZE];
int input_pos;
int input_len;

int read_char(void)
{
    if (input_pos == input_len)
    {
        input_len = (int)fread(input_buffer, 1, BUFSIZE, stdin);
        input_pos = 0;

        if (input_len == 0)
        {
            return EOF;
        }
    }

    return input_buffer[input_pos++];
}

ll read_ll(void)
{
    int c = read_char();
    ll sign = 1;
    ll x = 0;

    while (c <= ' ' && c != EOF)
    {
        c = read_char();
    }

    if (c == '-')
    {
        sign = -1;
        c = read_char();
    }

    while (c > ' ')
    {
        x = x * 10 + (c - '0');
        c = read_char();
    }

    return x * sign;
}

void build_primes(void)
{
    for (int i = 2; i <= SIEVE_MAX; i++)
    {
        if (!composite[i])
        {
            small_primes[small_prime_count++] = i;

            if ((ll)i * i <= SIEVE_MAX)
            {
                for (int j = i * i; j <= SIEVE_MAX; j += i)
                {
                    composite[j] = 1;
                }
            }
        }
    }
}

ll gcd(ll x, ll y)
{
    while (y != 0)
    {
        ll t = x % y;
        x = y;
        y = t;
    }

    return x;
}

void merge_sort(int left, int right)
{
    if (right - left <= 1)
    {
        return;
    }

    int mid = (left + right) / 2;
    merge_sort(left, mid);
    merge_sort(mid, right);

    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right)
    {
        if (divs[i] <= divs[j])
        {
            temp[k++] = divs[i++];
        }
        else
        {
            temp[k++] = divs[j++];
        }
    }

    while (i < mid)
    {
        temp[k++] = divs[i++];
    }

    while (j < right)
    {
        temp[k++] = divs[j++];
    }

    for (i = left; i < right; i++)
    {
        divs[i] = temp[i];
    }
}

unsigned int hash_pos(ll x)
{
    unsigned long long h = (unsigned long long)x;

    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;

    return (unsigned int)(h & (HASHSIZE - 1));
}

void build_hash(void)
{
    for (int i = 0; i < HASHSIZE; i++)
    {
        hash_key[i] = 0;
    }

    for (int i = 0; i < div_count; i++)
    {
        unsigned int pos = hash_pos(divs[i]);

        while (hash_key[pos] != 0)
        {
            pos = (pos + 1) & (HASHSIZE - 1);
        }

        hash_key[pos] = divs[i];
        hash_value[pos] = i;
    }
}

int find_divisor(ll x)
{
    unsigned int pos = hash_pos(x);

    while (hash_key[pos] != x)
    {
        pos = (pos + 1) & (HASHSIZE - 1);
    }

    return hash_value[pos];
}

void factorize(ll x)
{
    factor_count = 0;

    for (int i = 0;
         i < small_prime_count && (ll)small_primes[i] * small_primes[i] <= x;
         i++)
    {
        ll p = small_primes[i];

        if (x % p == 0)
        {
            factor_primes[factor_count] = p;
            powers[factor_count] = 0;

            while (x % p == 0)
            {
                x /= p;
                powers[factor_count]++;
            }

            factor_count++;
        }
    }

    if (x > 1)
    {
        factor_primes[factor_count] = x;
        powers[factor_count] = 1;
        factor_count++;
    }
}

void generate_divisors(int pos, ll value)
{
    if (pos == factor_count)
    {
        divs[div_count++] = value;
        return;
    }

    ll current = 1;

    for (int i = 0; i <= powers[pos]; i++)
    {
        generate_divisors(pos + 1, value * current);
        current *= factor_primes[pos];
    }
}

void get_divisors(ll x)
{
    factorize(x);
    div_count = 0;
    generate_divisors(0, 1);
    merge_sort(0, div_count);
    build_hash();
}

void add_gcd_divisors(int pos, ll value, int add)
{
    if (pos == factor_count)
    {
        int id = find_divisor(value);
        divisor_count[id] += add;
        return;
    }

    ll current = 1;

    for (int i = 0; i <= gcd_powers[pos]; i++)
    {
        add_gcd_divisors(pos + 1, value * current, add);
        current *= factor_primes[pos];
    }
}

void count_for_sample(ll x)
{
    get_divisors(x);

    for (int i = 0; i < div_count; i++)
    {
        exact_count[i] = 0;
        divisor_count[i] = 0;
    }

    for (int i = 0; i < n; i++)
    {
        ll g = gcd(x, a[i]);

        if (g == 1)
        {
            exact_count[0]++;
        }
        else
        {
            int id = find_divisor(g);
            exact_count[id]++;
        }
    }

    for (int i = 0; i < div_count; i++)
    {
        if (exact_count[i] == 0)
        {
            continue;
        }

        ll g = divs[i];

        for (int j = 0; j < factor_count; j++)
        {
            gcd_powers[j] = 0;

            while (g % factor_primes[j] == 0)
            {
                g /= factor_primes[j];
                gcd_powers[j]++;
            }
        }

        add_gcd_divisors(0, 1, exact_count[i]);
    }
}

int main(void)
{
    build_primes();

    n = (int)read_ll();

    for (int i = 0; i < n; i++)
    {
        a[i] = read_ll();
    }

    srand((unsigned int)time(NULL));

    int need = (n + 1) / 2;
    ll answer = 1;
    int attempts = 8;

    for (int t = 0; t < attempts; t++)
    {
        int pos = rand() % n;
        count_for_sample(a[pos]);

        for (int i = 0; i < div_count; i++)
        {
            if (divs[i] > answer && divisor_count[i] >= need)
            {
                answer = divs[i];
            }
        }
    }

    printf("%lld\n", answer);

    return 0;
}
