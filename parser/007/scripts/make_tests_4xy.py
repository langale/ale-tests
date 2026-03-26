import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_double_test(f, identifier, op1, op2, left, var1, var2, right):
	
	left_str = str(left[0])
	for l in left[1:]:
		left_str += f" {op1} " + str(l)
	
	right_str = str(right[0])
	for r in right[1:]:
		right_str += f" {op2} " + str(r)
	
	input1 = f"{left_str} {op1} {var1} {op2} {right_str}"
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="{input1}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(op1)}">')
	prntval(f, f'                ', left)
	prntval(f, f'                ', var1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op2)}">')
	prntval(f, f'                ', var1)
	prntval(f, f'                ', right)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	input2 = f"{left_str} {op1} {var1} and {var2} {op2} {right_str}"
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="{input2}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(op1)}">')
	prntval(f, f'                ', left)
	prntval(f, f'                ', var1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op2)}">')
	prntval(f, f'                ', var2)
	prntval(f, f'                ', right)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def print_double_file(filename, op1, op2):
	with open(filename, 'w') as f:
		print_header(f)
		print_double_test(f, "0",  op1, op2, [10],     variable("a", []    ), variable("b", []    ), [150     ])
		print_double_test(f, "1",  op1, op2, [10, 50], variable("a", []    ), variable("b", []    ), [150     ])
		print_double_test(f, "2",  op1, op2, [10],     variable("a", []    ), variable("b", []    ), [150, 200])
		print_double_test(f, "3",  op1, op2, [10, 50], variable("a", []    ), variable("b", []    ), [150, 200])
		print_double_test(f, "4",  op1, op2, [10],     variable("a", [1]   ), variable("b", [2]   ), [150     ])
		print_double_test(f, "5",  op1, op2, [10, 50], variable("a", [1]   ), variable("b", [2]   ), [150     ])
		print_double_test(f, "6",  op1, op2, [10],     variable("a", [1]   ), variable("b", [2]   ), [150, 200])
		print_double_test(f, "7",  op1, op2, [10, 50], variable("a", [1]   ), variable("b", [2]   ), [150, 200])
		print_double_test(f, "8",  op1, op2, [10],     variable("a", [1, 2]), variable("b", [3, 4]), [150     ])
		print_double_test(f, "9",  op1, op2, [10, 50], variable("a", [1, 2]), variable("b", [3, 4]), [150     ])
		print_double_test(f, "10", op1, op2, [10],     variable("a", [1, 2]), variable("b", [3, 4]), [150, 200])
		print_double_test(f, "11", op1, op2, [10, 50], variable("a", [1, 2]), variable("b", [3, 4]), [150, 200])


def print_triple_test(f, identifier, op1, op2, op3, left, var1, var2, right, third):
	
	left_str = str(left[0])
	for l in left[1:]:
		left_str += f" {op1} " + str(l)
	
	right_str = str(right[0])
	for r in right[1:]:
		right_str += f" {op2} " + str(r)
	
	third_str = str(third[0])
	for t in third[1:]:
		third_str += f" {op3} " + str(t)
	
	input1 = f"{left_str} {op1} {var1} {op2} {right_str} {op3} {third_str}"
	
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.0"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="{input1}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(op1)}">')
	prntval(f, f'                ', left)
	prntval(f, f'                ', var1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op2)}">')
	prntval(f, f'                ', var1)
	prntval(f, f'                ', right)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op3)}">')
	prntval(f, f'                ', right[-1])
	prntval(f, f'                ', third)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	input2 = f"{left_str} {op1} {var1} and {var2} {op2} {right_str} {op3} {third_str}"
	writeln(f, f'<test')
	writeln(f, f'    id="{identifier}.1"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="{input2}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{comparison_node_type(op1)}">')
	prntval(f, f'                ', left)
	prntval(f, f'                ', var1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op2)}">')
	prntval(f, f'                ', var2)
	prntval(f, f'                ', right)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(op3)}">')
	prntval(f, f'                ', right[-1])
	prntval(f, f'                ', third)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def print_triple_file(filename, op1, op2, op3):
	with open(filename, 'w') as f:
		print_header(f)
		print_triple_test(f, "0",  op1, op2, op3, [10],     variable("a", []    ), variable("b", []    ), [150     ], [400])
		print_triple_test(f, "1",  op1, op2, op3, [10, 50], variable("a", []    ), variable("b", []    ), [150     ], [400])
		print_triple_test(f, "2",  op1, op2, op3, [10],     variable("a", []    ), variable("b", []    ), [150, 200], [400])
		print_triple_test(f, "3",  op1, op2, op3, [10, 50], variable("a", []    ), variable("b", []    ), [150, 200], [400])
		print_triple_test(f, "4",  op1, op2, op3, [10],     variable("a", [1]   ), variable("b", [2]   ), [150     ], [400])
		print_triple_test(f, "5",  op1, op2, op3, [10, 50], variable("a", [1]   ), variable("b", [2]   ), [150     ], [400])
		print_triple_test(f, "6",  op1, op2, op3, [10],     variable("a", [1]   ), variable("b", [2]   ), [150, 200], [400])
		print_triple_test(f, "7",  op1, op2, op3, [10, 50], variable("a", [1]   ), variable("b", [2]   ), [150, 200], [400])
		print_triple_test(f, "8",  op1, op2, op3, [10],     variable("a", [1, 2]), variable("b", [3, 4]), [150     ], [400])
		print_triple_test(f, "9",  op1, op2, op3, [10, 50], variable("a", [1, 2]), variable("b", [3, 4]), [150     ], [400])
		print_triple_test(f, "10", op1, op2, op3, [10],     variable("a", [1, 2]), variable("b", [3, 4]), [150, 200], [400])
		print_triple_test(f, "11", op1, op2, op3, [10, 50], variable("a", [1, 2]), variable("b", [3, 4]), [150, 200], [400])

# ----------------------------------------------------------------------

comparison_ops = ['<', '<=', '>', '>=', '==', '!=']

# ----------------------------------------------------------------------

print_double_file("test_400.xml", "<", "<=")
print_triple_file("test_401.xml", "<", "<=", "<")
print_triple_file("test_402.xml", "<=", "<", "<=")

print_double_file("test_403.xml", ">", ">=")
print_triple_file("test_404.xml", ">", ">=", ">")
print_triple_file("test_405.xml", ">=", ">", ">=")

print_double_file("test_410.xml", "<", ">")
print_triple_file("test_411.xml", "<", ">", "<")
print_double_file("test_412.xml", "<=", ">=")
print_triple_file("test_413.xml", "<=", ">=", "<=")

print_double_file("test_420.xml", ">", "<")
print_triple_file("test_421.xml", ">", "<", ">")
print_double_file("test_422.xml", ">=", "<=")
print_triple_file("test_423.xml", ">=", "<=", ">=")

i = 0
for op in comparison_ops:
	if op == "==" or op == "!=":
		continue
	
	print_triple_file(f"test_43{i}.xml", "==", op, "==")
	print_triple_file(f"test_43{i + 1}.xml", op, "==", op)
	i += 2

i = 0
for op in comparison_ops:
	if op == "==" or op == "!=":
		continue
	
	print_triple_file(f"test_44{i}.xml", "!=", op, "!=")
	print_triple_file(f"test_44{i + 1}.xml", op, "!=", op)
	i += 2

print_triple_file(f"test_450.xml", "==", "!=", "==")
print_triple_file(f"test_451.xml", "!=", "==", "!=")
