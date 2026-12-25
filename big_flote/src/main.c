#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include "date_struct.h"
#include "input.h"
#include "memory_management.h"

int main(void)
{
    number_t *number = NULL;
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    if (input_wrapper(&number, "请输入一个数") != 0 || number == NULL) {
        return 1;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\ninput_wrapper 耗时: %.6f 秒\n", elapsed);
    printf("位数: %llu\n", (unsigned long long)number->len);
    printf("小数位数: %llu\n", (unsigned long long)number->fractional_digits);

    free(number->digits);
    free(number);
    return 0;
}
