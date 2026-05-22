#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long x, y;
} Point;

long long orientation(Point p, Point q, Point r) 
{
    long long val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // коллинеарны
    return (val > 0) ? 1 : 2; // 1 - по часовой, 2 - против
}
int main() 
{
    int n;
    scanf("%d", &n);
    Point *points = malloc(n * sizeof(Point));
    long long start_x = 1000000000;
    long long start_y = -1000000000;
    int start_index;
    for (int i = 0; i < n; i++)
    {
        scanf("%lld %lld", &points[i].x, &points[i].y);
        if (points[i].x  < start_x || (points[i].x  == start_x && points[i].y  < start_y))
        {
            start_x = points[i].x;
            start_y = points[i].y;
            start_index = i;
        }
    }
    int *hull = malloc(n * sizeof(int));
    int hull_size = 0;
    int p = start_index; // Текущая точка оболочки
    int q; // Следующая потенциальная точк
    do 
    {
        hull[hull_size++] = p; 
        q = (p + 1) % n;
        for (int i = 0; i < n; i++) 
        {
            
            if (orientation(points[p], points[i], points[q]) == 2) 
            {
                q = i; 
            }
        }
        p = q; 
    } while (p != start_index); 
    printf("%d\n", hull_size);
    for (int i = 0; i < hull_size; i++)
    {
        printf("%lld %lld\n", points[hull[i]].x,  points[hull[i]].y);
    }
    return 0;
}










//Обновление кандидата: Если мы находим точку i, которая лежит левее (против часовой стрелки) относительно нашего текущего отрезка pq, то наш предыдущий кандидат q был плохим. Точка i «выталкивает» его. Теперь наш новый кандидат на следующую точку оболочки — это i.