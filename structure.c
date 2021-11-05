//
// Created by Georgul on 02.11.2021.
//
#include "structure.h"

int _max(int x, int y) {
    return (x > y) ? x : y;
}

number init() {
    number result = {0, 1, 1, 0};
    result.mas = (unsigned char *) realloc(result.mas, sizeof(unsigned char));
    return result;
}

number copy(number *value) {
    number result = init();
    for (int i = 0; i < value->current_count; i++)
        add_element(&result, value->mas[i]);
    result.negative = value->negative;
    result.exp = value->exp;
    return result;
}

number normalize(number *value) {
    number result = init();
    int end = value->exp-1;
    if (value->current_count > value->exp) {
        for (int i = value->current_count - 1; i > value->exp - 1; i--) {
            end = i;
            if (value->mas[i] != 0) {
                break;
            }
        }
    }
    int start = 0;
    for (int i = 0; i <= value->exp; i++) {
        start = i;
        if (value->mas[i] != 0) {
            break;
        }
    }
    for (int i = start; i <= end; i++) {
        add_element(&result, value->mas[i]);
    }
    result.negative = value->negative;
    result.exp = value->exp - start;
    return result;
}

void _print(number *value) {
    for (int i = 0; i < value->current_count; i++)
        printf("%d", value->mas[i]);
    printf(" %d.%d ", value->exp, value->current_count-value->exp);
    if (value->negative == -1)
        printf("-");
    if (value->current_count > value->exp) {
        for (int i = value->current_count - 1; i > value->exp - 1; i--)
            printf("%d", value->mas[i]);
    } else {
        printf("0");
    }
    if (value->exp > 0) {
        printf(".");
        for (int i = value->exp - 1; i >= 0; i--)
            printf("%d", value->mas[i]);
    }
    printf("\n");
}

void print_number(number *value) {
    if (value->negative == -1)
        printf("-");
    if (value->current_count > value->exp) {
        for (int i = value->current_count - 1; i > value->exp - 1; i--)
            printf("%d", value->mas[i]);
    } else {
        printf("0");
    }
    if (value->exp > 0) {
        printf(".");
        for (int i = value->exp - 1; i >= 0; i--)
            printf("%d", value->mas[i]);
    }
    printf("\n");
}

void add_element(number *object, unsigned char value) {
    if (object->current_count < object->size) {
        object->mas[object->current_count] = value;
        object->current_count += 1;
    } else {
        object->mas = (unsigned char *) realloc(object->mas, sizeof(unsigned char) * object->size *
                                                             2);     // Увеличение размера массива в 2 раза с сохранением содержимого
        object->mas[object->current_count] = value;
        object->current_count += 1;
        object->size *= 2;
    }
//
}

number plus(number *value1, number *value2) {
    number a, b;
    number result = init();

    if ((value1->current_count - value1->exp) > (value2->current_count - value2->exp)) {
        a = copy(value1);
        b = copy(value2);
    } else {
        a = copy(value2);
        b = copy(value1);
    }

    int e_max = _max(a.exp, b.exp); //приведение к общему количеству дробных цифр
    if (e_max > a.exp) {
        number prom = init();
        for (int i = 0; i < e_max - a.exp; ++i) {
            add_element(&prom, 0);
        }
        for (int i = 0; i < a.current_count; ++i) {
            add_element(&prom, a.mas[i]);
        }
        prom.exp = e_max;
        a = prom;
    } else if (e_max > b.exp) {
        number prom = init();
        for (int i = 0; i < e_max - b.exp; ++i) {
            add_element(&prom, 0);
        }
        for (int i = 0; i < b.current_count; ++i) {
            add_element(&prom, b.mas[i]);
        }
        prom.exp = e_max;
        b = prom;
    }

    char razr = 0;
    for (int i = 0; i < a.current_count; i++) {
        if (i < b.current_count) {
            if (a.mas[i] + b.mas[i] + razr > 9) {
                add_element(&result, a.mas[i] + b.mas[i] + razr - 10);
                razr = 1;
            } else {
                add_element(&result, a.mas[i] + b.mas[i] + razr);
                razr = 0;
            }
        } else {
            if (razr == 1) {
                if (a.mas[i] + razr > 9) {
                    add_element(&result, a.mas[i] + razr - 10);
                    razr = 1;
                } else {
                    add_element(&result, a.mas[i] + razr);
                    razr = 0;
                }
            } else {
                add_element(&result, a.mas[i]);
            }
        }
    }
    if (razr == 1) {
        add_element(&result, razr);
        razr = 0;
    }
    result.exp = e_max;

   // _print(&result);

    result = normalize(&result);
    return result;
}

number minus(number *value1, number *value2) {
    number a, b;
    number result = init();

    if ((value1->current_count - value1->exp) > (value2->current_count - value2->exp)) {
        a = copy(value1);
        b = copy(value2);
    } else {
        result.negative *= -1;
        a = copy(value2);
        b = copy(value1);
    }

    int e_max = _max(a.exp, b.exp); //приведение к общему количеству дробных цифр
    if (e_max > a.exp) {
        number prom = init();
        for (int i = 0; i < e_max - a.exp; ++i) {
            add_element(&prom, 0);
        }
        for (int i = 0; i < a.current_count; ++i) {
            add_element(&prom, a.mas[i]);
        }
        prom.exp = e_max;
        a = prom;
    } else if (e_max > b.exp) {
        number prom = init();
        for (int i = 0; i < e_max - b.exp; ++i) {
            add_element(&prom, 0);
        }
        for (int i = 0; i < b.current_count; ++i) {
            add_element(&prom, b.mas[i]);
        }
        prom.exp = e_max;
        b = prom;
    }

    char razr = 0;
    for (int i = 0; i < a.current_count; i++) {
        if (i < b.current_count) {
            if (a.mas[i] - b.mas[i] - razr < 0) {
                add_element(&result, a.mas[i] - b.mas[i] - razr + 10);
                razr = 1;
            } else {
                add_element(&result, a.mas[i] - b.mas[i] - razr);
                razr = 0;
            }
        } else {
            if (razr == 1) {
                if (a.mas[i] - razr < 0) {
                    add_element(&result, a.mas[i] - razr + 10);
                    razr = 1;
                } else {
                    add_element(&result, a.mas[i] - razr);
                    razr = 0;
                }
            } else {
                add_element(&result, a.mas[i]);
            }
        }
    }

    if (razr == 1) {
        number new = init();
        for (int i = 0; i < result.current_count; i++)
            add_element(&new, 0);
        add_element(&new, 1);
        result = minus(&new, &result);
        result.negative *= -1;
        razr = 0;
    }
    result.exp = e_max;
    result = normalize(&result);
    return result;
}

//number int_to_number(int value) {
//    number result = init();
//    int ostatok;
//    while (value > 0) {
//        ostatok = value % 10;
//        add_element(&result, ostatok);
//        value /= 10;
//    }
//    if (result.current_count == 0)
//        add_element(&result, 0);
//    return result;
//}

//int number_to_int(number *value) {
//    int result = 0;
//    int deg = 1;
//    for (int i = 0; i < value->current_count; i++) {
//        result += value->mas[i] * deg;
//        deg *= 10;
//    }
//    if (value->negative == -1)
//        result *= -1;
//    return result;
//}
