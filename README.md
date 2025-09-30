# CPSC 231 - Final Project
## C-Calculator 
- School : UNBC
- Student: Oluwatobi Ojulari
- Student ID: 230150319

## Highlights ##

Key features:

- Handles signed integers (both positive and negative) for add, subtract, multiply, divide, and sum. bitcount works for all integers as expected. Factorials are restricted to non-negative numbers.

- Most error handling and overflow checks (e.g., divide by zero) are implemented in assembly. Each function returns 0 on success or -1 if an error occurs. Initially, I planned to differentiate errors using an enum, but ran out of time and energy.

- Exponentiation is the only function where error checking is done in C. Implementing bounds checking in assembly would require calculating an n-th root of MAX32_INT, which was overly complicated.

- Used fgets instead of scanf to avoid potential buffer overflow issues.

## Building and Running ##

You can run the program directly:
./main

Or build the project from scratch using:
./build.sh


## How to Use ##

The CCC supports the following commands:
   Type `help` or `info` for a more detailed description
- help
- info <command>
- add
- subtract
- multiply
- divide
- sum
- bitcount
- factorial


## User Interface ##

The interface is simple:

![User Interface](user-interface.png "User Interface")

## Math Functions in Assembly ##

Here was a screenshot of some early tests running the assebly functions:

![Math Operations](math-assembly.png "Math Operations")

## Tests in Final Version ##

![Math Operations](tests.png "Tests")