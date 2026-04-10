# Tests for variable sequences with arithmetic expressions

## Simple sequences (arrays)

Single operator

- `00x`: arithmetic operators (main) with element-wise arithmetic operators
- `01x`: arithmetic operators (main) with element-wise comparison operators
- `02x`: comparison operators (main) with element-wise arithmetic operators
- `03x`: comparison operators (main) with element-wise comparison operators

Double operator

- `10x`: main: arithmetic, op: arithmetic, sub: arithmetic
- `11x`: main: arithmetic, op: arithmetic, sub: comparison
- `12x`: main: arithmetic, op: comparison, sub: arithmetic
- `13x`: main: arithmetic, op: comparison, sub: comparison

- `14x`: main: comparison, op: arithmetic, sub: arithmetic
- `15x`: main: comparison, op: arithmetic, sub: comparison
- `16x`: main: comparison, op: comparison, sub: arithmetic
- `17x`: main: comparison, op: comparison, sub: comparison

## Nested sequences (matrices)

- `20x`: arithmetic operators (main) with element-wise arithmetic operators

