#include <stdio.h>
#include <stdlib.h>
typedef struct Node 
{
    int to;           
    int capacity;     
    struct Node* next;
} Node;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    Node* head[n+1];
    for (int i = 0; i <= n; i++)
    {
        head[i] = NULL;
    }
    for (int i = 0; i < k; i++)
    {
        int v, u, c;
        scanf("%d %d %d", &v, &u, &c);
        Node* new_node = malloc(sizeof(Node));
        new_node->to = u;
        new_node->capacity = c;
        new_node->next = head[v];
        head[v] = new_node;
        Node* new_node2 = malloc(sizeof(Node));
        new_node2->to = v;
        new_node2->capacity = c;
        new_node2->next = head[u];
        head[u] = new_node2;
    }
    int queue[n+1];
    int visited[n+1];
    int parent[n+1];
    int maxflow = 0;
    while (1)
    {
    queue[0] = 1;
    for (int i = 0; i <= n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }
    visited[1] = 1;
    int front = 0;
    int rear = 1;
    while (front < rear)
    {
        
        Node* current = head[queue[front]];
        
        front++;
        while (current != NULL)
        {
            
            if (!visited[current->to] && current->capacity > 0) 
            {
                parent[current->to] = queue[front-1];
                visited[current->to] = 1;
                queue[rear] = current->to;
                rear++;
            }
            
            current = current->next;
        }
    }
        int add = 10000000;
        if (!visited[n]) 
        {
            // пути нет
            break;
        }
        else 
        {
            // путь есть
            int x = n;
            while (x != 1) 
            {
                int p = parent[x];
                Node* current = head[p];
                while(current != NULL)
                {
                    if(current->to == x)
                    {
                        if(current->capacity < add)
                            add = current->capacity;
                        break;
                    }
                    current = current->next;
                }
                x = p;
            }
        }
        int x = n;
        while (x != 1) {
            int p = parent[x];

            Node* current = head[p];
            while (current != NULL) {
                if (current->to == x) {
                    current->capacity -= add;
                    break;
                }
                current = current->next;
            }

            Node* back = head[x];
            while (back != NULL) {
                if (back->to == p) {
                    back->capacity += add;
                    break;
                }
                back = back->next;
            }

            x = p;
        }
        maxflow += add;
    }
    printf("%d\n", maxflow);
    return 0;
}
