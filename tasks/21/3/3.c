#include <stdio.h>
#include <string.h>

#define MAXN 105
#define MAXM 20005
#define INF 1000000000

typedef long long ll;

typedef struct 
{
    int to;
    int cap;
    int next;
} Edge;

Edge edges[4 * MAXM];
int head[MAXN];
int edge_cnt;


int level[MAXN];
int ptr[MAXN];
int q[MAXN];


int reachable[MAXN];


typedef struct 
{
    int u, v, c;
} InputEdge;

InputEdge input_edges[MAXM];
int N, M, S, T;



void add_edge_dir(int u, int v, int cap) 
{
    edges[edge_cnt].to = v;
    edges[edge_cnt].cap = cap;
    edges[edge_cnt].next = head[u];
    head[u] = edge_cnt++;

    edges[edge_cnt].to = u;
    edges[edge_cnt].cap = 0;
    edges[edge_cnt].next = head[v];
    head[v] = edge_cnt++;
}

/* Для одной тропинки из условия: неориентированное ребро */
void add_undirected_edge(int u, int v, int c) 
{
    add_edge_dir(u, v, c);
    add_edge_dir(v, u, c);
}

/* -------------------- BFS для уровневого графа -------------------- */

int bfs(void) 
{
    /*
        1. level[] заполнить -1
        2. level[S] = 0
        3. обычный BFS по рёбрам с cap > 0
        4. если T достижима, вернуть 1, иначе 0
    */
    return 0;
}


int dfs(int v, int pushed) 
{
    /*
        База:
        - если pushed == 0, вернуть 0
        - если v == T, вернуть pushed

        Идти по ptr[v], по рёбрам:
        - cap > 0
        - level[to] == level[v] + 1

        Рекурсивно пробовать протолкнуть поток.
        Если удалось:
            уменьшить cap у прямого ребра
            увеличить cap у обратного
            вернуть величину потока
    */
   if (pushed == 0) return 0;
   if (v == T) return pushed;

    return 0;
}

/* -------------------- Диниц -------------------- */

ll dinic(void) {
    ll flow = 0;

    /*
        пока bfs() == 1:
            ptr[] = head[]
            пока есть pushed = dfs(S, INF):
                flow += pushed
    */

    return flow;
}

/* -------------------- DFS/BFS по остаточной сети -------------------- */

void mark_reachable(int v) {
    /*
        После maxflow:
        из S идём только по рёбрам с cap > 0
        и отмечаем reachable[]
    */
}

/* -------------------- main -------------------- */

int main(void) {
    scanf("%d %d", &N, &M);
    scanf("%d %d", &S, &T);

    memset(head, -1, sizeof(head));
    edge_cnt = 0;

    for (int i = 0; i < M; i++) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);

        input_edges[i].u = u;
        input_edges[i].v = v;
        input_edges[i].c = c;

        add_undirected_edge(u, v, c);
    }

    ll min_cut_value = dinic();

    memset(reachable, 0, sizeof(reachable));
    mark_reachable(S);

    /* Собираем рёбра разреза */
    int cut_count = 0;

    /*
        Идём по ВСЕМ исходным рёбрам input_edges[i]:
        пусть u = input_edges[i].u
             v = input_edges[i].v

        Если:
            reachable[u] == 1 && reachable[v] == 0
        или
            reachable[v] == 1 && reachable[u] == 0

        то это ребро входит в min cut.
    */

    /*
        Сначала нужно посчитать cut_count,
        потом вывести min_cut_value и cut_count,
        потом ещё раз пройти по input_edges
        и вывести нужные рёбра.
    */

    return 0;
}