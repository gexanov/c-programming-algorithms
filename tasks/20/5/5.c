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
    int n, m;
    if (!read_int(&n) || !read_int(&m))
    {
        return 0;
    }

    int *head = (int *)malloc((n + 1) * sizeof(int));
    int *rhead = (int *)malloc((n + 1) * sizeof(int));
    int *to = (int *)malloc(m * sizeof(int));
    int *next = (int *)malloc(m * sizeof(int));
    int *rto = (int *)malloc(m * sizeof(int));
    int *rnext = (int *)malloc(m * sizeof(int));

    for (int i = 0; i <= n; ++i)
    {
        head[i] = -1;
        rhead[i] = -1;
    }

    for (int i = 0; i < m; ++i)
    {
        int u, v;
        read_int(&u);
        read_int(&v);

        to[i] = v;
        next[i] = head[u];
        head[u] = i;

        rto[i] = u;
        rnext[i] = rhead[v];
        rhead[v] = i;
    }

    char *used = (char *)calloc(n + 1, sizeof(char));
    int *iter = (int *)malloc((n + 1) * sizeof(int));
    int *stack = (int *)malloc(n * sizeof(int));
    int *order = (int *)malloc(n * sizeof(int));
    int order_size = 0;

    for (int start = 1; start <= n; ++start)
    {
        if (used[start])
        {
            continue;
        }

        int top = 0;
        stack[top++] = start;
        used[start] = 1;
        iter[start] = head[start];

        while (top > 0)
        {
            int u = stack[top - 1];
            int e = iter[u];

            if (e == -1)
            {
                order[order_size++] = u;
                --top;
                continue;
            }

            iter[u] = next[e];
            int v = to[e];
            if (!used[v])
            {
                used[v] = 1;
                iter[v] = head[v];
                stack[top++] = v;
            }
        }
    }

    int *comp = (int *)calloc(n + 1, sizeof(int));
    int comp_count = 0;

    for (int i = order_size - 1; i >= 0; --i)
    {
        int start = order[i];
        if (comp[start] != 0)
        {
            continue;
        }

        ++comp_count;
        int top = 0;
        stack[top++] = start;
        comp[start] = comp_count;

        while (top > 0)
        {
            int u = stack[--top];
            for (int e = rhead[u]; e != -1; e = rnext[e])
            {
                int v = rto[e];
                if (comp[v] == 0)
                {
                    comp[v] = comp_count;
                    stack[top++] = v;
                }
            }
        }
    }

    printf("%d\n", comp_count);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
        {
            putchar(' ');
        }
        printf("%d", comp[i]);
    }
    putchar('\n');

    free(head);
    free(rhead);
    free(to);
    free(next);
    free(rto);
    free(rnext);
    free(used);
    free(iter);
    free(stack);
    free(order);
    free(comp);
    return 0;
}
