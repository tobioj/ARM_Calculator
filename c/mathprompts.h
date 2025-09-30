#ifndef MATHPROMPTS_H
#define MATHPROMPTS_H

#define MATH_OP_NAME_SIZE 32
#define MATH_OP_USAGE_SIZE 1024
#define MATH_OP_INFO_SIZE 1024*4

typedef struct unary_operation {
    char name[MATH_OP_NAME_SIZE];
    char usage[MATH_OP_USAGE_SIZE];
    char info[MATH_OP_INFO_SIZE];
    int32_t (*operation)(int32_t *result, int a);
} unary_operation;

typedef struct binary_operation {
    char name[MATH_OP_NAME_SIZE];
    char usage[MATH_OP_USAGE_SIZE];
    char info[MATH_OP_INFO_SIZE];
    int32_t (*operation)(int32_t *result, int a, int b);
} binary_operation;

binary_operation math_op_add_init(void);
binary_operation math_op_subtract_init(void);
binary_operation math_op_multiply_init(void);
binary_operation math_op_divide_init(void);
binary_operation math_op_exponent_init(void);
binary_operation math_op_sum_init(void);
unary_operation math_op_bitcount_init(void);
unary_operation math_op_factorial_init(void);
void prompt_binary_operation(char *buffer, int buffersize, binary_operation mathop);
void prompt_unary_operation(char *buffer, int buffersize, unary_operation mathop);

#endif