from utils import writeln
from utils import sequenc
from utils import subsvar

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

def include_arithmetic_name(op):
	if op == '+': return "arithmetic/ArithmeticAdditionNode"
	if op == '-': return "arithmetic/ArithmeticSubtractionNode"
	if op == '*': return "arithmetic/ArithmeticMultiplicationNode"
	if op == '/': return "arithmetic/ArithmeticDivisionNode"
	if op == '^': return "arithmetic/ArithmeticExponentiationNode"
	if op == '%': return "arithmetic/ArithmeticModulusNode"
	return "??"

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

def include_comparison_name(op):
	if op == '<': return "comparison/ComparisonLessThanNode"
	if op == '<=': return "comparison/ComparisonLessEqualNode"
	if op == '>': return "comparison/ComparisonGreaterThanNode"
	if op == '>=': return "comparison/ComparisonGreaterEqualNode"
	if op == '==': return "comparison/ComparisonEqualNode"
	if op == '!=': return "comparison/ComparisonNotEqualNode"
	return "??"

# ----------------------------------------------------------------------

def logical_node_type(op):
	if op == 'and': return "Logical_And"
	if op == 'or': return "Logical_Or"
	return "??"

def logical_macro_name(op):
	if op == 'and': return "AND"
	if op == 'or': return "OR"
	return "??"

def include_logical_name(op):
	if op == 'and': return "logical/LogicalAndNode"
	if op == 'or': return "logical/LogicalOrNode"
	return "??"

# ----------------------------------------------------------------------

# 00x
def print_comparison_test(f, identifier, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	subsvar(f, f'                ', "b", [2])
	subsvar(f, f'                ', "c", [3])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} and b_{{2}} {D} c_{{3}} and c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', comparison_node_type(C), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	subsvar(f, f'                ', "b", [2])
	subsvar(f, f'                ', "c", [3])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.2"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	sequenc(f, f'            ', comparison_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'            ', comparison_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 01x
def print_arithmetic_test(f, identifier, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', arithmetic_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'            ', arithmetic_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', arithmetic_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'            ', arithmetic_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 02x
def print_logical_test(f, identifier, C, D, E):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', logical_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'            ', logical_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', logical_node_type(C), "a", [1], "b", [2])
	sequenc(f, f'            ', logical_node_type(E), "c", [3], "d", [4])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

def print_test_file(filename, D, C_E_type, C_E_ops):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		j = 0
		for C in C_E_ops:
			k = 0
			for E in C_E_ops:
				
				identifier = f"{j}.{k}"
				
				f.write('\n')
				if C_E_type == "comparison":
					print_comparison_test(f, identifier, C, D, E)
				elif C_E_type == "arithmetic":
					print_arithmetic_test(f, identifier, C, D, E)
				elif C_E_type == "logical":
					print_logical_test(f, identifier, C, D, E)
				
				writeln(f, '')
				writeln(f, f'<!-------------------------------------------------------------------')
				writeln(f, f'-------------------------------------------------------------------->')
				
				k += 1
			
			j += 1
		

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for D in comparison_ops:
	
	# comparison operations
	filename = f"test_00{i}.xml"
	print_test_file(filename, D, "comparison", comparison_ops)
	
	# arithmetic operations
	filename = f"test_01{i}.xml"
	print_test_file(filename, D, "arithmetic", arithmetic_ops)
	
	# logical operations
	filename = f"test_02{i}.xml"
	print_test_file(filename, D, "logical", logical_ops)
	
	i += 1

