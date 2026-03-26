import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

# 31x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 32x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 33x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 34x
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
		sequenc(f, f'                ', comparison_node_type(D), a, b)
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	elif C == "and":
		writeln(f, f'        <node type="Logical_Or">')
		writeln(f, f'            <node type="Logical_And">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', comparison_node_type(D), a, b)
		writeln(f, f'            </node>')
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 35x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 36x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', W)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 37x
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
	sequenc(f, f'            ', comparison_node_type(D), a, b)
	writeln(f, f'            <node type="{logical_node_type(C)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', P)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 38x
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
		sequenc(f, f'                ', comparison_node_type(D), a, b)
		prntvar(f, f'                ', A)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	elif C == "and":
		writeln(f, f'        <node type="Logical_Or">')
		writeln(f, f'            <node type="Logical_And">')
		prntvar(f, f'                ', S)
		sequenc(f, f'                ', comparison_node_type(D), a, b)
		writeln(f, f'            </node>')
		prntvar(f, f'            ', A)
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

def print_test_simple(filename, D_ops):
	with open(filename, 'w') as f:
		
		print_header(f)
		
		j = 0
		for D in D_ops:
			
			identifier = f"{j}"
			
			print_simple(f, identifier, D)
			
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
	
	filename = f"test_31{i}.xml"
	print_test_file(filename, C, "left", comparison_ops)
	
	filename = f"test_32{i}.xml"
	print_test_file(filename, C, "right", comparison_ops)
	
	filename = f"test_33{i}.xml"
	print_test_file(filename, C, "both", comparison_ops)
	
	filename = f"test_34{i}.xml"
	print_test_file(filename, C, "both_opposite", comparison_ops)
	
	filename = f"test_35{i}.xml"
	print_test_file(filename, C, "left_var", comparison_ops)
	
	filename = f"test_36{i}.xml"
	print_test_file(filename, C, "right_var", comparison_ops)
	
	filename = f"test_37{i}.xml"
	print_test_file(filename, C, "both_var", comparison_ops)
	
	filename = f"test_38{i}.xml"
	print_test_file(filename, C, "both_opposite_var", comparison_ops)
	
	i += 1

