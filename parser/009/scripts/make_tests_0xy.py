import sys
sys.path.append("../..")

from gen_utils.utils import *
from sys import argv

# ----------------------------------------------------------------------

# 00x
def print_comparison_test(f, identifier, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', comparison_node_type(C), a, b)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', c)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), c, d)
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
	sequenc(f, f'            ', comparison_node_type(C), a, b)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', c)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), c, d)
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
	sequenc(f, f'            ', comparison_node_type(C), a, b)
	sequenc(f, f'            ', comparison_node_type(E), c, d)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 01x
def print_arithmetic_test(f, identifier, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', arithmetic_node_type(C), a, b)
	sequenc(f, f'            ', arithmetic_node_type(E), c, d)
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
	sequenc(f, f'            ', arithmetic_node_type(C), a, b)
	sequenc(f, f'            ', arithmetic_node_type(E), c, d)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 02x
def print_logical_test(f, identifier, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_macro_name(D)}">')
	sequenc(f, f'            ', logical_node_type(C), a, b)
	sequenc(f, f'            ', logical_node_type(E), c, d)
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
	sequenc(f, f'            ', logical_node_type(C), a, b)
	sequenc(f, f'            ', logical_node_type(E), c, d)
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

