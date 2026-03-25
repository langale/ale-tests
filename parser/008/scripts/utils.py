
def writeln(f, l): f.write(f'{l}\n')

def prntval(f, base_tab, value):
	if value < 0:
		writeln(f, f'{base_tab}<node type="Literal_Signed_Integer" m_value="{value}" m_bits="64"></node>')
	else:
		writeln(f, f'{base_tab}<node type="Literal_Unsigned_Integer" m_value="{value}" m_bits="64"></node>')

def subsvar(f, base_tab, var, idxs):
	writeln(f, f'{base_tab}<node type="Subscripted_Variable" m_name="{var}">')
	for idx in idxs:
		prntval(f, base_tab + '    ', idx)
	writeln(f, f'{base_tab}</node>')

def prntvar(f, base_tab, var):
	writeln(f, f'{base_tab}<node type="Variable" m_name="{var}"></node>')

def sequenc(f, base_tab, operator_type, var1, idxs1, var2, idxs2):
	writeln(f, f'{base_tab}<node type="Sequence" m_operator="{operator_type}">')
	subsvar(f, base_tab + "    ", var1, idxs1)
	subsvar(f, base_tab + "    ", var2, idxs2)
	writeln(f, f'{base_tab}</node>')

# ----------------------------------------------------------------------
# ----------------------------------------------------------------------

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

def opposite_comparison_operator(op):
	if op == '<': return ">"
	if op == '<=': return ">="
	if op == '>': return "<"
	if op == '>=': return "<="
	if op == '==': return "!="
	if op == '!=': return "=="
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

def opposite_logical_operator(op):
	if op == 'and': return "or"
	if op == 'or': return "and"
	return "??"
