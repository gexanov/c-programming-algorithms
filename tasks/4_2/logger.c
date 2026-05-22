#include "logger.h"
#include <stdarg.h>
#include <stdio.h>

static FILE *g_log_file = NULL;
static int g_log_calls = 0;

void logSetFile(FILE *file) {
    g_log_file = file; 
}

void logPrintf(const char *format, ...) {
    if (!g_log_file) return;

    va_list ap; //это указатель/структура, которая будет ходить по аргументам в стеке.
    va_start(ap, format);//инициализация
    vfprintf(g_log_file, format, ap); //vfprintf делает то же самое, но берёт аргументы не напрямую, а из va_list.

    va_end(ap);

    g_log_calls++;
}

int getLogCallsCount() {
    return g_log_calls;
}