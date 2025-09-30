#include <stdio.h>
#include <math.h>
#include "mathfunctions.h"

int32_t exponent(int32_t *result, int32_t a, int32_t b)
{
    int32_t ret = 0;
    if ((float)a < pow((float)INT32_MAX, (float)1/b)) {
        return exponent_asm(result, a, b);
    } else {
        return -1;
    }
}