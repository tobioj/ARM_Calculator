#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "mathfunctions.h"
#include "mathprompts.h"

binary_operation math_op_add_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "add", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "add(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers and adds them together. The numbers\n"
        "  can be positive or negative, but the end result must not exceed\n"
        "  -2147483648 or 2147483647.\n\n"
        "  Type \"add\" and then press enter. You will then be prompted for each\n"
        "  number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = add;

    return mathop;
}

binary_operation math_op_subtract_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "subtract", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "subtract(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers and subtracts them. The numbers can\n"
        "  be positive or negative, but the end result must not exceed\n"
        "  -2147483648 or 2147483647.\n\n"
        "  Type \"subtract\" and then press enter. You will then be prompted for\n"
        "  each number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = subtract;

    return mathop;
}

binary_operation math_op_multiply_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "multiply", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "multiply(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers and multiplies them. The numbers can\n"
        "  be positive or negative, but the end result must not exceed\n"
        "  -2147483648 or 2147483647.\n\n"
        "  Type \"multiply\" and then press enter. You will then be prompted for\n"
        "  each number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = multiply;

    return mathop;
}

binary_operation math_op_divide_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "divide", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "divide(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers and divides them. The numbers can\n"
        "  be positive or negative, but the end result must not exceed\n"
        "  -2147483648 or 2147483647.\n\n"
        "  Type \"divide\" and then press enter. You will then be prompted for\n"
        "  each number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = divide;

    return mathop;
}

binary_operation math_op_exponent_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "exponent", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "exponent(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers.\n\n"
        "  The first number is the base. The second number is the exponent.\n\n"
        "  The end result must not exceed -2147483648 or 2147483647.\n\n"
        "  Type \"exponent\" and then press enter. You will then be prompted for\n"
        "  each number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = exponent;

    return mathop;
}

binary_operation math_op_sum_init(void)
{
    binary_operation mathop;
    strncpy(mathop.name, "sum", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "sum(a, b)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for two numbers.\n\n"
        "  Sums all of the digits between the two numbers, including the two\n"
        "  numbers themselves.\n\n"
        "  The end result must not exceed -2147483648 or 2147483647.\n\n"
        "  Type \"sum\" and then press enter. You will then be prompted for\n"
        "  each number separately."
    , MATH_OP_INFO_SIZE);
    mathop.operation = sum;

    return mathop;
}

unary_operation math_op_bitcount_init(void)
{
    unary_operation mathop;
    strncpy(mathop.name, "bitcount", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "bitcount(n)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for a single number. The number can be positive or\n"
        "  negative, but the end result of the sum must not exceed -2147483648 \n"
        "  or 2147483647.\n\n"
        "  Type \"bitcount\" and then press enter. You will then be prompted the\n"
        "  number."
    , MATH_OP_INFO_SIZE);
    mathop.operation = bitcount;

    return mathop;
}

unary_operation math_op_factorial_init(void)
{
    unary_operation mathop;
    strncpy(mathop.name, "factorial", MATH_OP_NAME_SIZE);
    strncpy(mathop.usage, "factorial(n)", MATH_OP_USAGE_SIZE);
    strncpy(mathop.info,
        "  Prompts the user for a single number. The number can be positive or\n"
        "  and must not be greater than or equal to 13.\n\n"
        "  Type \"factorial\" and then press enter. You will then be prompted the\n"
        "  number."
    , MATH_OP_INFO_SIZE);
    mathop.operation = factorial;

    return mathop;
}

void prompt_binary_operation(char *buffer, int buffersize, binary_operation mathop)
{
    int32_t first, second;
    int32_t result;
    bool success;

    // Get input for first integer
    first = get_input_int32("Please enter the first integer", buffer, buffersize);
    sscanf(buffer, "%i", &first);

    // // Get input for second integer
    second = get_input_int32("Please enter the second integer", buffer, buffersize);
    sscanf(buffer, "%i", &second);

    success = mathop.operation(&result, first, second);

    if (success == 0) {
        printf("The result is: %i\n", result);
    } else if (success != 0) {
        printf("Either input values or the resulting value was too large, please\n"
               "try again.\n\n");
    }
}

void prompt_unary_operation(char *buffer, int buffersize, unary_operation mathop)
{
    int32_t first;
    int32_t result;
    bool success;

    // Get input for first integer
    first = get_input_int32("Please enter an integer", buffer, buffersize);
    sscanf(buffer, "%i", &first);

    success = mathop.operation(&result, first);

    if (success == 0) {
        printf("The result is: %i\n", result);
    } else if (success != 0) {
        printf("Either the input value or the resulting valuewas too large,\n"
               "please try again.\n\n");
    }
}

void prompt_subtract(char *buffer)
{
    int32_t first, second;
    int32_t result;
    bool success;

    // Get input for first integer
    first = get_input_int32("Please enter the first integer", buffer);
    sscanf(buffer, "%i", &first);

    // // Get input for second integer
    second = get_input_int32("Please enter the second integer", buffer);
    sscanf(buffer, "%i", &first);

    success = subtract(&result, first, second);

    if (success == 0) {
        printf("The result is: %i\n", result);
    } else if (success != 0) {
        printf("One of the values was too large, please try again.\n\n");
    }
}