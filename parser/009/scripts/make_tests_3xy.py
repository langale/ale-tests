import sys
sys.path.append("../..")

from gen_utils.utils import *
from sys import argv

# ----------------------------------------------------------------------

# 30x
def print_comparison_comparison_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	prntvar(f, f'                ', a)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(C), a, b)
	writeln(f, f'            <node type="{comparison_node_type(D)}">')
	prntvar(f, f'                ', b)
	prntvar(f, f'                ', c)
	writeln(f, f'            </node>')
	sequenc(f, f'            ', comparison_node_type(E), c, d)
	writeln(f, f'            <node type="{comparison_node_type(F)}">')
	prntvar(f, f'                ', d)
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
	
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', comparison_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), c, d)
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
	sequenc(f, f'                ', comparison_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), c, d)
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
	
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', comparison_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), c, d)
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
	sequenc(f, f'                ', comparison_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', comparison_node_type(E), c, d)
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
	sequenc(f, f'                ', comparison_node_type(C), a, b)
	sequenc(f, f'                ', comparison_node_type(E), c, d)
	writeln(f, f'            </node>')
	prntval(f, f'            ', 88)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

# 33x
def print_arithmetic_comparison_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
		sequenc(f, f'            ', arithmetic_node_type(C), a, b)
		sequenc(f, f'            ', arithmetic_node_type(E), c, d)
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	else:
		writeln(f, f'        <node type="Logical_And">')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', arithmetic_node_type(C), a, b)
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(D)}">')
		sequenc(f, f'                ', arithmetic_node_type(C), a, b)
		sequenc(f, f'                ', arithmetic_node_type(E), c, d)
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		sequenc(f, f'                ', arithmetic_node_type(E), c, d)
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 34x
def print_arithmetic_arithmetic_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', arithmetic_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', arithmetic_node_type(E), c, d)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 35x
def print_arithmetic_logical_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', arithmetic_node_type(C), a, b)
	sequenc(f, f'                ', arithmetic_node_type(E), c, d)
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
	sequenc(f, f'                ', arithmetic_node_type(C), a, b)
	sequenc(f, f'                ', arithmetic_node_type(E), c, d)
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
	sequenc(f, f'                ', arithmetic_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', arithmetic_node_type(E), c, d)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# ----------------------------------------------------------------------

# 36x
def print_logical_comparison_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
		sequenc(f, f'            ', logical_node_type(C), a, b)
		sequenc(f, f'            ', logical_node_type(E), c, d)
		prntval(f, f'            ', 88)
		writeln(f, f'        </node>')
	else:
		writeln(f, f'        <node type="Logical_And">')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		prntval(f, f'                ', 77)
		sequenc(f, f'                ', logical_node_type(C), a, b)
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(D)}">')
		sequenc(f, f'                ', logical_node_type(C), a, b)
		sequenc(f, f'                ', logical_node_type(E), c, d)
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="{comparison_node_type(F)}">')
		sequenc(f, f'                ', logical_node_type(E), c, d)
		prntval(f, f'                ', 88)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 37x
def print_logical_arithmetic_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', logical_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), c, d)
	prntval(f, f'                ', 88)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')

# 38x
def print_logical_logical_test(f, identifier, F, C, D, E):
	a = variable("a", [1])
	b = variable("b", [2])
	c = variable("c", [3])
	d = variable("d", [4])
	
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
	sequenc(f, f'                ', logical_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), c, d)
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
	sequenc(f, f'                ', logical_node_type(C), a, b)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{logical_node_type(F)}">')
	sequenc(f, f'                ', logical_node_type(E), c, d)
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

