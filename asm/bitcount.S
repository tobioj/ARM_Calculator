.syntax unified
.section .text

.global bitcount

@ ----------------------------------------------
@ int32_t bitcount(int32_t *result, int32_t a);
@ ----------------------------------------------

bitcount:
    push {r4-r8, lr}

    @ Initialize values:
    @ r4 = "a" argument
    @ r5 = counter bitmask
    @ r6 = mask used to check if there was a bit in r4
    @ r7 = bit counter
    @ r8 = loop counter
    mov r4, r1
    mov r5, #1
    mov r6, #0
    mov r7, #0
    mov r8, #0
    b 1f

    @ Main loop to check for bits
1:
    @ r5 provides a bitmask to see if the bit in r4 is a 1
    @ Check against r4 and store the result in r6
    and r6, r5, r4

    @ Compare r6 with the bitmask. If a 1 ended up in r6
    @ then we know that there was a bit there.
    cmp r5, r6

    @ Increment our bit counter by one if r5 == r6
    addeq r7, #1

    @ Shift the bitmask to the left to check the next bit
    lsl r5, 0x1

    @ Loop counter - 32 bits is the maximum number of bits we can
    @ check for
    add r8, #1
    cmp r8, #32
    blt 1b
    bge bitcount_end

bitcount_end:
    str r7, [r0]
    mov r0, #0
    pop {r4-r8, pc}