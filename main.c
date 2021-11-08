#include "stdio.h"
#include "structure.h"
#include <stdlib.h>

int main() {
    printf("Hello, World!\n");

    number v1 = init();
    add_element(&v1,0);
    add_element(&v1,1);
    add_element(&v1,0);
    v1.negative = -1;

    v1 = normalize(&v1);
    print_number(&v1);

    number v2 = init();
    add_element(&v2,1);
    add_element(&v2,0);
    add_element(&v2,2);
    v2.negative = 1;

    v2 = normalize(&v2);
    print_number(&v2);

    number v_p = plus(&v2, &v1);

    print_number(&v_p);

    number v_m = minus(&v1, &v2);

    print_number(&v_m);

    number v_pr_d1 = proizv(&v1, &v2);
    print_number(&v_pr_d1);

    printf("Test completed");
    return 0;
}
