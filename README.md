# oovaluator

Small C++ CLI that parses and evaluates arithmetic expressions made of:

- positive integers
- `+`
- `-`
- parentheses

The program uses:

- a `Number` class
- an `Operation` class
- an `Expression` class
- a `parse` function

No subclasses are used in the design.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/oovaluator
```
