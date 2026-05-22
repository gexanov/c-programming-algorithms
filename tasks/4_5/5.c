#include <stdio.h>
#include <math.h>

typedef struct {
    double l, r;
    double x[4], y[4], z[4]; // c0,c1,c2,c3 for each coord
} Span;

static inline double deriv_poly(const double c[4], double u) {
    // d/du (c0 + c1 u + c2 u^2 + c3 u^3) = c1 + 2 c2 u + 3 c3 u^2
    return c[1] + 2.0*c[2]*u + 3.0*c[3]*u*u;
}

static inline double speed_at(const Span *s, double t) {
    double u = t - s->l;
    double dx = deriv_poly(s->x, u);
    double dy = deriv_poly(s->y, u);
    double dz = deriv_poly(s->z, u);
    return sqrt(dx*dx + dy*dy + dz*dz);
}

static inline double simpson_from_values(double a, double b, double fa, double fm, double fb) {
    return (b - a) * (fa + 4.0*fm + fb) / 6.0;
}

static double adaptive_simpson_rec(const Span *s,
                                   double a, double b,
                                   double eps,
                                   double fa, double fm, double fb,
                                   double S,
                                   int depth)
{
    double m  = 0.5*(a + b);
    double lm = 0.5*(a + m);
    double rm = 0.5*(m + b);

    double flm = speed_at(s, lm);
    double frm = speed_at(s, rm);

    double Sleft  = simpson_from_values(a, m, fa, flm, fm);
    double Sright = simpson_from_values(m, b, fm, frm, fb);
    double S2 = Sleft + Sright;

    // Оценка ошибки для Симпсона
    double err = fabs(S2 - S);

    if (depth <= 0 || err <= 15.0*eps) {
        // Улучшенная оценка (Ричардсон)
        return S2 + (S2 - S) / 15.0;
    }

    return adaptive_simpson_rec(s, a, m, eps*0.5, fa, flm, fm, Sleft,  depth-1)
         + adaptive_simpson_rec(s, m, b, eps*0.5, fm, frm, fb, Sright, depth-1);
}

static double integrate_span(const Span *s, double eps_abs) {
    double a = s->l, b = s->r;
    if (b <= a) return 0.0;

    double fa = speed_at(s, a);
    double fb = speed_at(s, b);
    double m  = 0.5*(a + b);
    double fm = speed_at(s, m);

    double S = simpson_from_values(a, b, fa, fm, fb);

    // depth ~ 30 обычно более чем достаточно
    return adaptive_simpson_rec(s, a, b, eps_abs, fa, fm, fb, S, 30);
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    double total = 0.0;
    const double EPS_PER_SPAN = 1e-11; // запас под суммарную ошибку <= 1e-8 при N<=1000

    for (int i = 0; i < N; i++) {
        Span s;
        if (scanf("%lf %lf", &s.l, &s.r) != 2) return 0;

        for (int k = 0; k < 4; k++) scanf("%lf", &s.x[k]);
        for (int k = 0; k < 4; k++) scanf("%lf", &s.y[k]);
        for (int k = 0; k < 4; k++) scanf("%lf", &s.z[k]);

        total += integrate_span(&s, EPS_PER_SPAN);
    }

    // Максимальная разумная точность вывода
    printf("%.20f\n", total);
    return 0;
}