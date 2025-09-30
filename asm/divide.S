.syntax unified
.section .text

.global divide

@ ---------------------------------------------------
@ int32_t divide(int32_t *result, int32_t a, int32_t b);
@ ---------------------------------------------------

divide:
    push {r4, r5, r6, lr}

    mov r4, #0
    mov r5, #0
    mov r6, #0

    @ Check if the divisor is zero:
    cmp r2, #0              @ Check if b = 0
    moveq r4, #0            @ Put 0 into *result
    streq r4, [r0]
    moveq r0, #-1           @ Return -1 indicating an error
    beq division_end

    @ Check for overflow for MIN_INT / -1 <=> MAX_INT / -1
    @ This will result in a zero, so it overflows.
    @ Report a -1 to indicate an error.
    mov r5, #0
    ldr r6, =#0x80000000
    cmp r1, r6
    moveq r5, #0x1
    cmp r2, #-1
    andeq r5, #0x1
    cmp r5, #0x1
    moveq r4, #0
    streq r4, [r0]
    moveq r0, #-1
    beq division_end

    @ Check for other cases where the divisor = 1 or = -1, because then we can
    @ just return the dividend or negate it and return:

    @ Check for d = 1
    cmp r2, #1
    streq r1, [r0]
    moveq r0, #0
    beq division_end

    @ Check for d = -1
    cmp r2, #-1
    moveq r4, r1
    negeq r4, r4
    streq r4, [r0]
    moveq r0, #0
    beq division_end

    @ Check for positive and negative dividend and divisor.
    @ r5 = this flag will indicate if we have two positive values,
    @      two negative values, or some combination of negative and positive
    @      so we can handle division with negatives properly
    @ Also just flips them both over to positive and then we can flip the answer
    @ to the appropriate sign later.
    mov r5, #0
    cmp r1, #0
    eorlt r5, #0x1
    neglt r1, r1
    cmp r2, #0
    eorlt r5, #0x1
    neglt r2, r2

    @ If a < b, then dividend is less than divisor, so we know the answer is
    @ zero in floor division. No point in wasting time trying to compute it.
    @
    @ If a > b, then skip to the next section.
    cmp r1, r2
    movlt r4, #0
    strlt r4, [r0]
    movlt r0, #0
    blt division_end

    b 1f

1:
    @ while(r0 > 0)
    @     a = bq + r
    @ In this case, r1 = r2 * q + r
    @ We will set r4 to be q
    cmp r1, r2
    subgt r1, r2
    addgt r4, #1
    bgt 1b
    blt 2f

2:
    @ Flip answer to negative if negative answer flag (r5) is set
    cmp r5, #1
    negeq r4, r4

    @ Store the quotient into *result and signify operation was successful
    str r4, [r0]
    mov r0, #0
    b division_end

division_end:
    pop {r4, r5, r6, pc}