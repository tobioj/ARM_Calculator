.syntax unified
.section .text

.global exponent_asm

@ --------------------------------------------------------
@ int32_t exponent(int32_t *result, int32_t a, int32_t b);
@ --------------------------------------------------------

exponent_asm:
    push {r4, r5, lr}
    mov r4, r1
    mov r5, #1
    b 1f

    @ Multiplication loop
1:
    cmp r5, r2
    mullt r4, r4, r1
    addlt r5, #1
    blt 1b
    bge 2f

    @ Continue after multiplication loop
    @ Store final results
2:
    str r4, [r0]
    mov r0, #0

exponent_end:
    pop {r4, r5, pc}