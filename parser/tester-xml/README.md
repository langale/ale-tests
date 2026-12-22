# A program that compares two AST

This program reads XML files and runs the corresponding ALE's parsing functions. The format of the tests that this
program reads is simple enough. There are two types of tests: tests that should succeed, and tests that should fail.

## Successful tests

A test is described in XML, such as this one:

```
<test
    id="000000000"
    rule="parse_arithmetic_expression"
    input="3 + 4 + 5"
    result="MatchedRule"
    exceptions=""
>
    <tree>
        <node name="ArithmeticAdditionNode" type="Arithmetic_Addition">
            <node name="LiteralUnsignedIntegerNode" type="Literal_Unsigned_Integer" m_value="3" m_bits="64"></node>
            <node name="LiteralUnsignedIntegerNode" type="Literal_Unsigned_Integer" m_value="4" m_bits="64"></node>
            <node name="LiteralUnsignedIntegerNode" type="Literal_Unsigned_Integer" m_value="5" m_bits="64"></node>
        </node>
    </tree>
</test>
```

This test tells the tester to parse the input `3 + 4 + 5` using the parsing function `parse_arithmetic_expression`. The
result is expected to be `MatchedRule`. The description of the tree is within the tag `<tree>`. The rest is self-explanatory.

The `exceptions` field is a comma-separated list of options that allow the program to allow exceptions on default behavior:

- `short_input`: allows the parsing function to not parse the input string entirely. No minimum number of tokens is imposed.

## Failed tests

Tests that fail have a similar format. The difference is that these tests describe the errors produced, rather than a tree.

```
<test
    id="000000001"
    rule="parse_arithmetic_expression"
    input="3 + 4 +"
    result="MatchError"
>
    <error_list>
        <value rule="Parse_Expression_Arithmetic_2" type="Unexpected_End_Of_Program", token_number="3"></value>
    </error_list>
</test>
```

The errors are checked from the very first error, to the last, in this order. Only the errors given in the XML tree
are actually considered.

## Dependencies

The XML is parsed using the [pugixml](https://github.com/zeux/pugixml) library. It is downloaded and compiled automatically
by CMake.
