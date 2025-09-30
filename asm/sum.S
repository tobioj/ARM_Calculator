.syntax unified
.section .text

.global sum

@ ---------------------------------------------------
@ int32_t sum(int32_t *result, int32_t a, int32_t b);
@ ---------------------------------------------------

sum:
    push {r4-r8, r10, lr}
    @ Now do normal stuff
    mov r4, r1
    mov r5, r2

    @ Check if a is greater than b.
    @ We ideally want a less than b.
    @ Otherwise, swap them.
    cmp r4, r5
    beq sum_equal
    bgt sum_swap
    blt 1f

    @ If a == b then the result should be the sum of both
sum_equal:
    mov r4, #0
    add r4, r1
    add r4, r1
    str r4, [r0]
    mov r0, #0
    b sum_end

    @ If a > b, then swap a and b
    @ This branch swaps a and b
sum_swap:
    eor r4, r4
    eor r5, r4
    eor r4, r5
    b 1f

    @ Initialize r6, it will be used to store the final result.
1:
    mov r6, #0
    b 2f

    @ This loops in order to sum the results 
2:
    cmp r4, r5
    add r6, r4
    add r4, #1
    blt 2b
    bge 1f

    @ Overflow check: a < INT_MAX - (sum - 1)
1:
    @ r8 = sum - a
    mov r8, r6
    sub r8, r1

    @ r7 = INT_MAX - (sum - a)
    ldr r7, =#0x7fffffff
    sub r7, r8

    @ Check for overflow
    cmp r1, r7
    bgt overflow_yes
    ble overflow_no

overflow_yes:
    str r6, [r0]
    mov r0, #-1
    b sum_end

overflow_no:
    str r6, [r0]
    mov r0, #0
    b sum_end

sum_end:
    pop {r4-r8, r10, pc}