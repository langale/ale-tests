# Tests for boolean expressions with variable sequences

## Comparison operators with no arithmetic operators

Family `0xx`.

### Single variable sequence tests

Tests, where the expression tested is `a_{*} C ... C b_{*}` where `C` is a comparison operator,
and `*` indicates a series of subcripts.

Tests:

- `000`

### Literals and variable sequence

Tests:

- `01x`: tests with `1 D a_{*} C ... C b_{*}`
  - `010`: `<`
  - `011`: `<=`
  - `012`: `>`
  - `013`: `>=`
  - `014`: `==`
  - `015`: `!=`
- `02x`: tests with `a_{*} C ... C b_{*} D 1`
  - `020`: `<`
  - `021`: `<=`
  - `022`: `>`
  - `023`: `>=`
  - `024`: `==`
  - `025`: `!=`
- `03x`: tests with `1 D a_{*} C ... C b_{*} D 2`
  - `030`: `<`
  - `031`: `<=`
  - `032`: `>`
  - `033`: `>=`
  - `034`: `==`
  - `035`: `!=`
- `04x`: tests with `1 D a_{*} C ... C b_{*} D' 2`
  - `040`: `<`
  - `041`: `<=`
  - `042`: `>`
  - `043`: `>=`
  - `044`: `==`
  - `045`: `!=`

where `C` and `D` are a comparison operators, `D'` is the comparison operator opposite to `D`,
and `*` indicates a series of subcripts.


### Variables and variable sequence tests

Tests:

- `05x`: tests with `v D a_{*} C ... C b_{*}`
  - `050`: `<`
  - `051`: `<=`
  - `052`: `>`
  - `053`: `>=`
  - `054`: `==`
  - `055`: `!=`
- `06x`: tests with `a_{*} C ... C b_{*} D v`
  - `060`: `<`
  - `061`: `<=`
  - `062`: `>`
  - `063`: `>=`
  - `064`: `==`
  - `065`: `!=`
- `07x`: tests with `v D a_{*} C ... C b_{*} D w`
  - `070`: `<`
  - `071`: `<=`
  - `072`: `>`
  - `073`: `>=`
  - `074`: `==`
  - `075`: `!=`
- `08x`: tests with `v D a_{*} C ... C b_{*} D' w`
  - `080`: `<`
  - `081`: `<=`
  - `082`: `>`
  - `083`: `>=`
  - `084`: `==`
  - `085`: `!=`

where `C` and `D` are a comparison operators, `D'` is the comparison operator opposite to `D`,
`v` and `w` are variable literals, subscripted or not, and `*` indicates a series of subcripts.

## Comparison operators with arithmetic operators

Family `1xx`.

### Literals and variable sequence

Tests:

- `11x`: tests with `1 D a_{*} OP ... OP b_{*}`
  - `110`: `<`
  - `111`: `<=`
  - `112`: `>`
  - `113`: `>=`
  - `114`: `==`
  - `115`: `!=`
- `12x`: tests with `a_{*} OP ... OP b_{*} D 1`
  - `120`: `<`
  - `121`: `<=`
  - `122`: `>`
  - `123`: `>=`
  - `124`: `==`
  - `125`: `!=`
- `13x`: tests with `1 D a_{*} OP ... OP b_{*} D 2`
  - `130`: `<`
  - `131`: `<=`
  - `132`: `>`
  - `133`: `>=`
  - `134`: `==`
  - `135`: `!=`
- `14x`: tests with `1 D a_{*} OP ... OP b_{*} D' 2`
  - `140`: `<`
  - `141`: `<=`
  - `142`: `>`
  - `143`: `>=`
  - `144`: `==`
  - `145`: `!=`

where `OP` is an arithmetic operator, `D` is a comparison operator, `D'` is the comparison
operator opposite to `D`, and `*` indicates a series of subcripts.

### Variables and variable sequence tests

Tests:

- `15x`: tests with `v D a_{*} OP ... OP b_{*}`
  - `150`: `<`
  - `151`: `<=`
  - `152`: `>`
  - `153`: `>=`
  - `154`: `==`
  - `155`: `!=`
- `16x`: tests with `a_{*} OP ... OP b_{*} D v`
  - `160`: `<`
  - `161`: `<=`
  - `162`: `>`
  - `163`: `>=`
  - `164`: `==`
  - `165`: `!=`
- `17x`: tests with `v D a_{*} OP ... OP b_{*} D w`
  - `170`: `<`
  - `171`: `<=`
  - `172`: `>`
  - `173`: `>=`
  - `174`: `==`
  - `175`: `!=`
- `18x`: tests with `v D a_{*} OP ... OP b_{*} D' w`
  - `180`: `<`
  - `181`: `<=`
  - `182`: `>`
  - `183`: `>=`
  - `184`: `==`
  - `185`: `!=`

where `OP` is an arithmetic operator, `D` is a comparison operator, `D'` is the comparison
operator opposite to `D`, and `*` indicates a series of subcripts.

## Comparison operators with logical operators

Family `2xx`.

### Single variable sequence tests

Tests, where the expression tested is `a_{*} OP ... OP b_{*}` where `OP` is a logical operator,
and `*` indicates a series of subcripts.

Tests:

- `200`

### Literals and variable sequence

Tests:

- `21x`: tests with `1 D a_{*} OP ... OP b_{*}`
  - `210`: `<`
  - `211`: `<=`
  - `212`: `>`
  - `213`: `>=`
  - `214`: `==`
  - `215`: `!=`
- `22x`: tests with `a_{*} OP ... OP b_{*} D 1`
  - `220`: `<`
  - `221`: `<=`
  - `222`: `>`
  - `223`: `>=`
  - `224`: `==`
  - `225`: `!=`
- `23x`: tests with `1 D a_{*} OP ... OP b_{*} D 2`
  - `230`: `<`
  - `231`: `<=`
  - `232`: `>`
  - `233`: `>=`
  - `234`: `==`
  - `235`: `!=`
- `24x`: tests with `1 D a_{*} OP ... OP b_{*} D' 2`
  - `240`: `<`
  - `241`: `<=`
  - `142`: `>`
  - `243`: `>=`
  - `244`: `==`
  - `245`: `!=`

where `OP` is a logical operator, `D` is a comparison operator, `D'` is the comparison
operator opposite to `D`, and `*` indicates a series of subcripts.

### Variables and variable sequence tests

Tests:

- `25x`: tests with `v D a_{*} OP ... OP b_{*}`
  - `250`: `<`
  - `251`: `<=`
  - `252`: `>`
  - `253`: `>=`
  - `254`: `==`
  - `255`: `!=`
- `26x`: tests with `a_{*} OP ... OP b_{*} D v`
  - `260`: `<`
  - `261`: `<=`
  - `262`: `>`
  - `263`: `>=`
  - `264`: `==`
  - `265`: `!=`
- `27x`: tests with `v D a_{*} OP ... OP b_{*} D w`
  - `270`: `<`
  - `271`: `<=`
  - `272`: `>`
  - `273`: `>=`
  - `274`: `==`
  - `275`: `!=`
- `28x`: tests with `v D a_{*} OP ... OP b_{*} D' w`
  - `280`: `<`
  - `281`: `<=`
  - `282`: `>`
  - `283`: `>=`
  - `284`: `==`
  - `285`: `!=`

where `OP` is an arithmetic operator, `D` is a comparison operator, `D'` is the comparison
operator opposite to `D`, and `*` indicates a series of subcripts.
