# Arithmetic expressions test

Simple tests

- `000`: single literals
- `001`: addition of literals
- `002`: subtraction of literals
- `003`: product of literals
- `004`: division of literals
- `005`: expentiation of literals
- `006`: modulus of literals

Parenthesized expressions

- `011`: addition of literals
- `012`: subtraction of literals
- `013`: product of literals
- `014`: division of literals
- `015`: expentiation of literals
- `016`: modulus of literals

Combined operators expressions

- `101`: `+` and `-`
- `102`: `+` and `*`
- `103`: `+` and `/`
- `104`: `+` and `^`
- `105`: `+` and `%`
- `112`: `-` and `*`
- `113`: `-` and `/`
- `114`: `-` and `^`
- `115`: `-` and `%`
- `123`: `*` and `/`
- `124`: `*` and `^`
- `125`: `*` and `%`
- `134`: `/` and `^`
- `135`: `/` and `%`
- `145`: `^` and `%`

Unary operators

- `200`: addition
- `201`: subtraction
- `202`: multiplication
- `203`: division
- `204`: exponentiation
- `205`: modulus

Combined triple operators expressions

- `300`: `+` and `*` and `^`
- `301`: `+` and `*` and `%`
- `302`: `+` and `/` and `^`
- `303`: `+` and `/` and `%`
- `304`: `-` and `*` and `^`
- `305`: `-` and `*` and `%`
- `306`: `-` and `/` and `^`
- `307`: `-` and `/` and `%`

Errors

- `900`: Unexpected operator
- `901`: Unexpected (right) parenthesis

- `910`: Unexpected operator in parenthesized expressions
