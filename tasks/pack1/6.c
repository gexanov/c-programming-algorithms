#include <stdio.h>
#include <math.h>

typedef long long ll;
#define LIMIT 1000000000000000LL

void solve() {
    ll p;
    if (scanf("%lld", &p) != 1) return;

    ll a0 = sqrt(p);

    ll m = 0, d = 1, a = a0;
    ll x_pp = 1, x_p = a0; 
    ll y_pp = 0, y_p = 1;  
    if (a0 * a0 - p == -1) {
        printf("%lld 1\n", a0);
        return;
    }

    int step = 1;
    while (1) {
        m = d * a - m;
        d = (p - m * m) / d;
        a = (a0 + m) / d;
        if (a > LIMIT / x_p) break; // Слишком большое a
        
        ll x_curr = a * x_p + x_pp;
        ll y_curr = a * y_p + y_pp;

        if (x_curr > LIMIT || x_curr < 0) break; 
        // Проверка условия x^2 - p*y^2 = -1
        
        if (d == 1) {
            if (step % 2 == 1) {
                // Если d=1 на нечетном шаге, то x_p^2 - p*y_p^2 = -1
                // Но так как d обновляется для следующего шага, 
                // текущее решение находится в x_p, y_p
                printf("%lld %lld\n", x_p, y_p);
                return;
            } else {

                break;
            }
        }

        x_pp = x_p; x_p = x_curr;
        y_pp = y_p; y_p = y_curr;
        step++;
    }

}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) solve();
    return 0;
}