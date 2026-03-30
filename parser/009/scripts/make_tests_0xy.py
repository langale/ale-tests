import sys
sys.path.append("../..")

from gen_utils.utils import *
from sys import argv

# ----------------------------------------------------------------------

# 00x
def print_comparison_test(f, idstr, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	prntval(f, f'            ', sequence(a, C, b))
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntval(f, f'                ', b)
	prntval(f, f'                ', c)
	writeln(f, f'            </node>')
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} and b_{{2}} {D} c_{{3}} and c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	prntval(f, f'            ', sequence(a, C, b))
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntval(f, f'                ', b)
	prntval(f, f'                ', c)
	writeln(f, f'            </node>')
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntval(f, f'                ', sequence(a, C, b))
	prntval(f, f'                ', c)
	writeln(f, f'            </node>')
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.3"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	prntval(f, f'            ', sequence(a, C, b))
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntval(f, f'                ', b)
	prntval(f, f'                ', sequence(c, E, d))
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.4"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

# 01x
def print_arithmetic_test(f, idstr, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.3"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

# 02x
def print_logical_test(f, idstr, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} c_{{3}} {E} ... {E} d_{{4}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {C} ... {C} b_{{2}} {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.3"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{comparison_node_type(D)}">')
	prntval(f, f'            ', sequence(a, C, b))
	prntval(f, f'            ', sequence(c, E, d))
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

# ----------------------------------------------------------------------

def print_test_file(filename, D, C_E_type, C_E_ops):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		j = 0
		for C in C_E_ops:
			k = 0
			for E in C_E_ops:
				
				idstr = f"{j}.{k}"
				
				f.write('\n')
				if C_E_type == COMPARISON():
					print_comparison_test(f, idstr, C, D, E)
				elif C_E_type == ARITHMETIC():
					print_arithmetic_test(f, idstr, C, D, E)
				elif C_E_type == LOGICAL():
					print_logical_test(f, idstr, C, D, E)
				
				k += 1
			
			j += 1
		

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for D in comparison_ops:
	
	# comparison operations
	filename = f"test_00{i}.xml"
	print_test_file(filename, D, COMPARISON(), comparison_ops)
	
	# arithmetic operations
	filename = f"test_01{i}.xml"
	print_test_file(filename, D, ARITHMETIC(), arithmetic_ops)
	
	# logical operations
	filename = f"test_02{i}.xml"
	print_test_file(filename, D, LOGICAL(), logical_ops)
	
	i += 1

