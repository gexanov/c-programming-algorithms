#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int n, m;

    int *head = (int *)malloc((n + 1) * sizeof(int));
    int *to = (int *)malloc(m * sizeof(int));
    int *next = (int *)malloc(m * sizeof(int));
    int *indegree = (int *)calloc(n + 1, sizeof(int));
    int *queue = (int *)malloc(n * sizeof(int));
    int *order = (int *)malloc(n * sizeof(int));
    int *value = (int *)malloc((n + 1) * sizeof(int));

    for (int i = 0; i <= n; ++i)
    { // пока нет вхождящих ребер
        head[i] = -1;
    }

    for (int i = 0; i < m; ++i)
    {
        int u, v;
        read_int(&u);
        read_int(&v);
        to[i] = v;
        next[i] = head[u];
        head[u] = i;
        ++indegree[v];
    }

    int qh = 0;
    int qt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (indegree[i] == 0)
        {
            queue[qt++] = i;
        }
    }

    int order_size = 0;
    while (qh < qt)
    {
        int u = queue[qh++];
        order[order_size++] = u;
        for (int e = head[u]; e != -1; e = next[e])
        {
            int v = to[e];
            --indegree[v];
            if (indegree[v] == 0)
            {
                queue[qt++] = v;
            }
        }
    }

    if (order_size != n)
    {
        puts("NO");
    }
    else
    {
        for (int i = 0; i < n; ++i)
        {
            value[order[i]] = i + 1;
        }
        puts("YES");
        for (int i = 1; i <= n; ++i)
        {
            if (i > 1)
            {
                putchar(' ');
            }
            printf("%d", value[i]);
        }
        putchar('\n');
    }

    free(head);
    free(to);
    free(next);
    free(indegree);
    free(queue);
    free(order);
    free(value);
    return 0;
}
