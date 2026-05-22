#include <stdio.h>

#define MOD 1000000007LL
#define MAX 1000001

long long fact[MAX];

long long power(long long x, long long y){
    long long res = 1;
    x %= MOD;
    while (y > 0){
        if (y % 2 == 1) res = (res * x) % MOD;
        x = (x * x) % MOD;
        y/=2;
    }
    return res;
}

long long inverse(long long n){
    return power(n, MOD - 2);
}

void facts(){
    fact[0] = 1;
    for (int i = 1; i < MAX; i++){
        fact[i] = (fact[i-1] * i) % MOD;
    }
}
int main() {
    facts();
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, k;
        scanf("%d %d", &n, &k);
        if (k < 0 || k > n) {
            printf("0\n");
            continue;
        }
         // n! / (k! * (n-k)!) % MOD
        long long num = fact[n];
        long long den = (inverse(fact[k]) * inverse(fact[n - k])) % MOD;
        long long ans = (num * den) % MOD;
        printf("%lld\n", ans);
    }
   
    
    return 0;
}