#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    static unsigned char a[2005][2005];
    char buf[2005];

    for (int i = 0; i < N; i++) {
        if (scanf("%s", buf) != 1) return 0;
        for (int j = 0; j < N; j++) {
            a[i][j] = (buf[j] == '1') ? 1 : 0;
        }
    }

    for (int i = 0; i < N; i++) a[i][i] = 1;

    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            if (!a[i][k]) continue;
            unsigned char *ai = a[i];
            unsigned char *ak = a[k];
            for (int j = 0; j < N; j++) {
                if (!ai[j] && ak[j]) ai[j] = 1;
            }
        }
    }

  
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            putchar(a[i][j] ? '1' : '0');
        }
        putchar('\n');
    }

    return 0;
}