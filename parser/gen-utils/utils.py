
# ----------------------------------------------------------------------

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

def arithmetic_opposite_operator(op):
	if op == '+': return "-"
	if op == '-': return "+"
	if op == '*': return "/"
	if op == '/': return "*"
	if op == '^': return "%" # totally arbitrary (should be the logarithm)
	if op == '%': return "^" # totally arbitrary (should be ...?)
	return "??"

def arithmetic_plain_name(op):
	if op == "+": return "Plus"
	if op == "-": return "Dash"
	if op == "*": return "Asterisk"
	if op == "/": return "Slash"
	if op == "^": return "Caret"
	if op == "%": return "Percentage"
	return "??"

def include_arithmetic_name(op):
	return f"arithmetic/{arithmetic_node_name(op)}"

def is_arithmetic(op):
	return op == "+" or op == "-" or op == "*" or op == "/" or op == "^" or op == "%"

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

def comparison_opposite_operator(op):
	if op == '<': return ">"
	if op == '<=': return ">="
	if op == '>': return "<"
	if op == '>=': return "<="
	if op == '==': return "!="
	if op == '!=': return "=="
	return "??"

def include_comparison_name(op):
	return f"comparison/{comparison_node_name(op)}"

def is_comparison(op):
	return op == "<" or op == "<=" or op == ">" or op == ">=" or op == "==" or op == "!="

# ----------------------------------------------------------------------

def logical_node_type(op):
	if op == 'and': return "Logical_And"
	if op == 'or': return "Logical_Or"
	if op == 'not': return "Negation"
	return "??"

def logical_macro_name(op):
	if op == 'and': return "AND"
	if op == 'or': return "OR"
	if op == 'not': return "NOT"
	return "??"

def logical_node_name(op):
	if op == 'and': return "LogicalAndNode"
	if op == 'or': return "LogicalOrNode"
	if op == 'not': return "NegationNode"
	return "??"

def logical_opposite_operator(op):
	if op == 'and': return "or"
	if op == 'or': return "and"
	return "??"

def include_logical_name(op):
	return f"logical/{logical_node_name(op)}"

def is_logical(op):
	return op == "and" or op == "or" or op == "not"

# ----------------------------------------------------------------------

def node_type(op):
	if op in ["and", "or", "not"]: return logical_node_type(op)
	if op in ["+", "-", "*", "/", "^", "%"]: return arithmetic_node_type(op)
	if op in ["<", "<=", ">", ">=", "==", "!="]: return comparison_node_type(op)
	return "??"

def node_priority(op):
	if op == 'or': return 1
	if op == 'and': return 2
	
	if op == '<': return 3
	if op == '<=': return 3
	if op == '>': return 3
	if op == '>=': return 3
	if op == '==': return 3
	if op == '!=': return 3
	
	if op == '+': return 4
	if op == '-': return 4
	
	if op == '*': return 5
	if op == '/': return 5
	
	if op == '^': return 6
	if op == '%': return 6

# ----------------------------------------------------------------------

def LET(): return "let"
def CONST(): return "const"
def DECLARE(): return "declare"

def declaration_node_type(decl):
	if decl == "const": return "Declaration_Const"
	if decl == "let": return "Declaration_Let"
	if decl == "declare": return "Declaration_Declare"
	return "??"

# ----------------------------------------------------------------------

class variable:
	def __init__(self, name, indices, indices_order = None):
		self.name = name
		self.indices = indices
		self.indices_order = indices_order
		N = len(self.indices)
		if N > 0:
			self.indices_order = list(range(N - 1, -1, -1))
	
	def __str__(self):
		s = str(self.name)
		for i in self.indices:
			s += "_{" + str(i) + "}"
		return s
	
	def __repr__(self):
		return str(self)
	
	def get_name(self):
		return self.name
	
	def get_indices(self):
		return self.indices

	def get_indices_order(self):
		return self.indices_order

class sequence:
	def __init__(self, value1, op, value2):
		assert type(value1) == type(value2)
		
		self.value1 = value1
		self.operator = op
		self.value2 = value2
		self.calculate_depth(0)
	
	def calculate_depth(self, d):
		self.depth = d
		if isinstance(self.value1, sequence):
			self.value1.calculate_depth(d + 1)
		if isinstance(self.value2, sequence):
			self.value2.calculate_depth(d + 1)
	
	def __str__(self):
		op = self.operator
		s = ""
		
		if isinstance(self.value1, variable):
			s += f"{self.value1}"
		elif isinstance(self.value1, int) or isinstance(self.value1, float):
			s += f"{self.value1}"
		elif isinstance(self.value1, sequence):
			s += f"({self.value1})"
		
		s += f" {op} ... {op} "
		
		if isinstance(self.value2, variable):
			s += f"{self.value2}"
		elif isinstance(self.value2, int) or isinstance(self.value2, float):
			s += f"{self.value2}"
		elif isinstance(self.value2, sequence):
			s += f"({self.value2})"
		
		return s
	
	def __repr__(self): return str(self)
	
	def get_value1(self): return self.value1
	def get_operator(self): return self.operator
	def get_value2(self): return self.value2
	def get_depth(self): return self.depth

class commaseparatedgroup:
	def __init__(self, l):
		self.items = l
	
	def get_items(self):
		return self.items
	
	def __str__(self):
		s = self.items[0].__repr__()
		for item in self.items[1:]:
			s += "," + item.__repr__()
		return s
	
	def __repr__(self):
		return str(self)

def writeln(f, l):
	# replace sequences of four spaces with tabs to save some space
	while l.find("    ") != -1:
		l = l.replace("    ", "	")
	
	# replace 'True' and 'False' with 'true' and 'false'
	if l.find("input") != -1:
		while l.find("True") != -1:
			l = l.replace("True", "true")
		while l.find("False") != -1:
			l = l.replace("False", "false")
	
	f.write(f'{l}\n')

def _print_bool(f, base_tab, value):
	assert isinstance(value, bool)
	
	if value:
		writeln(f, f'{base_tab}<node type="Literal_True"></node>')
	else:
		writeln(f, f'{base_tab}<node type="Literal_False"></node>')

def _print_int(f, base_tab, value):
	assert isinstance(value, int)
	
	if value < 0:
		writeln(f, f'{base_tab}<node type="Negative">')
		_print_int(f, base_tab + "    ", -value)
		writeln(f, f'{base_tab}</node>')
	else:
		writeln(f, f'{base_tab}<node type="Literal_Unsigned_Integer" value="{value}" bits="64"></node>')

def _print_float(f, base_tab, value):
	assert isinstance(value, float)
	
	if value < 0:
		writeln(f, f'{base_tab}<node type="Negative">')
		_print_float(f, base_tab + "    ", -value)
		writeln(f, f'{base_tab}</node>')
	else:
		writeln(f, f'{base_tab}<node type="Literal_Decimal" value="{value}" bits="64"></node>')

def idxs_order_list_to_string(l):
	idxs_str = str(l).replace('[', '').replace(']', '')
	while idxs_str.find(' ') != -1:
		idxs_str = idxs_str.replace(' ', '')
	return idxs_str

def _print_var(f, base_tab, var):
	assert isinstance(var, variable)
	
	if len(var.get_indices()) > 0:
		idxs_str = idxs_order_list_to_string(var.get_indices_order())
		
		writeln(f, f'{base_tab}<node type="Subscripted_Variable" name="{var.get_name()}" indices_order="{idxs_str}">')
		for idx in var.get_indices():
			if isinstance(idx, int):
				_print_int(f, base_tab + '    ', idx)
			if isinstance(idx, str):
				_print_var(f, base_tab + '    ', variable(idx, []))
		writeln(f, f'{base_tab}</node>')
		
	else:
		writeln(f, f'{base_tab}<node type="Variable" name="{var.get_name()}"></node>')

def _print_sequence(f, base_tab, seq):
	assert isinstance(seq, sequence)
	
	op_type = ""
	seq_op = seq.get_operator()
	if is_logical(seq_op):
		op_type = logical_node_type(seq_op)
	elif is_comparison(seq_op):
		op_type = comparison_node_type(seq_op)
	elif is_arithmetic(seq_op):
		op_type = arithmetic_node_type(seq_op)
	elif seq_op == ",":
		op_type = "Comma_Separated_Group"
	else:
		op_type = "??"
	
	value1 = seq.get_value1()
	value2 = seq.get_value2()
	d = seq.get_depth()
	
	writeln(f, f'{base_tab}<node type="Sequence" operator="{op_type}" depth="{d}">')
	prntval(f, base_tab + "    ", value1)
	prntval(f, base_tab + "    ", value2)
	writeln(f, f'{base_tab}</node>')

def _print_commaseparated_group(f, base_tab, group):
	assert isinstance(group, commaseparatedgroup)
	
	items = group.get_items()
	if len(items) == 1:
		prntval(f, base_tab, items[0])
	else:
		writeln(f, f'{base_tab}<node type="Comma_Separated_Group">')
		for item in group.get_items():
			prntval(f, base_tab + "    ", item)
		writeln(f, f'{base_tab}</node>')

def prntval(f, base_tab, value):
	
	if isinstance(value, commaseparatedgroup):
		_print_commaseparated_group(f, base_tab, value)
		return
	
	if isinstance(value, bool):
		_print_bool(f, base_tab, value)
		return
	
	if isinstance(value, int):
		_print_int(f, base_tab, value)
		return
	
	if isinstance(value, float):
		_print_float(f, base_tab, value)
		return
	
	if isinstance(value, list):
		for i in value:
			_print_int(f, base_tab, i)
		return
	
	if isinstance(value, variable):
		_print_var(f, base_tab, value)
		return
	
	_print_sequence(f, base_tab, value)
