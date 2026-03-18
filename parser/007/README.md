# Tests for boolean expressions with variable identifiers

## Simple tests

- `000`: single variables
- `001`: only `or` of literals or variables
- `002`: only `and` of literals or variables
- `003`: only `not` of literals or variables

- `010`: comparisons of literals or variables with only `<`
- `011`: comparisons of literals or variables with only `<=`
- `012`: comparisons of literals or variables with only `>`
- `013`: comparisons of literals or variables with only `>=`
- `014`: comparisons of literals or variables with only `==`
- `015`: comparisons of literals or variables with only `!=`

## Parenthesized expressions

- `100`: single variables
- `101`: only `or` of literals or variables
- `102`: only `and` of literals or variables
- `103`: only `not` of literals or variables 

- `110`: comparisons of literals or variables with only `<`
- `111`: comparisons of literals or variables with only `<=`
- `112`: comparisons of literals or variables with only `>`
- `113`: comparisons of literals or variables with only `>=`
- `114`: comparisons of literals or variables with only `==`
- `115`: comparisons of literals or variables with only `!=`

## Combined operators

- `200`: `and` or `or`
- `201`: `and` or `not`
- `202`: `and` or `<`
- `203`: `and` or `<=`
- `204`: `and` or `>`
- `205`: `and` or `>=`
- `206`: `and` or `==`
- `207`: `and` or `!=`

- `211`: `or` or `not`
- `212`: `or` or `<`
- `213`: `or` or `<=`
- `214`: `or` or `>`
- `215`: `or` or `>=`
- `216`: `or` or `==`
- `217`: `or` or `!=`

## Boolean expressions or arithmetic expressions

- `300`: `and` or `<`
- `301`: `and` or `<=`
- `302`: `and` or `>`
- `303`: `and` or `>=`
- `304`: `and` or `==`
- `305`: `and` or `!=`

- `310`: `or` or `<`
- `311`: `or` or `<=`
- `312`: `or` or `>`
- `313`: `or` or `>=`
- `314`: `or` or `==`
- `315`: `or` or `!=`

## Combination of comparison operators:

Same-direction comparison operators

x- `400`: `<` and `<=`
x- `401`: `<` and `<=` and `<`
x- `402`: `<=` and `<` and `<=`

x- `403`: `>` and `>=`
x- `404`: `>` and `>=` and `>`
x- `405`: `>=` and `>` and `>=`

Alternating-direction comparison operators

x- `410`: `<` and `>`
x- `411`: `<` and `>` and `<`
x- `412`: `<=` and `>=`
x- `413`: `<=` and `>=` and `<=`

x- `420`: `>` and `<`
x- `421`: `>` and `<` and `>`
x- `422`: `>=` and `<=`
x- `423`: `>=` and `<=` and `>=`

Comparison and (in)equality operators

x- `430`: `==` and `<` and `==`
x- `431`: `<` and `==` and `<`
x- `432`: `==` and `<=` and `==`
x- `433`: `<=` and `==` and `<=`
x- `434`: `==` and `>` and `==`
x- `435`: `>` and `==` and `>`
x- `436`: `==` and `>=` and `==`
x- `437`: `>=` and `==` and `>=`

x- `440`: `!=` and `<` and `!=`
- `441`: `<` and `!=` and `<`
x- `442`: `!=` and `<=` and `!=`
- `443`: `<=` and `!=` and `<=`
x- `444`: `!=` and `>` and `!=`
- `445`: `>` and `!=` and `>`
x- `446`: `!=` and `>=` and `!=`
- `447`: `>=` and `!=` and `>=`

x- `450`: `==` and `!=` and `==`
x- `451`: `!=` and `==` and `!=`
