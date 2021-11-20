#include "stdio.h"
#include "structure.h"
#include <stdlib.h>

int main() {
    printf("Hello, World!\n");

    number v1 = init(); // инициализация обьекта структуры с пустым массивом
    add_element(&v1,0); // добавление элемента происходит с ссылкой на элемент и в обратном порядке цифр
    add_element(&v1,1);
    add_element(&v1,0);
    v1.negative = -1; // меняет значение переменной, отвечающей за отрицательное значение числа
    reverse(&v1); // разворачивает число, позволяя добавлять цифры в прямом порядке

    v1 = normalize(&v1); // нормализует число, удаляя незначащие нули
    print_number(&v1); // печатает число в обычном десятичном виде включая знак в переменной negative

    number v2 = init();
    add_element(&v2,4);
    v2.negative = 1;
    reverse(&v2);

    v2 = normalize(&v2);
    print_number(&v2);

    number res = factorial(&v2);
    res = normalize(&res);
    print_number(&res);

    printf("Test completed");
    return 0;
}
