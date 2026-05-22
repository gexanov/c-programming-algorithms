#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char data[1 << 16];
    size_t idx;
    size_t size;
} FastScanner;

static FastScanner fs;

static int next_char(void)
{
    if (fs.idx >= fs.size)
    {
        fs.size = fread(fs.data, 1, sizeof(fs.data), stdin);
        fs.idx = 0;
        if (fs.size == 0)
        {
            return EOF;
        }
    }
    return (unsigned char)fs.data[fs.idx++];
}

static int read_int(int *out)
{
    int c;
    int sign = 1;
    int value = 0;

    do
    {
        c = next_char();
        if (c == EOF)
        {
            return 0;
        }
    } while (c <= ' ');

    if (c == '-')
    {
        sign = -1;
        c = next_char();
    }

    while (c > ' ')
    {
        value = value * 10 + (c - '0');
        c = next_char();
    }

    *out = value * sign;
    return 1;
}

int main(void)
{
    int n, m, k;
    if (!read_int(&n) || !read_int(&m) || !read_int(&k))
    {
        return 0;
    }

    int *friends = (int *)malloc(k * sizeof(int));
    for (int i = 0; i < k; ++i)
    {
        read_int(&friends[i]);
    }

    int *from = (int *)malloc(m * sizeof(int));
    int *to = (int *)malloc(m * sizeof(int));
    int *weight = (int *)malloc(m * sizeof(int));

    for (int i = 0; i < m; ++i)
    {
        read_int(&from[i]);
        read_int(&to[i]);
        read_int(&weight[i]);
    }

    const long long INF = 4000000000000000000LL;
    long long *dist = (long long *)malloc((n + 1) * sizeof(long long));
    int *parent = (int *)calloc(n + 1, sizeof(int));

    for (int i = 1; i <= n; ++i)
    {
        dist[i] = INF;
    }
    dist[1] = 0;

    for (int iter = 1; iter <= n - 1; ++iter)
    {
        int changed = 0;
        for (int e = 0; e < m; ++e)
        {
            int u = from[e];
            int v = to[e];
            if (dist[u] == INF)
            {
                continue;
            }
            long long candidate = dist[u] + (long long)weight[e];
            if (candidate < dist[v])
            {
                dist[v] = candidate;
                parent[v] = u;
                changed = 1;
            }
        }
        if (!changed)
        {
            break;
        }
    }

    int *path = (int *)malloc((n + 1) * sizeof(int));
    for (int i = 0; i < k; ++i)
    {
        int target = friends[i];
        int len = 0;
        for (int cur = target; cur != 0; cur = parent[cur])
        {
            path[len++] = cur;
        }

        printf("%lld %d", dist[target], len);
        for (int j = len - 1; j >= 0; --j)
        {
            printf(" %d", path[j]);
        }
        putchar('\n');
    }

    free(friends);
    free(from);
    free(to);
    free(weight);
    free(dist);
    free(parent);
    free(path);
    return 0;
}
