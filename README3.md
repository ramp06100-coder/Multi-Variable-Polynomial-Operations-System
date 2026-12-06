# Multi-Variable Polynomial Operation System

A C program that represents and adds multi-variable polynomials (in `x`, `y`, `z`) using a **2D array**.

## DSA Concepts Used

- **2D Array** – each row stores one term of the polynomial
- **Polynomial Representation** – coefficient + powers of x, y, z
- **Polynomial Addition** – like terms (same powers) are combined

## How a Polynomial is Stored

Each row = one term. Columns: `[coefficient, power of x, power of y, power of z]`

Example: `5x^2y + 3xz^2 - 7`

| Coeff | x | y | z |
|-------|---|---|---|
| 5     | 2 | 1 | 0 |
| 3     | 1 | 0 | 2 |
| -7    | 0 | 0 | 0 |

## Features

- Menu-driven program
- Input two polynomials with up to 50 terms each
- Like terms in the same polynomial are auto-combined
- Terms with zero coefficient are removed
- Terms sorted in descending order of powers
- Clean display (e.g. `7x^2y + 3xz^2 + 4x`)
- Shows result in 2D array (table) form

## Algorithm (Addition)

1. Create an empty result polynomial.
2. Insert every term of P1 into the result.
3. Insert every term of P2: if a term with the same powers already exists, add the coefficients; otherwise append a new row.
4. Remove terms whose coefficient became 0.
5. Sort the terms and display.

**Time complexity:** O((m + n) · k) for the search, plus O(k²) for sorting, where m, n are the term counts and k is the result size.

## How to Run

```bash
gcc main.c -o polynomial
./polynomial
```

## Sample Run

```
P1      = 5x^2y + 3xz^2 - 7
P2      = 2x^2y + 4x + 7
P1 + P2 = 7x^2y + 3xz^2 + 4x
```

## Future Scope

- Polynomial subtraction and multiplication
- Evaluating a polynomial for given values of x, y, z
- Linked list based representation
