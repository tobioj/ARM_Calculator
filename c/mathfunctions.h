#ifndef MATHFUNCTIONS_H
#define MATHFUNCTIONS_H

#include <stdint.h>

int32_t add(int32_t *result, int32_t a, int32_t b);
int32_t subtract(int32_t *result, int32_t a, int32_t b);
int32_t divide(int32_t *result, int32_t a, int32_t b);
int32_t multiply(int32_t *result, int32_t a, int32_t b);
int32_t exponent_asm(int32_t *result, int32_t a, int32_t b);
int32_t exponent(int32_t *result, int32_t a, int32_t b);
int32_t sum(int32_t *result, int32_t a, int32_t b);
int32_t bitcount(int32_t *result, int32_t a);
int32_t factorial(int32_t *result, int32_t a);

#endif