#pragma comment(linker, "/STACK:50000000")

#include <stdio.h>
#include <ctype.h>

#define MAXN 500005

static char s[MAXN];
static double val[MAXN];
static char op[MAXN];

int vtop = 0;
int otop = 0;

int priority(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

void apply_one() {
    double b = val[--vtop];
    double a = val[--vtop];
    char c = op[--otop];

    if (c == '+') val[vtop++] = a + b;
    else if (c == '-') val[vtop++] = a - b;
    else if (c == '*') val[vtop++] = a * b;
    else if (c == '/') val[vtop++] = a / b;
}

int main() {
    if (!fgets(s, MAXN, stdin)) return 0;

    int i = 0;

    // 0 = начало
    // 1 = число или ')'
    // 2 = оператор или '('
    int prev = 0;

    while (s[i]) {
        if (isspace((unsigned char)s[i])) {
            i++;
            continue;
        }

        if (isdigit((unsigned char)s[i])) {
            double x = 0;
            while (isdigit((unsigned char)s[i])) {
                x = x * 10 + (s[i] - '0');
                i++;
            }
            val[vtop++] = x;
            prev = 1;
        }
        else if (s[i] == '(') {
            op[otop++] = '(';
            i++;
            prev = 2;
        }
        else if (s[i] == ')') {
            while (otop > 0 && op[otop - 1] != '(') {
                apply_one();
            }
            if (otop > 0) otop--; // убрать '('
            i++;
            prev = 1;
        }
        else {
            char cur = s[i];

            // унарный минус: в начале, после '(' или после другого оператора
            if (cur == '-' && (prev == 0 || prev == 2)) {
                val[vtop++] = 0.0;
            }

            while (otop > 0 && op[otop - 1] != '(' &&
                   priority(op[otop - 1]) >= priority(cur)) {
                apply_one();
            }

            op[otop++] = cur;
            i++;
            prev = 2;
        }
    }

    while (otop > 0) {
        apply_one();
    }

    printf("%.20f\n", val[0]);
    return 0;
}