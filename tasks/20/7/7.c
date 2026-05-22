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

    int edge_slots = 2 * m;
    int *head = (int *)malloc((n + 1) * sizeof(int));
    int *to = (int *)malloc(edge_slots * sizeof(int));
    int *next = (int *)malloc(edge_slots * sizeof(int));
    int *edge_id = (int *)malloc(edge_slots * sizeof(int));

    for (int i = 0; i <= n; ++i)
    {
        head[i] = -1;
    }

    int ptr = 0;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        read_int(&u);
        read_int(&v);

        to[ptr] = v;
        edge_id[ptr] = i;
        next[ptr] = head[u];
        head[u] = ptr++;

        to[ptr] = u;
        edge_id[ptr] = i;
        next[ptr] = head[v];
        head[v] = ptr++;
    }

    int *tin = (int *)calloc(n + 1, sizeof(int));
    int *low = (int *)malloc((n + 1) * sizeof(int));
    int *parent_vertex = (int *)calloc(n + 1, sizeof(int));
    int *parent_edge = (int *)malloc((n + 1) * sizeof(int));
    int *child_count = (int *)calloc(n + 1, sizeof(int));
    int *iter = (int *)malloc((n + 1) * sizeof(int));
    int *stack = (int *)malloc(n * sizeof(int));
    char *is_art = (char *)calloc(n + 1, sizeof(char));
    int timer = 0;

    for (int start = 1; start <= n; ++start)
    {
        if (tin[start] != 0)
        {
            continue;
        }

        int top = 0;
        stack[top++] = start;
        parent_vertex[start] = 0;
        parent_edge[start] = -1;
        child_count[start] = 0;
        iter[start] = head[start];
        tin[start] = low[start] = ++timer;

        while (top > 0)
        {
            int u = stack[top - 1];
            int e = iter[u];

            if (e == -1)
            {
                --top;
                int p = parent_vertex[u];
                if (p == 0)
                {
                    if (child_count[u] > 1)
                    {
                        is_art[u] = 1;
                    }
                }
                else
                {
                    if (low[u] < low[p])
                    {
                        low[p] = low[u];
                    }
                    if (parent_vertex[p] != 0 && low[u] >= tin[p])
                    {
                        is_art[p] = 1;
                    }
                }
                continue;
            }

            iter[u] = next[e];
            int v = to[e];
            int id = edge_id[e];

            if (id == parent_edge[u])
            {
                continue;
            }

            if (tin[v] == 0)
            {
                parent_vertex[v] = u;
                parent_edge[v] = id;
                child_count[v] = 0;
                ++child_count[u];
                iter[v] = head[v];
                tin[v] = low[v] = ++timer;
                stack[top++] = v;
            }
            else if (tin[v] < low[u])
            {
                low[u] = tin[v];
            }
        }
    }

    int count = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (is_art[i])
        {
            ++count;
        }
    }

    printf("%d\n", count);
    int first = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (!is_art[i])
        {
            continue;
        }
        if (!first)
        {
            putchar(' ');
        }
        first = 0;
        printf("%d", i);
    }
    putchar('\n');

    free(head);
    free(to);
    free(next);
    free(edge_id);
    free(tin);
    free(low);
    free(parent_vertex);
    free(parent_edge);
    free(child_count);
    free(iter);
    free(stack);
    free(is_art);
    return 0;
}
