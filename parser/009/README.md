# Tests for boolean expressions with double variable sequences

## No literals or variables to the sides

Tests:

- `00x`: tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*}`
  - `000`: `<`
  - `001`: `<=`
  - `002`: `>`
  - `003`: `>=`
  - `004`: `==`
  - `005`: `!=`

where
`C` and `E` are comparison operators,
`D` is the comparison operator that determines the name of the file.

- `01x`: tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*}`
  - `010`: `<`
  - `011`: `<=`
  - `012`: `>`
  - `013`: `>=`
  - `014`: `==`
  - `015`: `!=`

where
`C` and `E` are arithmetic operators,
`D` is the comparison operator that determines the name of the file.

- `02x`: tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*}`
  - `020`: `<`
  - `021`: `<=`
  - `022`: `>`
  - `023`: `>=`
  - `024`: `==`
  - `025`: `!=`

where
`C` and `E` are logical operators,
`D` is the comparison operator that determines the name of the file.
