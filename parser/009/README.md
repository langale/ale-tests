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

## Literal to the left

Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*}` where `C` and `E` are comparison operators:

- `F` is a comparison operator:

  - `100`: `<`
  - `101`: `<=`
  - `102`: `>`
  - `103`: `>=`
  - `104`: `==`
  - `105`: `!=`

- `F` is an arithmetic operator:

  - `110`: `<`
  - `111`: `<=`
  - `112`: `>`
  - `113`: `>=`
  - `114`: `==`
  - `115`: `!=`

- `F` is a logical operator:

  - `120`: `<`
  - `121`: `<=`
  - `122`: `>`
  - `123`: `>=`
  - `124`: `==`
  - `125`: `!=`

where `D` is the comparison operator that determines the name of the file.


Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*}` where `C` and `E` are arithmetic operators:

- `F` is a comparison operator:

  - `130`: `<`
  - `131`: `<=`
  - `132`: `>`
  - `133`: `>=`
  - `134`: `==`
  - `135`: `!=`

- `F` is an arithmetic operator:

  - `140`: `<`
  - `141`: `<=`
  - `142`: `>`
  - `143`: `>=`
  - `144`: `==`
  - `145`: `!=`

- `F` is a logical operator:

  - `150`: `<`
  - `151`: `<=`
  - `152`: `>`
  - `153`: `>=`
  - `154`: `==`
  - `155`: `!=`

where `D` is the comparison operator that determines the name of the file.

Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*}` where `C` and `E` are logical operators:

- `F` is a comparison operator:

  - `160`: `<`
  - `161`: `<=`
  - `162`: `>`
  - `163`: `>=`
  - `164`: `==`
  - `165`: `!=`

- `F` is an arithmetic operator:

  - `170`: `<`
  - `171`: `<=`
  - `172`: `>`
  - `173`: `>=`
  - `174`: `==`
  - `175`: `!=`

- `F` is a logical operator:

  - `180`: `<`
  - `181`: `<=`
  - `182`: `>`
  - `183`: `>=`
  - `184`: `==`
  - `185`: `!=`

where `D` is the comparison operator that determines the name of the file.

## Literal to the right

Tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are comparison operators:

- `F` is a comparison operator:

  - `200`: `<`
  - `201`: `<=`
  - `202`: `>`
  - `203`: `>=`
  - `204`: `==`
  - `205`: `!=`

- `F` is an arithmetic operator:

  - `210`: `<`
  - `211`: `<=`
  - `212`: `>`
  - `213`: `>=`
  - `214`: `==`
  - `215`: `!=`

- `F` is a logical operator:

  - `220`: `<`
  - `221`: `<=`
  - `222`: `>`
  - `223`: `>=`
  - `224`: `==`
  - `225`: `!=`

where `D` is the comparison operator that determines the name of the file.


Tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are arithmetic operators:

- `F` is a comparison operator:

  - `230`: `<`
  - `231`: `<=`
  - `232`: `>`
  - `233`: `>=`
  - `234`: `==`
  - `235`: `!=`

- `F` is an arithmetic operator:

  - `240`: `<`
  - `241`: `<=`
  - `242`: `>`
  - `243`: `>=`
  - `244`: `==`
  - `245`: `!=`

- `F` is a logical operator:

  - `250`: `<`
  - `251`: `<=`
  - `252`: `>`
  - `253`: `>=`
  - `254`: `==`
  - `255`: `!=`

where `D` is the comparison operator that determines the name of the file.

Tests with `a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are logical operators:

- `F` is a comparison operator:

  - `260`: `<`
  - `261`: `<=`
  - `262`: `>`
  - `263`: `>=`
  - `264`: `==`
  - `265`: `!=`

- `F` is an arithmetic operator:

  - `270`: `<`
  - `271`: `<=`
  - `272`: `>`
  - `273`: `>=`
  - `274`: `==`
  - `275`: `!=`

- `F` is a logical operator:

  - `280`: `<`
  - `281`: `<=`
  - `282`: `>`
  - `283`: `>=`
  - `284`: `==`
  - `285`: `!=`

where `D` is the comparison operator that determines the name of the file.


## Literal to both sides

Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are comparison operators:

- `F` is a comparison operator:

  - `300`: `<`
  - `301`: `<=`
  - `302`: `>`
  - `303`: `>=`
  - `304`: `==`
  - `305`: `!=`

- `F` is an arithmetic operator:

  - `310`: `<`
  - `311`: `<=`
  - `312`: `>`
  - `313`: `>=`
  - `314`: `==`
  - `315`: `!=`

- `F` is a logical operator:

  - `320`: `<`
  - `321`: `<=`
  - `322`: `>`
  - `323`: `>=`
  - `324`: `==`
  - `325`: `!=`

where `D` is the comparison operator that determines the name of the file.


Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are arithmetic operators:

- `F` is a comparison operator:

  - `330`: `<`
  - `331`: `<=`
  - `332`: `>`
  - `333`: `>=`
  - `334`: `==`
  - `335`: `!=`

- `F` is an arithmetic operator:

  - `340`: `<`
  - `341`: `<=`
  - `342`: `>`
  - `343`: `>=`
  - `344`: `==`
  - `345`: `!=`

- `F` is a logical operator:

  - `350`: `<`
  - `351`: `<=`
  - `352`: `>`
  - `353`: `>=`
  - `354`: `==`
  - `355`: `!=`

where `D` is the comparison operator that determines the name of the file.

Tests with `1 F a_{*} C ... C b_{*} D c_{*} E ... E d_{*} F 1` where `C` and `E` are logical operators:

- `F` is a comparison operator:

  - `360`: `<`
  - `361`: `<=`
  - `362`: `>`
  - `363`: `>=`
  - `364`: `==`
  - `365`: `!=`

- `F` is an arithmetic operator:

  - `370`: `<`
  - `371`: `<=`
  - `372`: `>`
  - `373`: `>=`
  - `374`: `==`
  - `375`: `!=`

- `F` is a logical operator:

  - `380`: `<`
  - `381`: `<=`
  - `382`: `>`
  - `383`: `>=`
  - `384`: `==`
  - `385`: `!=`

where `D` is the comparison operator that determines the name of the file.
