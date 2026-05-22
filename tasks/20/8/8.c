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

static int read_long_long(long long *out)
{
    int c;
    int sign = 1;
    long long value = 0;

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
        value = value * 10 + (long long)(c - '0');
        c = next_char();
    }

    *out = value * sign;
    return 1;
}

static long long clamp_add(long long a, long long b)
{
    const long long LIMIT = 4000000000000000000LL;
    if (b > 0 && a > LIMIT - b)
    {
        return LIMIT;
    }
    if (b < 0 && a < -LIMIT - b)
    {
        return -LIMIT;
    }
    return a + b;
}

int main(void)
{
    int n, m, s;
    if (!read_int(&n) || !read_int(&m) || !read_int(&s))
    {
        return 0;
    }

    int *from = (int *)malloc(m * sizeof(int));
    int *to = (int *)malloc(m * sizeof(int));
    long long *weight = (long long *)malloc(m * sizeof(long long));

    int *head = (int *)malloc((n + 1) * sizeof(int));
    int *next = (int *)malloc(m * sizeof(int));
    for (int i = 0; i <= n; ++i)
    {
        head[i] = -1;
    }

    for (int i = 0; i < m; ++i)
    {
        read_int(&from[i]);
        read_int(&to[i]);
        read_long_long(&weight[i]);

        next[i] = head[from[i]];
        head[from[i]] = i;
    }

    const long long INF = 4000000000000000000LL;
    long long *dist = (long long *)malloc((n + 1) * sizeof(long long));
    for (int i = 1; i <= n; ++i)
    {
        dist[i] = INF;
    }
    dist[s] = 0;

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
            long long candidate = clamp_add(dist[u], weight[e]);
            if (candidate < dist[v])
            {
                dist[v] = candidate;
                changed = 1;
            }
        }
        if (!changed)
        {
            break;
        }
    }

    char *bad = (char *)calloc(n + 1, sizeof(char));
    int *queue = (int *)malloc(n * sizeof(int));
    int qh = 0;
    int qt = 0;

    for (int e = 0; e < m; ++e)
    {
        int u = from[e];
        int v = to[e];
        if (dist[u] == INF)
        {
            continue;
        }
        long long candidate = clamp_add(dist[u], weight[e]);
        if (candidate < dist[v] && !bad[v])
        {
            bad[v] = 1;
            queue[qt++] = v;
        }
    }

    while (qh < qt)
    {
        int u = queue[qh++];
        for (int e = head[u]; e != -1; e = next[e])
        {
            int v = to[e];
            if (!bad[v])
            {
                bad[v] = 1;
                queue[qt++] = v;
            }
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        if (dist[i] == INF)
        {
            puts("*");
        }
        else if (bad[i])
        {
            puts("-");
        }
        else
        {
            printf("%lld\n", dist[i]);
        }
    }

    free(from);
    free(to);
    free(weight);
    free(head);
    free(next);
    free(dist);
    free(bad);
    free(queue);
    return 0;
}
