#include <stdio.h>

double Function(double x); 

static double Derivative(double x) {
    double h = 1e-5;
    if (x < 2*h)
    {
        return (-3*Function(x) + 4*Function(x+h) - Function(x+2*h))/(2*h); //У левого края: односторонняя формула 2-го порядка 
    } else if (x > 1 - 2*h)
    {
        return (3*Function(x) - 4*Function(x-h) + Function(x-2*h))/(2*h);
    } else 
    {
        return (Function(x+h) - Function(x-h))/(2*h);  
    }
} // Ричард формулы 2 порядка для производной в точке x.

int main(void) {
    int M;
    if (scanf("%d", &M) != 1) return 0;

    for (int i = 0; i < M; i++) {
        double x;
        scanf("%lf", &x);
        double d = Derivative(x);
        printf("%.15f\n", d);   
    }
    return 0;
} 