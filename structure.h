#include <stdio.h>
#include <malloc.h>

//
// Created by Georgul on 02.11.2021.
//

#ifndef INC_256SS_256_STRUCTURE_H
#define INC_256SS_256_STRUCTURE_H

typedef struct
{
    int current_count; // текущее количество элементов
    int size; // реальный размер массива
    char negative; // 1 если число положительное, -1 если отрицательное
    unsigned char *mas; // массив данных
}number;

number init();

int _max(int x, int y);

number normalize(number *value);

void print_number(number *value);

void _print(number *value);

number minus(number *value1, number *value2);

number plus(number *value1, number *value2);

number proizv(number *value1, number *value2);

number proizv_to_digit(number *value1, int value2);

number copy(number *value);

void add_element(number *object, unsigned char value);

number int_to_number(int value);

#endif //INC_256SS_256_STRUCTURE_H
