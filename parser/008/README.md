# Tests for boolean expressions with variable sequences

## Comparison operators `C` with comparison operators `D`

Family `0xx`.

### Single variable sequence tests

Tests, where the expression tested is `a_{*} D ... D b_{*}` where `D` is a comparison operator,
and `*` indicates a series of subcripts.

Tests:

- `000`

### Literals and variable sequence

Tests:

- `01x`: tests with `1 C a_{*} D ... D b_{*}`
  - `010`: `<`
  - `011`: `<=`
  - `012`: `>`
  - `013`: `>=`
  - `014`: `==`
  - `015`: `!=`
- `02x`: tests with `a_{*} D ... D b_{*} C 1`
  - `020`: `<`
  - `021`: `<=`
  - `022`: `>`
  - `023`: `>=`
  - `024`: `==`
  - `025`: `!=`
- `03x`: tests with `1 C a_{*} D ... D b_{*} C 2`
  - `030`: `<`
  - `031`: `<=`
  - `032`: `>`
  - `033`: `>=`
  - `034`: `==`
  - `035`: `!=`
- `04x`: tests with `1 C a_{*} D ... D b_{*} C' 2`
  - `040`: `<`
  - `041`: `<=`
  - `042`: `>`
  - `043`: `>=`
  - `044`: `==`
  - `045`: `!=`

where `C` and `D` are a comparison operators, `C'` is the comparison operator opposite to `C`,
and `*` indicates a series of subcripts.

### Variables and variable sequence tests

Tests:

- `05x`: tests with `v C a_{*} D ... D b_{*}`
  - `050`: `<`
  - `051`: `<=`
  - `052`: `>`
  - `053`: `>=`
  - `054`: `==`
  - `055`: `!=`
- `06x`: tests with `a_{*} D ... D b_{*} C v`
  - `060`: `<`
  - `061`: `<=`
  - `062`: `>`
  - `063`: `>=`
  - `064`: `==`
  - `065`: `!=`
- `07x`: tests with `v C a_{*} D ... D b_{*} C w`
  - `070`: `<`
  - `071`: `<=`
  - `072`: `>`
  - `073`: `>=`
  - `074`: `==`
  - `075`: `!=`
- `08x`: tests with `v C a_{*} D ... D b_{*} C' w`
  - `080`: `<`
  - `081`: `<=`
  - `082`: `>`
  - `083`: `>=`
  - `084`: `==`
  - `085`: `!=`

where `D` and `C` are a comparison operators, `C'` is the comparison operator opposite to `C`,
`v` and `w` are variable literals, subscripted or not, and `*` indicates a series of subcripts.

## Comparison operators `C` with logical operators `D`

### Literals and variable sequence

Tests:

- `11x`: tests with `1 C a_{*} D ... D b_{*}`
  - `110`: `<`
  - `111`: `<=`
  - `112`: `>`
  - `113`: `>=`
  - `114`: `==`
  - `115`: `!=`
- `12x`: tests with `a_{*} D ... D b_{*} C 1`
  - `120`: `<`
  - `121`: `<=`
  - `122`: `>`
  - `123`: `>=`
  - `124`: `==`
  - `125`: `!=`
- `13x`: tests with `1 C a_{*} D ... D b_{*} C 2`
  - `130`: `<`
  - `131`: `<=`
  - `132`: `>`
  - `133`: `>=`
  - `134`: `==`
  - `135`: `!=`
- `14x`: tests with `1 C a_{*} D ... D b_{*} C' 2`
  - `140`: `<`
  - `141`: `<=`
  - `142`: `>`
  - `143`: `>=`
  - `144`: `==`
  - `145`: `!=`

where `C` is a logical operator, and `D` is a comparison operator,
`C'` is the logical operator opposite to `C`, and `*` indicates a series of subcripts.

### Variables and variable sequence tests

Tests:

- `15x`: tests with `v C a_{*} D ... D b_{*}`
  - `150`: `<`
  - `151`: `<=`
  - `152`: `>`
  - `153`: `>=`
  - `154`: `==`
  - `155`: `!=`
- `16x`: tests with `a_{*} D ... D b_{*} C v`
  - `160`: `<`
  - `161`: `<=`
  - `162`: `>`
  - `163`: `>=`
  - `164`: `==`
  - `165`: `!=`
- `17x`: tests with `v C a_{*} D ... D b_{*} C w`
  - `170`: `<`
  - `171`: `<=`
  - `172`: `>`
  - `173`: `>=`
  - `174`: `==`
  - `175`: `!=`
- `18x`: tests with `v C a_{*} D ... D b_{*} C' w`
  - `180`: `<`
  - `181`: `<=`
  - `182`: `>`
  - `183`: `>=`
  - `184`: `==`
  - `185`: `!=`

where `C` is a logical operator, and `D` is a comparison operator,
`C'` is the logical operator opposite to `C`, and `*` indicates a series of subcripts.

## Comparison operators `C` with arithmetic operators `OP`

Family `2xx`.

### Literals and variable sequence

Tests:

- `21x`: tests with `1 C a_{*} OP ... OP b_{*}`
  - `210`: `<`
  - `211`: `<=`
  - `212`: `>`
  - `213`: `>=`
  - `214`: `==`
  - `215`: `!=`
- `22x`: tests with `a_{*} OP ... OP b_{*} C 1`
  - `220`: `<`
  - `221`: `<=`
  - `222`: `>`
  - `223`: `>=`
  - `224`: `==`
  - `225`: `!=`
- `23x`: tests with `1 C a_{*} OP ... OP b_{*} C 2`
  - `230`: `<`
  - `231`: `<=`
  - `232`: `>`
  - `233`: `>=`
  - `234`: `==`
  - `235`: `!=`
- `24x`: tests with `1 C a_{*} OP ... OP b_{*} C' 2`
  - `240`: `<`
  - `241`: `<=`
  - `242`: `>`
  - `243`: `>=`
  - `244`: `==`
  - `245`: `!=`

where `OP` is an arithmetic operator, `C` is a comparison operator, `C'` is the comparison
operator opposite to `C`, and `*` indicates a series of subcripts.

### Variables and variable sequence tests

Tests:

- `25x`: tests with `v C a_{*} OP ... OP b_{*}`
  - `250`: `<`
  - `251`: `<=`
  - `252`: `>`
  - `253`: `>=`
  - `254`: `==`
  - `255`: `!=`
- `26x`: tests with `a_{*} OP ... OP b_{*} C v`
  - `260`: `<`
  - `261`: `<=`
  - `262`: `>`
  - `263`: `>=`
  - `264`: `==`
  - `265`: `!=`
- `27x`: tests with `v C a_{*} OP ... OP b_{*} C w`
  - `270`: `<`
  - `271`: `<=`
  - `272`: `>`
  - `273`: `>=`
  - `274`: `==`
  - `275`: `!=`
- `28x`: tests with `v C a_{*} OP ... OP b_{*} C' w`
  - `280`: `<`
  - `281`: `<=`
  - `282`: `>`
  - `283`: `>=`
  - `284`: `==`
  - `285`: `!=`

where `OP` is an arithmetic operator, `C` is a comparison operator, `C'` is the comparison
operator opposite to `C`, and `*` indicates a series of subcripts.


## Logical operators `C` with comparison operators `D`

Family `3xx`.

### Single variable sequence tests

Tests, where the expression tested is `a_{*} D ... D b_{*}` where `D` is a logical operator,
and `*` indicates a series of subcripts.

Tests:

- `300`

### Literals and variable sequence

Tests:

- `31x`: tests with `4 C a_{*} D ... D b_{*}`
  - `310`: `<`
  - `311`: `<=`
  - `312`: `>`
  - `313`: `>=`
  - `314`: `==`
  - `315`: `!=`
- `32x`: tests with `a_{*} D ... D b_{*} C 1`
  - `320`: `<`
  - `321`: `<=`
  - `322`: `>`
  - `323`: `>=`
  - `324`: `==`
  - `325`: `!=`
- `33x`: tests with `4 C a_{*} D ... D b_{*} C 2`
  - `330`: `<`
  - `331`: `<=`
  - `332`: `>`
  - `333`: `>=`
  - `334`: `==`
  - `335`: `!=`
- `34x`: tests with `4 C a_{*} D ... D b_{*} C' 2`
  - `340`: `<`
  - `341`: `<=`
  - `342`: `>`
  - `343`: `>=`
  - `344`: `==`
  - `345`: `!=`

where `C` is a logical operator, `D` is a comparison operator, `C'` is the
comparison operator opposite to `C`, and `*` indicates a series of subscripts.

### Variables and variable sequence tests

Tests:

- `35x`: tests with `v C a_{*} D ... D b_{*}`
  - `350`: `<`
  - `351`: `<=`
  - `352`: `>`
  - `353`: `>=`
  - `354`: `==`
  - `355`: `!=`
- `36x`: tests with `a_{*} D ... D b_{*} C v`
  - `360`: `<`
  - `361`: `<=`
  - `362`: `>`
  - `363`: `>=`
  - `364`: `==`
  - `365`: `!=`
- `37x`: tests with `v C a_{*} D ... D b_{*} C w`
  - `370`: `<`
  - `371`: `<=`
  - `372`: `>`
  - `373`: `>=`
  - `374`: `==`
  - `375`: `!=`
- `38x`: tests with `v C a_{*} D ... D b_{*} C' w`
  - `380`: `<`
  - `381`: `<=`
  - `382`: `>`
  - `383`: `>=`
  - `384`: `==`
  - `385`: `!=`

where `C` is a logical operator, `D` is a comparison operator, `C'` is the
comparison operator opposite to `C`, and `*` indicates a series of subscripts.

## Logical operators `C` with logical operators `D`

### Literals and variable sequence

Tests:

- `41x`: tests with `4 C a_{*} D ... D b_{*}`
  - `410`: `<`
  - `411`: `<=`
  - `412`: `>`
  - `413`: `>=`
  - `414`: `==`
  - `415`: `!=`
- `42x`: tests with `a_{*} D ... D b_{*} C 1`
  - `420`: `<`
  - `421`: `<=`
  - `422`: `>`
  - `423`: `>=`
  - `424`: `==`
  - `425`: `!=`
- `43x`: tests with `4 C a_{*} D ... D b_{*} C 2`
  - `430`: `<`
  - `431`: `<=`
  - `432`: `>`
  - `433`: `>=`
  - `434`: `==`
  - `435`: `!=`
- `44x`: tests with `4 C a_{*} D ... D b_{*} C' 2`
  - `440`: `<`
  - `441`: `<=`
  - `442`: `>`
  - `443`: `>=`
  - `444`: `==`
  - `445`: `!=`

where `C` and `D` are a logical operators `C'` is the logical operator
opposite to `C`, and `*` indicates a series of subscripts.

### Variables and variable sequence tests

Tests:

- `45x`: tests with `v C a_{*} D ... D b_{*}`
  - `450`: `<`
  - `451`: `<=`
  - `452`: `>`
  - `453`: `>=`
  - `454`: `==`
  - `455`: `!=`
- `46x`: tests with `a_{*} D ... D b_{*} C v`
  - `460`: `<`
  - `461`: `<=`
  - `462`: `>`
  - `463`: `>=`
  - `464`: `==`
  - `465`: `!=`
- `47x`: tests with `v C a_{*} D ... D b_{*} C w`
  - `470`: `<`
  - `471`: `<=`
  - `472`: `>`
  - `473`: `>=`
  - `474`: `==`
  - `475`: `!=`
- `48x`: tests with `v C a_{*} D ... D b_{*} C' w`
  - `480`: `<`
  - `481`: `<=`
  - `482`: `>`
  - `483`: `>=`
  - `484`: `==`
  - `485`: `!=`

where `C` and `D` are a logical operators `C'` is the logical operator
opposite to `C`, and `*` indicates a series of subscripts.

## Logical operators `C` with arithmetic operators `OP`

Family `5xx`.

### Literals and variable sequence

Tests:

- `51x`: tests with `4 C a_{*} OP ... OP b_{*}`
  - `510`: `<`
  - `511`: `<=`
  - `512`: `>`
  - `513`: `>=`
  - `514`: `==`
  - `515`: `!=`
- `52x`: tests with `a_{*} OP ... OP b_{*} C 1`
  - `520`: `<`
  - `521`: `<=`
  - `522`: `>`
  - `523`: `>=`
  - `524`: `==`
  - `525`: `!=`
- `53x`: tests with `4 C a_{*} OP ... OP b_{*} C 2`
  - `530`: `<`
  - `531`: `<=`
  - `532`: `>`
  - `533`: `>=`
  - `534`: `==`
  - `535`: `!=`
- `54x`: tests with `4 C a_{*} OP ... OP b_{*} C' 2`
  - `540`: `<`
  - `541`: `<=`
  - `542`: `>`
  - `543`: `>=`
  - `544`: `==`
  - `545`: `!=`

where `OP` is an arithmetic operator, `C` is a logical operator, `C'` is
the logical operator opposite to `C`, and `*` indicates a series of subscripts.

### Variables and variable sequence tests

Tests:

- `55x`: tests with `v C a_{*} OP ... OP b_{*}`
  - `550`: `<`
  - `551`: `<=`
  - `552`: `>`
  - `553`: `>=`
  - `554`: `==`
  - `555`: `!=`
- `56x`: tests with `a_{*} OP ... OP b_{*} C v`
  - `560`: `<`
  - `561`: `<=`
  - `562`: `>`
  - `563`: `>=`
  - `564`: `==`
  - `565`: `!=`
- `57x`: tests with `v C a_{*} OP ... OP b_{*} C w`
  - `570`: `<`
  - `571`: `<=`
  - `572`: `>`
  - `573`: `>=`
  - `574`: `==`
  - `575`: `!=`
- `58x`: tests with `v C a_{*} OP ... OP b_{*} C' w`
  - `580`: `<`
  - `581`: `<=`
  - `582`: `>`
  - `583`: `>=`
  - `584`: `==`
  - `585`: `!=`

where `OP` is an arithmetic operator, `C` is a logical operator, `C'` is
the logical operator opposite to `C`, and `*` indicates a series of subscripts.



