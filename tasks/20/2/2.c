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
    if (!read_int(&n) || !read_int(&m))
    {
        return 0;
    }

    int *head = (int *)malloc((n + 1) * sizeof(int));
    int *to = (int *)malloc(m * sizeof(int));
    int *next = (int *)malloc(m * sizeof(int));
    int *color = (int *)calloc(n + 1, sizeof(int));
    int *parent = (int *)calloc(n + 1, sizeof(int));
    int *iter = (int *)malloc((n + 1) * sizeof(int));
    int *stack = (int *)malloc(n * sizeof(int));

    for (int i = 0; i <= n; ++i)
    {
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
    }

    int *cycle = NULL;
    int cycle_len = 0;

    for (int start = 1; start <= n && cycle == NULL; ++start)
    {
        if (color[start] != 0)
        {
            continue;
        }

        int top = 0;
        stack[top++] = start;
        color[start] = 1;
        parent[start] = 0;
        iter[start] = head[start];

        while (top > 0 && cycle == NULL)
        {
            int u = stack[top - 1];
            int e = iter[u];

            if (e == -1)
            {
                color[u] = 2;
                --top;
                continue;
            }

            iter[u] = next[e];
            int v = to[e];

            if (color[v] == 0)
            {
                color[v] = 1;
                parent[v] = u;
                iter[v] = head[v];
                stack[top++] = v;
            }
            else if (color[v] == 1)
            {
                cycle_len = 1;
                for (int cur = u; cur != v; cur = parent[cur])
                {
                    ++cycle_len;
                }

                cycle = (int *)malloc(cycle_len * sizeof(int));
                cycle[0] = v;
                int cur = u;
                for (int i = cycle_len - 1; i >= 1; --i)
                {
                    cycle[i] = cur;
                    cur = parent[cur];
                }
            }
        }
    }

    if (cycle == NULL)
    {
        puts("-1");
    }
    else
    {
        printf("%d\n", cycle_len);
        for (int i = 0; i < cycle_len; ++i)
        {
            if (i > 0)
            {
                putchar(' ');
            }
            printf("%d", cycle[i]);
        }
        putchar('\n');
    }

    free(head);
    free(to);
    free(next);
    free(color);
    free(parent);
    free(iter);
    free(stack);
    free(cycle);
    return 0;
}
