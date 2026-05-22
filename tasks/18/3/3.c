#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXN 500005

void radix_pass(int *a, int *b, int *s, int n, int offset, int K)
{
    int *cnt = (int *)calloc(K + 1, sizeof(int));
    if (!cnt) exit(1);

    for (int i = 0; i < n; i++) {
        cnt[s[a[i] + offset]]++;
    }

    int sum = 0;
    for (int i = 0; i <= K; i++) {
        int t = cnt[i];
        cnt[i] = sum;
        sum += t;
    }

    for (int i = 0; i < n; i++) {
        b[cnt[s[a[i] + offset]]++] = a[i];
    }

    free(cnt);
}

int leq2(int a1, int a2, int b1, int b2)
{
    return (a1 < b1) || (a1 == b1 && a2 <= b2);
}

int leq3(int a1, int a2, int a3, int b1, int b2, int b3)
{
    return (a1 < b1) || (a1 == b1 && leq2(a2, a3, b2, b3));
}

void dc3(int *s, int *SA, int n, int K)
{
    if (n == 0) return;
    if (n == 1) {
        SA[0] = 0;
        return;
    }

    int n0 = (n + 2) / 3;
    int n1 = (n + 1) / 3;
    int n2 = n / 3;
    int n02 = n0 + n2;

    int *s12  = (int *)calloc(n02 + 3, sizeof(int));
    int *SA12 = (int *)calloc(n02 + 3, sizeof(int));
    int *s0   = (int *)malloc(n0 * sizeof(int));
    int *SA0  = (int *)malloc(n0 * sizeof(int));
    int *tmp  = (int *)malloc((n02 + 3) * sizeof(int));

    if (!s12 || !SA12 || !s0 || !SA0 || !tmp) exit(1);

    for (int i = 0, j = 0; i < n + (n0 - n1); i++) {
        if (i % 3 != 0) s12[j++] = i;
    }

    radix_pass(s12, SA12, s, n02, 2, K);
    radix_pass(SA12, tmp, s, n02, 1, K);
    radix_pass(tmp, SA12, s, n02, 0, K);

    int name = 0;
    int c0 = -1, c1 = -1, c2 = -1;

    for (int i = 0; i < n02; i++) {
        int pos = SA12[i];
        if (s[pos] != c0 || s[pos + 1] != c1 || s[pos + 2] != c2) {
            name++;
            c0 = s[pos];
            c1 = s[pos + 1];
            c2 = s[pos + 2];
        }
        if (pos % 3 == 1) s12[pos / 3] = name;
        else s12[pos / 3 + n0] = name;
    }

    if (name < n02) {
        dc3(s12, SA12, n02, name);
        for (int i = 0; i < n02; i++) s12[SA12[i]] = i + 1;
    } else {
        for (int i = 0; i < n02; i++) SA12[s12[i] - 1] = i;
    }

    for (int i = 0, j = 0; i < n02; i++) {
        if (SA12[i] < n0) s0[j++] = 3 * SA12[i];
    }

    radix_pass(s0, SA0, s, n0, 0, K);

    for (int p = 0, t = n0 - n1, k = 0; k < n; k++) {
        int i = (t == n02 ? -1 :
                 (SA12[t] < n0 ? SA12[t] * 3 + 1 : (SA12[t] - n0) * 3 + 2));
        int j = (p == n0 ? -1 : SA0[p]);

        if (t == n02) {
            SA[k] = SA0[p++];
        } else if (p == n0) {
            SA[k] = i;
            t++;
        } else {
            int take_i;
            if (SA12[t] < n0) {
                take_i = leq2(s[i], s12[SA12[t] + n0], s[j], s12[j / 3]);
            } else {
                take_i = leq3(s[i], s[i + 1], s12[SA12[t] - n0 + 1],
                              s[j], s[j + 1], s12[j / 3 + n0]);
            }

            if (take_i) SA[k] = i, t++;
            else SA[k] = j, p++;
        }
    }

    free(s12);
    free(SA12);
    free(s0);
    free(SA0);
    free(tmp);
}

int main(void)
{
    static char str[MAXN];

    if (scanf("%500000s", str) != 1) return 0;

    int n = (int)strlen(str);

    int *s = (int *)calloc(n + 3, sizeof(int));
    int *SA = (int *)malloc(n * sizeof(int));

    if (!s || !SA) return 0;

    for (int i = 0; i < n; i++) {
        s[i] = (str[i] - 'a') + 1;
    }
    s[n] = s[n + 1] = s[n + 2] = 0;

    dc3(s, SA, n, 26);

    for (int i = 0; i < n; i++) {
        if (i) printf(" ");
        printf("%d", SA[i]);
    }
    printf("\n");

    free(s);
    free(SA);
    return 0;
}