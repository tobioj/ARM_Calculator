.syntax unified
.section .text

.global multiply

@ --------------------------------------------------------
@ int substract(int32_t *result, int32_t a, int32_t b);
@ --------------------------------------------------------

multiply:
    push {r4, r5, r6, r7, r8, lr}

    @ Check for underflow.
    @ Multiplication will underflow if one of the values is MIN_INT and one of
    @ the values if -1.
    @
    @ Check:
    @   if ((r1 == MIN_INT && r2 == -1) || (r1 == -1 && r2 == MIN_INT)
    @
    @ Uses r8 as a condition flag.
    @
    @ 1st bit = one of the numbers is MIN_INT
    @ 2nd bit = one of the numbers is -1
    mov r8, #0              @ r8 will be used as a flag to check conditions
    ldr r5, =0x80000000     @ Set r5 = MIN_INT
    cmp r1, r5              @ Check: r1 == MIN_INT
    orreq r8, #0b01
    cmp r2, r5              @ Check: r2 == MIN_INT
    orreq r8, #0b01

    cmp r1, #-1             @ Check: r1 == -1
    orreq r8, 0b10
    cmp r2, #-1             @ Check: r2 == -1
    orreq r8, #0b10
    cmp r8, #0b11
    beq 1f                  @ Go here if underflows
    bne 2f                  @ Continue as normal otherwise

    @ Branch here if underflows
1:
    mov r4, #0
    str r4, [r0]
    mov r0, #-1     @ Return underflow
    b multiply_end

    @ Continue here if does not underflow
2:
    @ Start by checking to see if one or both values are negative.
    @ If only one is negative, store it in a flag so we can apply it to the
    @ result.
    @ We'll do multiplication with positive numbers otherwise.
    mov r8, #0      @ r8 = negative flag, 0 = both positive or both negative
                    @                     1 = only one number is negative

    cmp r1, #0
    movlt r8, #0b01
    neglt r1, r1
    cmp r2, #0
    eorlt r8, #0b01
    neglt r2, r2

    @ r5 = MAX_INT / b
    ldr r5, =#0x7fffffff

    @ Check: a > MAX INT / b
    mov r6, r0      @ Hold the value of *result because divide will overwrite
    mov r7, r1      @ Hold the value of a so we can swap with MAX_INT
    mov r1, r5      @ Swap a for MAX_INT so we can divide

multdivide:
    push {r6, r7}
    bl divide
    pop {r6, r7}

    mov r0, r6      @ Restore the value of *result to r0
    mov r1, r7      @ Restore a to r1
    ldr r5, [r0]    @ Store the division result into r5

    cmp r1, r5
    movgt r7, #-1
    movle r7, #0
    b multiply_store

    @ This branch is checked if (b > 0 or b < 0) && (a != -1 or b != -1)
    @ This allows us to preserve and store our final values.
multiply_store:
    @ Multiply a and b, store in r4
    @ r4 = a * b
    mul r4, r1, r2

    @ Flip sign if negative flag was set 
    cmp r8, #1
    negeq r4, r4

    @ Set *result in the spot r0 is pointing to
    mov r0, r6
    str r4, [r0]
    mov r0, r7
    b multiply_end

multiply_end:
    pop {r4, r5, r6, r7, r8, pc}