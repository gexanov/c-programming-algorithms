#include <stdio.h>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    
    long long T, M;
    scanf("%lld %lld", &T, &M);
    
    for (long long i = 0; i < T; i++) {
        long long A;
        scanf("%lld", &A);
        
        if (A == 0) {
            printf("-1\n");
            continue;
        }
        
        long long b = M - 2;
        long long result = 1;
        long long base = A % M;
        
        while (b > 0) {
            if (b % 2 == 1) {
                result = (result * base) % M;
            }
            base = (base * base) % M;
            b /= 2;
        }
        
        printf("%lld\n", result);
    }
    
    return 0;
}