#include "modular.h" //в этом хедере должны быть объявления 
#include <assert.h> 
int main(void) 
{ 
    MOD = 13; // устанавливаем глобальный модуль 
    int a = 45; 
    a = pnorm(a); 
    assert(a == 6); 
    int x = pmul(padd(7, psub(2, 3)), 5); 
    assert(x == 4); 
    int y = pdiv(7, x); 
    assert(pmul(x, y) == 7); 
    MOD = 2; // меняем модуль на другой 
    assert(pnorm(5) == 1);
    
    // Тест на большие числа с правильным модулем
    MOD = 91865075917;
    assert(pmul(51347863, 98492050) == 130606466);
    
    MOD = 100007;
    assert(pmul(123420, 54321) == pmul(54321, 123420));
    assert(pmul(pmul(123420, 54321), 234) ==pmul(234, pmul(123420, 54321)));
    assert(pmul(2321, 1)==2321);
    assert(pmul(2321, 0)==0);
    
    a = 12143;
    int b = 9746;
    int c = 24;
    assert(pmul(a, padd(b,c)) == padd(pmul(a,b), pmul(a,c)));
    assert(pmul(pdiv(a,b), b) == a);
    assert(pdiv(a, 1) == a);
    assert(pmul(2321, 1)==2321);

    // Проверки с большими числами
    MOD = 2;
    assert(pmul(999999999, 888888887) == 1);
    assert(pmul(123456789, 987654321) == 1);
    
    MOD = 100007;
    assert(pmul(999999999, 888888888) == 64018);
    assert(pmul(123456789, 987654321) == 85463);
    
    MOD = 1000000007;
    assert(pmul(1234567890, 9876543210) == pmul(9876543210, 1234567890));
    assert(pmul(51347863, 98492050) == 254587658);
    return 0; 
}