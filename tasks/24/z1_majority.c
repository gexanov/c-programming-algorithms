#include <stdio.h>

int main(void) {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    scanf("%d", &n);

    long long cand = 0;
    long long x;
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        scanf("%lld", &x);
        if (cnt == 0) {
            cand = x;
            cnt = 1;
        } else if (x == cand) {
            cnt++;
        } else {
            cnt--;
        }
    }

    cnt = 0;
    rewind(stdin);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%lld", &x);
        if (x == cand) cnt++;
    }

    if (cnt > n / 2) printf("YES\n%lld\n", cand);
    else             printf("NO\n");

    return 0;
}
