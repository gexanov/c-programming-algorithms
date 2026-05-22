#include <stdio.h>

int main(void) {
    const char* compiler = "Unknown";
#if defined(__clang__)
    compiler = "clang";
#elif defined(_MSC_VER)
    compiler = "MSVC";
#elif defined(__TINYC__)
    compiler = "TCC";
#elif defined(__GNUC__)
    compiler = "GCC";
#endif

    int bitness = sizeof(void*) * 8;

#if defined(NDEBUG)
    const char* asserts = "disabled";
#else
    const char* asserts = "enabled";
#endif

    printf("Compiler: %s\n", compiler);
    printf("Bitness: %d\n", bitness);
    printf("Asserts: %s\n", asserts);

    return 0;
}