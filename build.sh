#!/bin/bash

gcc main.c ./c/mathfunctions.c ./c/mathprompts.c ./asm/add.S ./asm/subtract.S ./asm/divide.S ./asm/multiply.S ./asm/exponent_asm.S ./asm/sum.S ./asm/bitcount.S ./asm/factorial.S -lm -o main