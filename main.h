#ifndef MATHFUNCTIONS_H
#define MATHFUNCTIONS_H

#include <stdint.h>
#include "./c/mathprompts.h"

char* get_input(char *buffer, int size);
void print_help(void);
void print_info_binary_op(binary_operation mathop);
void print_info_unary_op(unary_operation mathop);
bool check_str_is_number(char string[]);
int32_t get_input_int32(char *return_string, char *buffer, int buffersize);
void run_tests(void);

#endif