#include <stdio.h>
int evklid(int a, int b) {
    return b ? evklid(b, a % b) : a;
}
int main() {int n, a, b;
    scanf("%d", &n);
    while (n--) {
        scanf("%d %d", &a, &b);
        printf("%d\n", evklid(a, b)); 
}}