#include "pack.h"
#include <stdarg.h>
#include <string.h>

static void write_bytes(char **out, const void *src, int n, int *total) {
    if (out && *out) {
        memcpy(*out, src, (size_t)n);
        *out += n;
    }
    *total += n;
}

int pack(char *buffer, const char *format, ...) {
    va_list ap;
    va_start(ap, format);

    int total = 0;
    char *out = buffer;

    for (const char *p = format; *p; ++p) {
        if (*p != '%') continue;

        ++p;               // символ спецификатора после %
        if (!*p) break;

        if (*p == 'd') {
            int v = va_arg(ap, int);
            write_bytes(buffer ? &out : NULL, &v, (int)sizeof(int), &total);
        } else if (*p == 'l') {
            // ожидаем "lf"
            if (*(p + 1) == 'f') {
                double dv = va_arg(ap, double);
                write_bytes(buffer ? &out : NULL, &dv, (int)sizeof(double), &total);
                ++p; // пропускаем 'f'
            }
        } else if (*p == 's') {
            const char *s = va_arg(ap, const char *);
            int len = (int)strlen(s) + 1; // включая '\0'
            write_bytes(buffer ? &out : NULL, s, len, &total);
        }
        // других спецификаторов по условию нет
    }

    va_end(ap);
    return total;
}