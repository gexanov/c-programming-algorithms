#include <stdio.h>
#include <stdlib.h>

typedef long long ll;

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    
    ll M;
    int T;
    scanf("%lld %d", &M, &T);
    
    const int MAX_N = 2000;

    
    ll** C = malloc((MAX_N + 1) * sizeof(ll*));
    for (int n = 0; n <= MAX_N; n++) {
        C[n] = (ll*)malloc((n + 1) * sizeof(ll));
    }
    
    for (int n = 0; n <= MAX_N; n++) {
        C[n][0] = 1 % M;     
        C[n][n] = 1 % M;       
        
        for (int k = 1; k < n; k++) {
            C[n][k] = (C[n-1][k-1] + C[n-1][k]) % M;
        }
    }
    
    for (int i = 0; i < T; i++) {
        ll N, K;
        scanf("%lld %lld", &N, &K);
        
        if (K < 0 || K > N) {
            printf("0\n");
            continue;
        }
        
        printf("%lld\n", C[N][K]);
    }

    for (int n = 0; n <= MAX_N; n++) {
        free(C[n]);
    }
    free(C);
    
    return 0;
}