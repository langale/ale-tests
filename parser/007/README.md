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

- `400`: `<` and `<=`
- `401`: `<` and `<=` and `<`
- `402`: `<=` and `<` and `<=`

- `403`: `>` and `>=`
- `404`: `>` and `>=` and `>`
- `405`: `>=` and `>` and `>=`

Alternating-direction comparison operators

- `410`: `<` and `>`
- `411`: `<` and `>` and `<`
- `412`: `<=` and `>=`
- `413`: `<=` and `>=` and `<=`

- `420`: `>` and `<`
- `421`: `>` and `<` and `>`
- `422`: `>=` and `<=`
- `423`: `>=` and `<=` and `>=`

Comparison and (in)equality operators

- `430`: `==` and `<` and `==`
- `431`: `<` and `==` and `<`
- `432`: `==` and `<=` and `==`
- `433`: `<=` and `==` and `<=`
- `434`: `==` and `>` and `==`
- `435`: `>` and `==` and `>`
- `436`: `==` and `>=` and `==`
- `437`: `>=` and `==` and `>=`

- `440`: `!=` and `<` and `!=`
- `441`: `<` and `!=` and `<`
- `442`: `!=` and `<=` and `!=`
- `443`: `<=` and `!=` and `<=`
- `444`: `!=` and `>` and `!=`
- `445`: `>` and `!=` and `>`
- `446`: `!=` and `>=` and `!=`
- `447`: `>=` and `!=` and `>=`

- `450`: `==` and `!=` and `==`
- `451`: `!=` and `==` and `!=`

## Combination of comparison operators in parenthesized expressions:

Same-direction comparison operators

- `500`: `<` and `<=`
- `501`: `<` and `<=` and `<`
- `502`: `<=` and `<` and `<=`

- `503`: `>` and `>=`
- `504`: `>` and `>=` and `>`
- `505`: `>=` and `>` and `>=`

Alternating-direction comparison operators

- `510`: `<` and `>`
- `511`: `<` and `>` and `<`
- `512`: `<=` and `>=`
- `513`: `<=` and `>=` and `<=`

- `520`: `>` and `<`
- `521`: `>` and `<` and `>`
- `522`: `>=` and `<=`
- `523`: `>=` and `<=` and `>=`

Comparison and (in)equality operators

- `530`: `==` and `<` and `==`
- `531`: `<` and `==` and `<`
- `532`: `==` and `<=` and `==`
- `533`: `<=` and `==` and `<=`
- `534`: `==` and `>` and `==`
- `535`: `>` and `==` and `>`
- `536`: `==` and `>=` and `==`
- `537`: `>=` and `==` and `>=`

- `540`: `!=` and `<` and `!=`
- `541`: `<` and `!=` and `<`
- `542`: `!=` and `<=` and `!=`
- `543`: `<=` and `!=` and `<=`
- `544`: `!=` and `>` and `!=`
- `545`: `>` and `!=` and `>`
- `546`: `!=` and `>=` and `!=`
- `547`: `>=` and `!=` and `>=`

- `550`: `==` and `!=` and `==`
- `551`: `!=` and `==` and `!=`
