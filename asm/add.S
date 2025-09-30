.syntax unified
.section .text

.global add

@ ---------------------------------------------------
@ int32_t add(int32_t *result, int32_t a, int32_t b);
@ ---------------------------------------------------

add:
    push {r4, r5, lr}

    @ Add a and b, store in r4
    @ r4 = a + b
    add r4, r1, r2

    @ Set *result in the spot r0 is pointing to
    str r4, [r0]

    @ Check: (b >= 0)
    @ If yes, check: a > MAX_INT - b
    @ If no, check: a < MIN_INT - b
    @ Returns -1 if there is an overflow or underflow
    cmp r2, #0
    bge 1f
    blt 2f

1:
    @ Used to check for overflow
    @ r5 = MAX_INT - b
    ldr r5, =#0x7fffffff
    sub r5, r2

    @ Check: a > MAX_INT - b
    cmp r1, r5 
    movgt r0, #-1
    movle r0, #0
    b end

2:
    @ Used to check for overflow
    @ r5 = MAX_INT - b
    ldr r5, =#0x80000000
    sub r5, r2

    @ Check: a < MIN_INT - b    
    cmp r1, r5
    movlt r0, #-1
    movge r0, #0
    b end

end:
    pop {r4, r5, pc}