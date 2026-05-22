#include <stdio.h>
#include <stdlib.h>

typedef long long ll;

ll mul_mod(ll a, ll b, ll mod) {
    ll res = 0;
    a %= mod;
    while (b > 0) {
        if (b % 2 == 1) res = (res + a) % mod;
        a = (a + a) % mod;
        b /= 2;
    }
    return res;
}
ll inverse(ll a, ll m) {  
    ll m0 = m, t, q;
    ll x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0; // 
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    
    int k;
    if (scanf("%d", &k) != 1) return 0;

    ll mods[k], rems[k];
    ll M = 1;

    for (int i = 0; i < k; i++) {
        scanf("%lld", &mods[i]);
        M *= mods[i]; 
    }
    for (int i = 0; i < k; i++) {
        scanf("%lld", &rems[i]);
    }

    ll X = 0;
    for (int i = 0; i < k; i++) {
        ll Mi_prime = M / mods[i];
        ll inv = inverse(Mi_prime, mods[i]);
        

        // (rems[i] * Mi_prime) % M
        ll part = mul_mod(rems[i], Mi_prime, M);
        // (part * inv) % M
        ll term = mul_mod(part, inv, M);
        
        X = (X + term) % M;
    }

    printf("%lld\n", X);
    return 0;
}