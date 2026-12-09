
# Simple Calculator

A menu-based calculator written in C.

## Operations
- 1: Addition
- 2: Subtraction
- 3: Multiplication
- 4: Division
- 0: Quit

## Compile
Run this command inside the simple-calculator directory:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 calculator.c -o calculator
```

## Run
```bash
./calculator
```

Choose an operation, then enter two numbers separated by a space.
The menu repeats until you choose 0.

## Numeric behavior
Operands use double, so decimal numbers are supported.
Results are displayed using %g.

## Validation and limitations
- Menu integers outside 0 to 4 display Invalid choice.
- Division by zero displays an error and returns to the menu.
- Failed numeric input ends the program with exit status 1.
- Full validation of mixed input such as 1abc is not supported.
