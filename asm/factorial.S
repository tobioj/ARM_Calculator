.syntax unified
.section .text

.global factorial
factorial:
	push {r4, r5, r6, lr}

	@ Check for 0! = 1
	cmp r1, #0
	beq 1f
	bne 2f

	@ Go here if 0!
1:
	mov r1, #1
	str r1, [r0]
	mov r0, #0
	b factorial_end

	@ Continue here if not 0!
2:
	@ Check if >= 13!
	cmp r1, #13
	bge 1f
	blt 2f

	@ Handle >= 13!
1:
	ldr r1, =#0x7fffffff
	str r1, [r0]
	mov r0, #-1
	b factorial_end

	@ Continue as normal
2:
	mov r6, r0
	mov r4, r1			@ store value in R4

	cmp r4, #1			@ base case
	movgt r5, r1
	subgt r5, #1
	movle r5, #1

	mov r1, r5
	blgt factorial		@ R4 * R5 = R4 * (R4 - 1)

	mul r1, r4
    str r1, [r6]
	mov r0, #0

factorial_end:
	pop {r4, r5, r6, pc}