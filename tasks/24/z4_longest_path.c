#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 10005
#define MAXM 200005

int n, m;

int head[MAXN];
int to[MAXM];
int next_edge[MAXM];
int edge_count;

int path[MAXN];
int best_path[MAXN];
int pos[MAXN];
int path_len;
int best_len;

void add_edge(int u, int v)
{
    to[edge_count] = v;
    next_edge[edge_count] = head[u];
    head[u] = edge_count++;

    to[edge_count] = u;
    next_edge[edge_count] = head[v];
    head[v] = edge_count++;
}

void reverse_path(int left, int right)
{
    while (left < right)
    {
        int temp = path[left];
        path[left] = path[right];
        path[right] = temp;

        pos[path[left]] = left;
        pos[path[right]] = right;

        left++;
        right--;
    }
}

void flip_path(void)
{
    reverse_path(0, path_len - 1);
}

int unused_neighbors(int v)
{
    int count = 0;

    for (int e = head[v]; e != -1; e = next_edge[e])
    {
        if (pos[to[e]] == -1)
        {
            count++;
        }
    }

    return count;
}

int has_unused_neighbor(int v)
{
    for (int e = head[v]; e != -1; e = next_edge[e])
    {
        if (pos[to[e]] == -1)
        {
            return 1;
        }
    }

    return 0;
}

void save_best(void)
{
    if (path_len > best_len)
    {
        best_len = path_len;

        for (int i = 0; i < path_len; i++)
        {
            best_path[i] = path[i];
        }
    }
}

int extend_right(void)
{
    int last = path[path_len - 1];
    int best = -1;
    int best_score = 1000000000;

    for (int e = head[last]; e != -1; e = next_edge[e])
    {
        int v = to[e];

        if (pos[v] == -1)
        {
            int score = unused_neighbors(v);

            if (score < best_score)
            {
                best_score = score;
                best = v;
            }
        }
    }

    if (best == -1)
    {
        return 0;
    }

    path[path_len] = best;
    pos[best] = path_len;
    path_len++;

    return 1;
}

void extend_both_sides(void)
{
    while (extend_right())
    {
    }

    flip_path();

    while (extend_right())
    {
    }
}

int rotate_path(void)
{
    int last = path[path_len - 1];
    int candidates[MAXN];
    int count = 0;

    for (int e = head[last]; e != -1; e = next_edge[e])
    {
        int p = pos[to[e]];

        if (p >= 0 && p + 1 < path_len - 1)
        {
            int new_end = path[p + 1];

            if (has_unused_neighbor(new_end))
            {
                reverse_path(p + 1, path_len - 1);
                return 1;
            }

            candidates[count] = p;
            count++;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    reverse_path(candidates[rand() % count] + 1, path_len - 1);

    return 1;
}

void start_from(int start)
{
    for (int i = 1; i <= n; i++)
    {
        pos[i] = -1;
    }

    path[0] = start;
    pos[start] = 0;
    path_len = 1;
}

int main(void)
{
    srand(1234567);
    memset(head, -1, sizeof(head));

    scanf("%d %d", &n, &m);

    for (int i = 0; i < m; i++)
    {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }

    for (int run = 0; run < 20 && best_len < n; run++)
    {
        start_from(1 + rand() % n);
        save_best();

        int tries_without_growth = 0;

        while (path_len < n && tries_without_growth < 8 * n)
        {
            int old_len = path_len;

            extend_both_sides();
            save_best();

            if (path_len > old_len)
            {
                tries_without_growth = 0;
                continue;
            }

            if (!rotate_path())
            {
                flip_path();
                rotate_path();
            }

            tries_without_growth++;
        }
    }

    printf("%d\n", best_len);

    for (int i = 0; i < best_len; i++)
    {
        if (i > 0)
        {
            printf(" ");
        }

        printf("%d", best_path[i]);
    }

    printf("\n");

    return 0;
}
