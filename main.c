#include "stdio.h"
#include "structure.h"
#include <stdlib.h>

int main() {
    printf("Hello, World!\n");

    number v1 = init();
    add_element(&v1,0);
    add_element(&v1,1);
    add_element(&v1,1);
    v1.exp = 2;

    number v2 = init();
    add_element(&v2,1);
    add_element(&v2,0);
    add_element(&v2,0);
    add_element(&v2,2);
    v2.exp = 4;

    number v_p = plus(&v1, &v2);

    print_number(&v_p);

    number v_m = minus(&v1, &v2);

    print_number(&v_m);

    printf("Test completed");
    return 0;
}
