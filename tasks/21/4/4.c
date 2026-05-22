#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define TYAP 3005
#define LYAP 600005
#define KRYA 610005
#define BES 4000000000000000000LL

typedef long long ll;

typedef struct
{
    int tyap;
    int lyap;
    int bum;
} tuta;

void lyalya(int ty, ll lp);
void vstav(int a, int b, int c);
void dyd(int s);
void shmyak(int a, int b);
int plop(void);

tuta rebro[LYAP];
int gol[TYAP];
int n, m, k, epta;
ll dal[TYAP];
int kto[TYAP];
int stak[TYAP];
ll kupa1[KRYA];
int kupa2[KRYA];
int z1[25];
int z2[25];
int raz;

int main(void)
{
    int i;
    scanf("%d %d %d", &n, &m, &k);

    for (i = 1; i <= n; i++)
    {
        gol[i] = -1;
    }

    for (i = 0; i < k; i++)
    {
        scanf("%d %d", &z1[i], &z2[i]);
    }

    for (i = 0; i < m; i++)
    {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        vstav(a, b, c);
        vstav(b, a, c);
    }

    for (i = 0; i < k; i++)
    {
        int s, t, j, p, x;
        s = z1[i];
        t = z2[i];
        dyd(s);

        if (dal[t] == BES)
        {
            printf("NO\n");
            continue;
        }

        p = 0;
        x = t;
        while (x != -1)
        {
            stak[p++] = x;
            x = kto[x];
        }

        printf("YES %lld %d", dal[t], p);
        for (j = p - 1; j >= 0; j--)
        {
            printf(" %d", stak[j]);
        }
        printf("\n");
    }

    return 0;
}

void shmyak(int a, int b)
{
    ll z1;
    int z2;

    z1 = kupa1[a];
    kupa1[a] = kupa1[b];
    kupa1[b] = z1;

    z2 = kupa2[a];
    kupa2[a] = kupa2[b];
    kupa2[b] = z2;
}

void lyalya(int ty, ll lp)
{
    int x;

    raz++;
    kupa1[raz] = lp;
    kupa2[raz] = ty;
    x = raz;

    while (x > 1 && kupa1[x] < kupa1[x / 2])
    {
        shmyak(x, x / 2);
        x /= 2;
    }
}

int plop(void)
{
    int x, l, r, best;

    kupa1[1] = kupa1[raz];
    kupa2[1] = kupa2[raz];
    raz--;
    x = 1;

    while (1)
    {
        l = x * 2;
        r = l + 1;
        best = x;

        if (l <= raz && kupa1[l] < kupa1[best])
        {
            best = l;
        }
        if (r <= raz && kupa1[r] < kupa1[best])
        {
            best = r;
        }
        if (best == x)
        {
            break;
        }

        shmyak(x, best);
        x = best;
    }

    return 0;
}

void dyd(int s)
{
    int i;

    for (i = 1; i <= n; i++)
    {
        dal[i] = BES;
        kto[i] = -1;
    }

    raz = 0;
    dal[s] = 0;
    lyalya(s, 0);

    while (raz > 0)
    {
        int v;
        ll d;
        int q;

        v = kupa2[1];
        d = kupa1[1];
        plop();

        if (d != dal[v])
        {
            continue;
        }

        q = gol[v];
        while (q != -1)
        {
            int to, w;
            ll nd;

            to = rebro[q].tyap;
            w = rebro[q].lyap;
            nd = d + w;

            if (nd < dal[to])
            {
                dal[to] = nd;
                kto[to] = v;
                lyalya(to, nd);
            }

            q = rebro[q].bum;
        }
    }
}

void vstav(int a, int b, int c)
{
    rebro[epta].tyap = b;
    rebro[epta].lyap = c;
    rebro[epta].bum = gol[a];
    gol[a] = epta;
    epta++;
}
