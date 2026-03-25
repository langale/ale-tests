from utils import *

# ----------------------------------------------------------------------

# 00x
def print_simple(f, identifier, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {D} ... {D} b_{{2}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	sequenc(f, f'        ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 01x
def print_test_left(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntval(f, f'                ', 77)
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 02x
def print_test_right(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {D} ... {D} b_{{2}} {C} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	subsvar(f, f'                ', "b", [2])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 03x
def print_test_both(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}} {C} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntval(f, f'                ', 77)
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	subsvar(f, f'                ', "b", [2])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 04x
def print_test_both_opposite(f, identifier, C, D):
	C_opposite = opposite_comparison_operator(C)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="77 {C} a_{{1}} {D} ... {D} b_{{2}} {C_opposite} 88"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntval(f, f'                ', 77)
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C_opposite)}">')
	subsvar(f, f'                ', "b", [2])
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 05x
def print_test_left_var(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="V {C} a_{{1}} {D} ... {D} b_{{2}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntvar(f, f'                ', "V")
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 06x
def print_test_right_var(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="a_{{1}} {D} ... {D} b_{{2}} {C} W_{{88}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	subsvar(f, f'                ', "b", [2])
	subsvar(f, f'                ', "W", [88])
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 07x
def print_test_both_var(f, identifier, C, D):
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="Q {C} a_{{1}} {D} ... {D} b_{{2}} {C} P_{{88}}_{{99}}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntvar(f, f'                ', "Q")
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	subsvar(f, f'                ', "b", [2])
	subsvar(f, f'                ', "P", [88, 99])
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 08x
def print_test_both_opposite_var(f, identifier, C, D):
	C_opposite = opposite_comparison_operator(C)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="S {C} a_{{1}} {D} ... {D} b_{{2}} {C_opposite} A"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(C)}">')
	prntvar(f, f'                ', "S")
	subsvar(f, f'                ', "a", [1])
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(D), "a", [1], "b", [2])
	writeln(f, f'            <node type="{comparison_node_type(C_opposite)}">')
	subsvar(f, f'                ', "b", [2])
	prntvar(f, f'                ', "A")
	writeln(f, f'            </node>')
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

print_test_simple("test_000.xml", comparison_ops)

i = 0
for C in comparison_ops:
	
	filename = f"test_01{i}.xml"
	print_test_file(filename, C, "left", comparison_ops)
	
	filename = f"test_02{i}.xml"
	print_test_file(filename, C, "right", comparison_ops)
	
	filename = f"test_03{i}.xml"
	print_test_file(filename, C, "both", comparison_ops)
	
	filename = f"test_04{i}.xml"
	print_test_file(filename, C, "both_opposite", comparison_ops)
	
	filename = f"test_05{i}.xml"
	print_test_file(filename, C, "left_var", comparison_ops)
	
	filename = f"test_06{i}.xml"
	print_test_file(filename, C, "right_var", comparison_ops)
	
	filename = f"test_07{i}.xml"
	print_test_file(filename, C, "both_var", comparison_ops)
	
	filename = f"test_08{i}.xml"
	print_test_file(filename, C, "both_opposite_var", comparison_ops)
	
	i += 1

