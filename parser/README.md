# Tests for ALE's parser

Some of these tests are run by an XML-based tester in `tester_xml`.

Arithmetic, Boolean expressions, and declarations and assignments of variables. 

- `000`: arithmetic expressions
- `001`: boolean expressions
- `002`: single variables
- `003`: variable sequences
- `004`: declaration of variables
- `005`: assignation of variables
- `006`: arithmetic expressions with variable identifiers and variable sequences
- `007`: boolean expressions with variable identifiers
- `008`: boolean expressions with single variable sequences with arithmetic operators
- `009`: boolean expressions with double variable sequences
- `010`: variable sequences with arithmetic and boolean expressions as children

Blocks of codes:

- `100`: instruction block
- `101`: scope modifiers

Control flow statements

- `200`: if statements
- `201`: while loops

Code organization

- `300`: function definitions
- `301`: function calls
