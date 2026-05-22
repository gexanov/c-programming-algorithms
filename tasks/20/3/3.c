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

static long long dist[305][305];
static int next_vertex[305][305];

int main(void)
{
    int n, m, p, k;
    if (!read_int(&n) || !read_int(&m) || !read_int(&p) || !read_int(&k))
    {
        return 0;
    }

    const long long INF = 4000000000000000000LL;

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            dist[i][j] = (i == j) ? 0 : INF;
            next_vertex[i][j] = (i == j) ? i : 0;
        }
    }

    for (int i = 0; i < m; ++i)
    {
        int u, v, w;
        read_int(&u);
        read_int(&v);
        read_int(&w);
        if ((long long)w < dist[u][v])
        {
            dist[u][v] = w;
            dist[v][u] = w;
            next_vertex[u][v] = v;
            next_vertex[v][u] = u;
        }
    }

    int total_queries = p + k;
    int *from = (int *)malloc(total_queries * sizeof(int));
    int *to = (int *)malloc(total_queries * sizeof(int));

    for (int i = 0; i < total_queries; ++i)
    {
        read_int(&from[i]);
        read_int(&to[i]);
    }

    for (int mid = 1; mid <= n; ++mid)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (dist[i][mid] == INF)
            {
                continue;
            }
            for (int j = 1; j <= n; ++j)
            {
                if (dist[mid][j] == INF)
                {
                    continue;
                }
                long long candidate = dist[i][mid] + dist[mid][j];
                if (candidate < dist[i][j])
                {
                    dist[i][j] = candidate;
                    next_vertex[i][j] = next_vertex[i][mid];
                }
            }
        }
    }

    int path[305];
    for (int i = 0; i < p; ++i)
    {
        int s = from[i];
        int t = to[i];
        int len = 0;
        int cur = s;
        path[len++] = cur;
        while (cur != t)
        {
            cur = next_vertex[cur][t];
            path[len++] = cur;
        }

        printf("%lld %d", dist[s][t], len);
        for (int j = 0; j < len; ++j)
        {
            printf(" %d", path[j]);
        }
        putchar('\n');
    }

    for (int i = p; i < total_queries; ++i)
    {
        printf("%lld\n", dist[from[i]][to[i]]);
    }

    free(from);
    free(to);
    return 0;
}
