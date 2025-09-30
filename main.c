#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "main.h"
#include "./c/mathprompts.h"

int main()
{
    bool running = true;
    const uint32_t BUFFER_SIZE = 256;
    char *buffer = malloc(sizeof(char)*BUFFER_SIZE);
    int32_t result = 0;

    // Greet the user.

    printf("\n");
    printf(
        "Conan's Computational Cthulhutron\n"
        "v1.0\n"
        "\n"
        "Options: You can type a command. Type 'help' for a list of all\n"
        "commands.\n"
        "\n"
        "Type 'info <command>' to see information on a specific command.\n"
        "\n"
        "Type 'exit' or 'quit' to exit.\n\n"
    );

    // Create Math Operation structs. These structures are passed into other
    // functions and include the math functions themselves.

    binary_operation addop = math_op_add_init();
    binary_operation subop = math_op_subtract_init();
    binary_operation multop = math_op_multiply_init();
    binary_operation divideop = math_op_divide_init();
    binary_operation exponentop = math_op_exponent_init();
    binary_operation sumop = math_op_sum_init();
    unary_operation bitcountop = math_op_bitcount_init();
    unary_operation factorialop = math_op_factorial_init();

    // Get user input for various commands.

    while (running)
    {
        get_input(buffer, BUFFER_SIZE);
        printf("\n");

        if (strcmp(buffer, "exit") == 0 || strcmp(buffer, "quit") == 0)
        {
            running = false;
        }
        else if (strcmp(buffer, "help") == 0)
        {
            print_help();
        }
        else if (strcmp(buffer, "info add") == 0)
        {
            print_info_binary_op(addop);
        }
        else if (strcmp(buffer, "info subtract") == 0)
        {
            print_info_binary_op(subop);
        }
        else if (strcmp(buffer, "info multiply") == 0)
        {
            print_info_binary_op(multop);
        }
        else if (strcmp(buffer, "info divide") == 0)
        {
            print_info_binary_op(divideop);
        }
        else if (strcmp(buffer, "info exponent") == 0)
        {
            print_info_binary_op(exponentop);
        }
        else if (strcmp(buffer, "info sum") == 0)
        {
            print_info_binary_op(sumop);
        }
        else if (strcmp(buffer, "info bitcount") == 0)
        {
            print_info_unary_op(bitcountop);
        }
        else if (strcmp(buffer, "info factorial") == 0)
        {
            print_info_unary_op(factorialop);
        }
        else if (strcmp(buffer, "info") == 0)
        {
            printf(
                "Please type which command you would like info for:\n"
                "e.g. info add\n\n"
            );
        }
        else if (strcmp(buffer, "add") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, addop);
        }
        else if (strcmp(buffer, "subtract") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, subop);
        }
        else if (strcmp(buffer, "multiply") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, multop);
        }
        else if (strcmp(buffer, "divide") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, divideop);
        }
        else if (strcmp(buffer, "exponent") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, exponentop);
        }
        else if (strcmp(buffer, "sum") == 0)
        {
            prompt_binary_operation(buffer, BUFFER_SIZE, sumop);
        }
        else if (strcmp(buffer, "bitcount") == 0)
        {
            prompt_unary_operation(buffer, BUFFER_SIZE, bitcountop);
        }
        else if (strcmp(buffer, "factorial") == 0)
        {
            prompt_unary_operation(buffer, BUFFER_SIZE, factorialop);
        }
        else if (strcmp(buffer, "test") == 0 || strcmp(buffer, "tests") == 0) {
            run_tests();
        }
        else
        {
            printf("Wasn't able to read input, please try one of the given commands.\n");
        }
    }

    return 0;
}

/**
 * Gets input from the user. Allows programmer to pass a max buffer size to
 * prevent overflow issues.
 * 
 * @param buffer 
 * @param size 
 * @return char* 
 */
char* get_input(char *buffer, int size)
{
    char *ret = fgets(buffer, size, stdin);
    int strsize = strcspn(buffer, "\n");
    buffer[strsize] = '\0';

    return ret;
}

/**
 * Print a list of commands to the user.
 */
void print_help(void)
{
    printf(
        "============\n"
        "  Commands:\n"
        "============\n"
        "\n"
        "After each command you will be prompted to provide a certain number of\n"
        "digits:\n"
        "\n"
        "add:       adds two numbers together\n"
        "subtract:  subtracts two numbers\n"
        "multiply:  multiplies two numbers\n"
        "exponent:  raises a number to a particular exponent\n"
        "division:  performs floor division\n"
        "countbits: given a number, will find the number of bits in the bitwise\n"
        "           representation of the number\n"
        "           e.g. 131 = 0b10000011, so this would return 3\n"
        "sum:       given two numbers, will find the sum of all numbers between\n"
        "           them (all inclusive)\n"
        "factorial: provides the factorial of a given number.\n\n"
    );
}

/**
 * Prints the information for a binary operation.
 * 
 * @param mathop A binary operation struct.
 */
void print_info_binary_op(binary_operation mathop)
{
    const uint32_t MAX_INFO_SIZE = 1024*4;
    char *string = malloc(MAX_INFO_SIZE);

    strcat(string, ""
        "========================\n"
        "  Command Information:\n"
        "========================\n"
        "\n"
        "Command: "
    );
    strcat(string, mathop.usage);
    strcat(string, "\n");
    strcat(string, mathop.info);
    strcat(string, "\n\n");
    
    printf(string);
}

/**
 * Prints the information for a unary operation.
 * 
 * @param mathop A binary operation struct.
 */
void print_info_unary_op(unary_operation mathop)
{
    const uint32_t MAX_INFO_SIZE = 1024*4;
    char *string = malloc(MAX_INFO_SIZE);

    strcat(string, ""
        "========================\n"
        "  Command Information:\n"
        "========================\n"
        "\n"
        "Command: "
    );
    strcat(string, mathop.usage);
    strcat(string, "\n");
    strcat(string, mathop.info);
    strcat(string, "\n\n");
    
    printf(string);
}

/**
 * Check if the given character string a number. Also takes into account that
 * the number could be a hex value.
 * 
 * @param string The string to check
 * @return bool Indicates whether the given characters are a number or not
 */
bool check_str_is_number(char string[])
{
    bool isnumber = true;
    int i = 0;
    while (string[i] != '\0')
    {
        if (isdigit(string[i]) == 0)
        {
            isnumber = false;
        }

        // Account for hex and binary
        if (i == 1 && string[1] == 'x')
        {
            isnumber = true;
        }

        i++;
    }

    return isnumber;
}

/**
 * Converts input to an int32 and checks to ensure input is correct.
 * 
 * @param return_string Reference to the character string to return to.
 * @param buffer The buffer to store input to.
 * @param buffersize Size of the buffer to prevent overflow.
 * @return int32_t Resulting int32 value.
 */
int32_t get_input_int32(char *return_string, char *buffer, int buffersize)
{
    int32_t result = 0;
    bool success = false;
    while (!success)
    {
        printf("%s\n", return_string);
        get_input(buffer, buffersize);
        
        if (check_str_is_number(buffer))
        {
            sscanf(buffer, "%i", &result);
            success = true;
        }
        else if (strcmp(buffer, "quit") == 0 || strcmp(buffer, "exit") == 0)
        {
            exit(0);
        }
        else
        {
            printf("That is not a number, please try again.\n");
        }
    }

    return result;
}

void run_tests(void)
{
    int32_t ret = 0;
    int32_t result = 0;
    int32_t a = 0;
    int32_t b = 0;

    a = 0x100;
    b = 0x199;
    ret = add(&result, a, b);
    printf("0x%x + 0x%x = %i\n", a, b, result);

    a = 0x211999;
    b = 0x9876;
    ret = subtract(&result, a, b);
    printf("0x%x - 0x%x = %i\n", a, b, result);

    a = 0x5;
    b = 0x5;
    ret = exponent(&result, a, b);
    printf("0x%x^0x%x = %i\n", a, b, result);

    a = 0x2004;
    b = 0x5;
    ret = divide(&result, a, b);
    printf("0x%x / 0x%x = %i\n", a, b, result);

    a = 0x12a2f3;
    ret = bitcount(&result, a);
    printf("bitcount(0x%x) = %i\n", a, result);

    a = 10;
    b = 100;
    ret = sum(&result, a, b);
    printf("sum(0x%x, 0x%x) = %i\n", a, b, result);

    a = 0x6;
    ret = factorial(&result, a);
    printf("factorial(0x%x) = %i\n", a, result);
}