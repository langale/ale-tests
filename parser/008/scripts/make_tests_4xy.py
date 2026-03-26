import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

# 41x
def print_test_left(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntval(f, f'                ', 77)
	prntvar(f, f'                ', a)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 42x
def print_test_right(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {D} ... {D} b_{{2}} {C} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 43x
def print_test_both(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}} {C} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntval(f, f'                ', 77)
	prntvar(f, f'                ', a)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 44x
def print_test_both_opposite(f, identifier, C, D):
	C_opposite = logical_opposite_operator(C)
	
	a = variable("a", [1])
	b = variable("b", [2])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}} {C_opposite} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	if C == "or":
		writeln(f, f'        <node type="Logical_Or">')
		prntval(f, f'            ', 77)
		writeln(f, f'            <node type="Logical_And">')
		sequenc(f, f'                ', logical_node_type(D), a, b)
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	elif C == "and":
		writeln(f, f'        <node type="Logical_Or">')
		writeln(f, f'            <node type="Logical_And">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', logical_node_type(D), a, b)
		writeln(f, f'            </node>')
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 45x
def print_test_left_var(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	V = variable("V", [])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="V {C} a_{{1}} {D} ... {D} b_{{2}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', V)
	prntvar(f, f'                ', a)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 46x
def print_test_right_var(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	W = variable("W", [88])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {D} ... {D} b_{{2}} {C} W_{{88}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', W)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 47x
def print_test_both_var(f, identifier, C, D):
	a = variable("a", [1])
	b = variable("b", [2])
	P = variable("P", [88, 99])
	Q = variable("Q", [])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="Q {C} a_{{1}} {D} ... {D} b_{{2}} {C} P_{{88}}_{{99}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', Q)
	prntvar(f, f'                ', a)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', logical_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', P)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 48x
def print_test_both_opposite_var(f, identifier, C, D):
	C_opposite = logical_opposite_operator(C)
	
	a = variable("a", [1])
	b = variable("b", [2])
	S = variable("S", [])
	A = variable("A", [])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="S {C} a_{{1}} {D} ... {D} b_{{2}} {C_opposite} A"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	if C == "or":
		writeln(f, f'        <node type="Logical_Or">')
		prntvar(f, f'            ', S)
		writeln(f, f'            <node type="Logical_And">')
		sequenc(f, f'                ', logical_node_type(D), a, b)
		prntvar(f, f'                ', A)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	elif C == "and":
		writeln(f, f'        <node type="Logical_Or">')
		writeln(f, f'            <node type="Logical_And">')
		prntvar(f, f'                ', S)
		sequenc(f, f'                ', logical_node_type(D), a, b)
		writeln(f, f'            </node>')
		prntvar(f, f'            ', A)
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

def print_test_simple(filename, C_ops):
	with open(filename, 'w') as f:
		
		print_header(f)
		
		j = 0
		for C in C_ops:
			
			identifier = f"{j}"
			
			print_simple(f, identifier, C)
			
			writeln(f, '')
			
			j += 1

def print_test_file(filename, C, D_type, D_ops):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		j = 0
		for D in D_ops:
	
			identifier = f"{j}"
			
			f.write('\n')
			
			if D_type == "left":
				print_test_left(f, identifier, C, D)
			elif D_type == "right":
				print_test_right(f, identifier, C, D)
			elif D_type == "both":
				print_test_both(f, identifier, C, D)
			elif D_type == "both_opposite":
				print_test_both_opposite(f, identifier, C, D)
			elif D_type == "left_var":
				print_test_left_var(f, identifier, C, D)
			elif D_type == "right_var":
				print_test_right_var(f, identifier, C, D)
			elif D_type == "both_var":
				print_test_both_var(f, identifier, C, D)
			elif D_type == "both_opposite_var":
				print_test_both_opposite_var(f, identifier, C, D)
			
			writeln(f, '')
			writeln(f, f'<!-------------------------------------------------------------------')
			writeln(f, f'-------------------------------------------------------------------->')
			
			j += 1

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for C in logical_ops:
	
	filename = f"test_41{i}.xml"
	print_test_file(filename, C, "left", logical_ops)
	
	filename = f"test_42{i}.xml"
	print_test_file(filename, C, "right", logical_ops)
	
	filename = f"test_43{i}.xml"
	print_test_file(filename, C, "both", logical_ops)
	
	filename = f"test_44{i}.xml"
	print_test_file(filename, C, "both_opposite", logical_ops)
	
	filename = f"test_45{i}.xml"
	print_test_file(filename, C, "left_var", logical_ops)
	
	filename = f"test_46{i}.xml"
	print_test_file(filename, C, "right_var", logical_ops)
	
	filename = f"test_47{i}.xml"
	print_test_file(filename, C, "both_var", logical_ops)
	
	filename = f"test_48{i}.xml"
	print_test_file(filename, C, "both_opposite_var", logical_ops)
	
	i += 1

