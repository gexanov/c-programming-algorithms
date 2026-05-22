#include "modular.h"

int MOD = 1; // Глобальный модуль

// Нормализация числа по модулю (приведение в диапазон [0, MOD))
int pnorm(int a) {
    int result = a % MOD;
    if (result < 0) {
        result += MOD;
    }
    return result;
}

// Сложение по модулю
int padd(int a, int b) {
    return pnorm(a + b);
}

// Вычитание по модулю
int psub(int a, int b) {
    return pnorm(a - b);
}

// Умножение по модулю
int pmul(int a, int b) {
    a = pnorm(a);  // Нормализуем оба операнда
    b = pnorm(b);  // Чтобы a, b < MOD
    long long result = ((long long)a * b) % MOD;  // Используем long long для чистого умножения
    return pnorm(result);  // Нормализуем результат
}

// Деление по модулю (умножение на обратный элемент)
// Используется расширенный алгоритм Евклида для поиска модульного обратного
int pnorm_extended_gcd(int a, int b, int *x, int *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    int x1, y1;
    int gcd = pnorm_extended_gcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return gcd;
}

// Поиск модульного обратного элемента
int pmod_inverse(int a, int mod) {
    int x, y;
    int gcd = pnorm_extended_gcd(a, mod, &x, &y);
    if (gcd != 1) {
        return -1; // Обратного не существует
    }
    return pnorm(x);
}

int pdiv(int a, int b) {
    int b_inv = pmod_inverse(b, MOD);
    if (b_inv == -1) {
        return -1; // Ошибка: обратного не существует
    }
    return pmul(a, b_inv);
}
