# Tests for arithmetic expressions with variable identifiers

| variables | subscripted | sequences | test |
|-----------|-------------|-----------|------|
| x         |             |           | 0xy  |
|           | x           |           | 1xy  |
| x         | x           |           | 2xy  |
|           |             | x         | 3xy  |
| x         |             | x         | 4xy  |
|           | x           | x         | 5xy  |
| x         | x           | x         | 6xy  |

Only variables

- `000`: addition of variables and literals
- `001`: subtraction of variables and literals
- `002`: multiplication of variables and literals
- `003`: division of variables and literals
- `004`: exponentiation of variables and literals
- `005`: modulus of variables and literals

- `010`: parenthesized expressions of addition of variables and literals
- `011`: parenthesized expressions of subtraction of variables and literals
- `012`: parenthesized expressions of multiplication of variables and literals
- `013`: parenthesized expressions of division of variables and literals
- `014`: parenthesized expressions of exponentiation of variables and literals
- `015`: parenthesized expressions of modulus of variables and literals

Only subscripted variables

- `100`: addition of subscripted variables and literals
- `101`: subtraction of subscripted variables and literals
- `102`: multiplication of subscripted variables and literals
- `103`: division of subscripted variables and literals
- `104`: exponentiation of subscripted variables and literals
- `105`: modulus of subscripted variables and literals

- `110`: parenthesized expressions of addition of subscripted variables and literals
- `111`: parenthesized expressions of subtraction of subscripted variables and literals
- `112`: parenthesized expressions of multiplication of subscripted variables and literals
- `113`: parenthesized expressions of division of subscripted variables and literals
- `114`: parenthesized expressions of exponentiation of subscripted variables and literals
- `115`: parenthesized expressions of modulus of subscripted variables and literals

Subscripted variables and variables

- `200`: addition of subscripted variables, variables and literals
- `201`: subtraction of subscripted variables, variables and literals
- `202`: multiplication of subscripted variables, variables and literals
- `203`: division of subscripted variables, variables and literals
- `204`: exponentiation of subscripted variables, variables and literals
- `205`: modulus of subscripted variables, variables and literals

- `210`: parenthesized expressions of addition of subscripted variables, variables and literals
- `211`: parenthesized expressions of subtraction of subscripted variables, variables and literals
- `212`: parenthesized expressions of multiplication of subscripted variables, variables and literals
- `213`: parenthesized expressions of division of subscripted variables, variables and literals
- `214`: parenthesized expressions of exponentiation of subscripted variables, variables and literals
- `215`: parenthesized expressions of modulus of subscripted variables, variables and literals

Only sequences

- `300`: addition of sequences and literals
- `301`: subtraction of sequences and literals
- `302`: multiplication of sequences and literals
- `303`: division of sequences and literals
- `304`: exponentiation of sequences and literals
- `305`: modulus of sequences and literals

- `310`: parenthesized expressions of addition of sequences and literals
- `311`: parenthesized expressions of subtraction of sequences and literals
- `312`: parenthesized expressions of multiplication of sequences and literals
- `313`: parenthesized expressions of division of sequences and literals
- `314`: parenthesized expressions of exponentiation of sequences and literals
- `315`: parenthesized expressions of modulus of sequences and literals

Sequences and variables

- `400`: addition of sequences, variables and literals
- `401`: subtraction of sequences, variables and literals
- `402`: multiplication of sequences, variables and literals
- `403`: division of sequences, variables and literals
- `404`: exponentiation of sequences, variables and literals
- `405`: modulus of sequences, variables and literals

- `410`: parenthesized expressions of addition of sequences, variables and literals
- `411`: parenthesized expressions of subtraction of sequences, variables and literals
- `412`: parenthesized expressions of multiplication of sequences, variables and literals
- `413`: parenthesized expressions of division of sequences, variables and literals
- `414`: parenthesized expressions of exponentiation of sequences, variables and literals
- `415`: parenthesized expressions of modulus of sequences, variables and literals

Sequences and subscripted variables

- `500`: addition of sequences, subscripted variables and literals
- `501`: subtraction of sequences, subscripted variables and literals
- `502`: multiplication of sequences, subscripted variables and literals
- `503`: division of sequences, subscripted variables and literals
- `504`: exponentiation of sequences, subscripted variables and literals
- `505`: modulus of sequences, subscripted variables and literals

- `510`: parenthesized expressions of addition of sequences, subscripted variables and literals
- `511`: parenthesized expressions of subtraction of sequences, subscripted variables and literals
- `512`: parenthesized expressions of multiplication of sequences, subscripted variables and literals
- `513`: parenthesized expressions of division of sequences, subscripted variables and literals
- `514`: parenthesized expressions of exponentiation of sequences, subscripted variables and literals
- `515`: parenthesized expressions of modulus of sequences, subscripted variables and literals

Sequences, subscripted variables and subscripted variables

- `600`: addition of sequences, subscripted variables, variables and literals
- `601`: subtraction of sequences, subscripted variables, variables and literals
- `602`: multiplication of sequences, subscripted variables, variables and literals
- `603`: division of sequences, subscripted variables, variables and literals
- `604`: exponentiation of sequences, subscripted variables, variables and literals
- `605`: modulus of sequences, subscripted variables, variables and literals

- `610`: parenthesized expressions of addition of sequences, subscripted variables, variables and literals
- `611`: parenthesized expressions of subtraction of sequences, subscripted variables, variables and literals
- `612`: parenthesized expressions of multiplication of sequences, subscripted variables, variables and literals
- `613`: parenthesized expressions of division of sequences, subscripted variables, variables and literals
- `614`: parenthesized expressions of exponentiation of sequences, subscripted variables, variables and literals
- `615`: parenthesized expressions of modulus of sequences, subscripted variables, variables and literals

Arithmetic operators with simple sequences

- `700`: addition (`+`) of two sequences
- `701`: subtraction (`-`) of two sequences
- `702`: multiplication (`*`) of two sequences
- `703`: division (`/`) of two sequences
- `704`: exponentiation (`^`) of two sequences
- `705`: modulus (`%`) of two sequences

Arithmetic operators with simple sequences in parenthesized expressions

- `710`: addition (`+`) of two sequences
- `711`: subtraction (`-`) of two sequences
- `712`: multiplication (`*`) of two sequences
- `713`: division (`/`) of two sequences
- `714`: exponentiation (`^`) of two sequences
- `715`: modulus (`%`) of two sequences

Arithmetic operators with double sequences

- `720`: addition (`+`) of two sequences
- `721`: subtraction (`-`) of two sequences
- `722`: multiplication (`*`) of two sequences
- `723`: division (`/`) of two sequences
- `724`: exponentiation (`^`) of two sequences
- `725`: modulus (`%`) of two sequences

Arithmetic operators with double sequences in parenthesized expressions

- `730`: addition (`+`) of two sequences
- `731`: subtraction (`-`) of two sequences
- `732`: multiplication (`*`) of two sequences
- `733`: division (`/`) of two sequences
- `734`: exponentiation (`^`) of two sequences
- `735`: modulus (`%`) of two sequences
