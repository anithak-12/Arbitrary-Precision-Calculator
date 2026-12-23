# Arbitrary Precision Calculator

Performs arithmetic on integers too large for built-in C types, using doubly linked lists.

## Operations
Addition, subtraction, multiplication, division and modulus, including negative numbers

## Build and run
```
gcc main_cf4076.c functions.c operation.c validation_1.c -o calc
./calc 123456789012345678901234567890 + 987654321
```

Use `x` for multiplication, because the shell treats `*` specially.
