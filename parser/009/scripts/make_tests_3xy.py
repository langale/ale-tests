from sys import argv

from utils import sequenc
from utils import subsvar
from utils import prntval
from utils import writeln

def COMPARISON(): return "comparison"
def ARITHMETIC(): return "arithmetic"
def LOGICAL(): return "logical"

def print_header(f):
	f.write("<!--------------------------------------------------------------------\n")
	f.write("\n")
	f.write(" Tests for the ALE language\n")
	f.write(" Copyright (C) 2024 - 2026 Lluís Alemany Puig\n")
	f.write("\n")
	f.write(" This file is part of the implementation of ALE. The full code is\n")
	f.write(" available at:\n")
	f.write("\n")
	f.write("     https://github.com/langale/ale\n")
	f.write("\n")
	f.write(" This program is free software: you can redistribute it and/or modify\n")
	f.write(" it under the terms of the GNU Affero General Public License as published\n")
	f.write(" by the Free Software Foundation, either version 3 of the License, or\n")
	f.write(" (at your option) any later version.\n")
	f.write("\n")
	f.write(" This program is distributed in the hope that it will be useful,\n")
	f.write(" but WITHOUT ANY WARRANTY; without even the implied warranty of\n")
	f.write(" MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n")
	f.write(" GNU Affero General Public License for more details.\n")
	f.write("\n")
	f.write(" You should have received a copy of the GNU Affero General Public License\n")
	f.write(" along with this program.  If not, see <https://www.gnu.org/licenses/>.\n")
	f.write("\n")
	f.write(" Contact:\n")
	f.write("\n")
	f.write("     Lluís Alemany Puig\n")
	f.write("     lluis.alemany.puig@gmail.com\n")
	f.write("     https://github.com/lluisalemanypuig\n")
	f.write("\n")
	f.write("-->\n")
	f.write('\n')

# ----------------------------------------------------------------------

def arithmetic_node_type(op):
	if op == '+': return "Arithmetic_Addition"
	if op == '-': return "Arithmetic_Subtraction"
	if op == '*': return "Arithmetic_Multiplication"
	if op == '/': return "Arithmetic_Division"
	if op == '^': return "Arithmetic_Exponentiation"
	if op == '%': return "Arithmetic_Modulus"
	return "??"

def arithmetic_macro_name(op):
	if op == '+': return "ADDITION"
	if op == '-': return "SUBTRACTION"
	if op == '*': return "MULTIPLICATION"
	if op == '/': return "DIVISION"
	if op == '^': return "EXPONENTIATION"
	if op == '%': return "MODULUS"
	return "??"

def arithmetic_node_name(op):
	if op == '+': return "ArithmeticAdditionNode"
	if op == '-': return "ArithmeticSubtractionNode"
	if op == '*': return "ArithmeticMultiplicationNode"
	if op == '/': return "ArithmeticDivisionNode"
	if op == '^': return "ArithmeticExponentiationNode"
	if op == '%': return "ArithmeticModulusNode"
	return "??"

def include_arithmetic_name(op):
	return f"arithmetic/{arithmetic_node_name(op)}"

# ----------------------------------------------------------------------

def comparison_node_type(op):
	if op == '<': return "Comparison_Less_Than"
	if op == '<=': return "Comparison_Less_Equal"
	if op == '>': return "Comparison_Greater_Than"
	if op == '>=': return "Comparison_Greater_Equal"
	if op == '==': return "Comparison_Equal"
	if op == '!=': return "Comparison_Not_Equal"
	return "??"

def comparison_macro_name(op):
	if op == '<': return "LT"
	if op == '<=': return "LE"
	if op == '>': return "GT"
	if op == '>=': return "GE"
	if op == '==': return "EQ"
	if op == '!=': return "NE"
	return "??"

def comparison_node_name(op):
	if op == '<': return "ComparisonLessThanNode"
	if op == '<=': return "ComparisonLessEqualNode"
	if op == '>': return "ComparisonGreaterThanNode"
	if op == '>=': return "ComparisonGreaterEqualNode"
	if op == '==': return "ComparisonEqualNode"
	if op == '!=': return "ComparisonNotEqualNode"
	return "??"

def include_comparison_name(op):
	return f"comparison/{comparison_node_name(op)}"

# ----------------------------------------------------------------------

def logical_node_type(op):
	if op == 'and': return "Logical_And"
	if op == 'or': return "Logical_Or"
	return "??"

def logical_macro_name(op):
	if op == 'and': return "AND"
	if op == 'or': return "OR"
	return "??"

def logical_node_name(op):
	if op == 'and': return "LogicalAndNode"
	if op == 'or': return "LogicalOrNode"
	return "??"

def include_logical_name(op):
	return f"logical/{logical_node_name(op)}"

# ----------------------------------------------------------------------

# 30x
def print_comparison_comparison_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(F)}">')
	prntval(f, f'                ', 77)
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	subsvar(f, f'                ', "b", [2])
	subsvar(f, f'                ', "c", [3])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), "c", [3], "d", [4])
	writeln(f, f'            <node type="{comparison_node_type(F)}">')
	subsvar(f, f'                ', "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 31x
def print_comparison_arithmetic_test(f, identifier, F, C, D, E):
	# 77 + a_{1} < ... < b_{2} < c_{3} < ... < d_{4} + 88
	# ==
	# (77 + a_{1} < ... < b_{2}) < (c_{3} < ... < d_{4} + 88)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} (c_{{3}} {E} ... {E} d_{{4}} {F} 88)"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 32x
def print_comparison_logical_test(f, identifier, F, C, D, E):
	# 77 and a_{1} < ... < b_{2} < c_{3} < ... < d_{4} and 88
	# ==
	# (77 and a_{1} < ... < b_{2}) < (c_{3} < ... < d_{4} and 88)
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(77 {F} a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}} {F} 88)"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.2"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} (a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}) {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{logical_node_type(F)}">')
	prntval(f, f'            ', 77)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	sequenc(f, f'                ', comparison_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'                ', comparison_node_type(E), "c", [3], "d", [4])
	writeln(f, f'            </node>')
	prntval(f, f'            ', 88)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

# 33x
def print_arithmetic_comparison_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	if F == D:
		writeln(f, f'        <node type="{comparison_node_type(F)}">')
		prntval(f, f'            ', 77)
		sequenc(f, f'            ', arithmetic_node_type(C), "a", [1], "b", [2])
		sequenc(f, f'            ', arithmetic_node_type(E), "c", [3], "d", [4])
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	else:
		writeln(f, f'        <node type="Logical_And">')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(D)}">')
		sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
		sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 34x
def print_arithmetic_arithmetic_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 35x
def print_arithmetic_logical_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	prntval(f, f'            ', 77)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
	writeln(f, f'            </node>')
	prntval(f, f'            ', 88)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} (a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}) {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	prntval(f, f'            ', 77)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
	writeln(f, f'            </node>')
	prntval(f, f'            ', 88)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(77 {F} a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}} {F} 88)"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', arithmetic_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', arithmetic_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

# 36x
def print_logical_comparison_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	if F == D:
		writeln(f, f'        <node type="{comparison_node_type(F)}">')
		prntval(f, f'            ', 77)
		sequenc(f, f'            ', logical_node_type(C), "a", [1], "b", [2])
		sequenc(f, f'            ', logical_node_type(E), "c", [3], "d", [4])
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	else:
		writeln(f, f'        <node type="Logical_And">')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', logical_node_type(C), "a", [1], "b", [2])
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(D)}">')
		sequenc(f, f'                ', logical_node_type(C), "a", [1], "b", [2])
		sequenc(f, f'                ', logical_node_type(E), "c", [3], "d", [4])
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		sequenc(f, f'                ', logical_node_type(E), "c", [3], "d", [4])
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 37x
def print_logical_arithmetic_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', logical_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 38x
def print_logical_logical_test(f, identifier, F, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', logical_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(77 {F} a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}} {F} 88)"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	prntval(f, f'                ', 77)
	sequenc(f, f'                ', logical_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), "c", [3], "d", [4])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

def print_test_file(filename, D, C_E_ops, C_E_type, F_ops, F_type):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		j = 0
		for C in C_E_ops:
			k = 0
			for E in C_E_ops:
				
				l = 0
				for F in F_ops:
					
					identifier = f"{j}.{k}.{l}"
					
					f.write('\n')
					if C_E_type == COMPARISON():
						
						if F_type == COMPARISON():
							print_comparison_comparison_test(f, identifier, F, C, D, E)
						elif F_type == ARITHMETIC():
							print_comparison_arithmetic_test(f, identifier, F, C, D, E)
						elif F_type == LOGICAL():
							print_comparison_logical_test(f, identifier, F, C, D, E)
					
					elif C_E_type == ARITHMETIC():
						
						if F_type == COMPARISON():
							print_arithmetic_comparison_test(f, identifier, F, C, D, E)
						elif F_type == ARITHMETIC():
							print_arithmetic_arithmetic_test(f, identifier, F, C, D, E)
						elif F_type == LOGICAL():
							print_arithmetic_logical_test(f, identifier, F, C, D, E)
					
					elif C_E_type == LOGICAL():
						
						if F_type == COMPARISON():
							print_logical_comparison_test(f, identifier, F, C, D, E)
						elif F_type == ARITHMETIC():
							print_logical_arithmetic_test(f, identifier, F, C, D, E)
						elif F_type == LOGICAL():
							print_logical_logical_test(f, identifier, F, C, D, E)
					
					writeln(f, '')
					writeln(f, f'<!-------------------------------------------------------------------')
					writeln(f, f'-------------------------------------------------------------------->')
					
					l += 1
				
				k += 1
			
			j += 1

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

which_tests = argv[1]
print(f"{which_tests=}")

i = 0
for D in comparison_ops:
	
	# ==============
	
	if which_tests == "all" or which_tests == "0x":
		filename = f"test_30{i}.xml"
		print_test_file(filename, D, comparison_ops, COMPARISON(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "1x":
		filename = f"test_31{i}.xml"
		print_test_file(filename, D, comparison_ops, COMPARISON(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "2x":
		filename = f"test_32{i}.xml"
		print_test_file(filename, D, comparison_ops, COMPARISON(), logical_ops, LOGICAL())
	
	# ==============
	
	if which_tests == "all" or which_tests == "3x":
		filename = f"test_33{i}.xml"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "4x":
		filename = f"test_34{i}.xml"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "5x":
		filename = f"test_35{i}.xml"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), logical_ops, LOGICAL())
	
	# ==============
	
	if which_tests == "all" or which_tests == "6x":
		filename = f"test_36{i}.xml"
		print_test_file(filename, D, logical_ops, LOGICAL(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "7x":
		filename = f"test_37{i}.xml"
		print_test_file(filename, D, logical_ops, LOGICAL(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "8x":
		filename = f"test_38{i}.xml"
		print_test_file(filename, D, logical_ops, LOGICAL(), logical_ops, LOGICAL())
	
	# ==============
	
	i += 1

