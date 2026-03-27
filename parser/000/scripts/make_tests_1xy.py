import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

op_priorities = {'+': 0, '-': 0, '*': 1, '/': 1, '^': 2, '%': 2}

# 10x
def print_10x(f, idstr, value1, op1, value2, op2, value3):
	p1 = op_priorities[op1]
	p2 = op_priorities[op2]
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{value1} {op1} {value2} {op2} {value3}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	if p1 < p2:
		writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
		prntval(f, f'            ', value1)
		writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
		prntval(f, f'                ', value2)
		prntval(f, f'                ', value3)
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
	elif p1 == p2:
		writeln(f, f'        <node type="{arithmetic_node_type(op2)}">')
		writeln(f, f'            <node type="{arithmetic_node_type(op1)}">')
		prntval(f, f'                ', value1)
		prntval(f, f'                ', value2)
		writeln(f, f'            </node>')
		prntval(f, f'            ', value3)
		writeln(f, f'        </node>')
	elif p1 > p2:
		writeln(f, f'        <node type="{arithmetic_node_type(op2)}">')
		writeln(f, f'            <node type="{arithmetic_node_type(op1)}">')
		prntval(f, f'                ', value1)
		prntval(f, f'                ', value2)
		writeln(f, f'            </node>')
		prntval(f, f'            ', value3)
		writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{value1} {op1} ({value2} {op2} {value3})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'            ', value1)
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	prntval(f, f'                ', value2)
	prntval(f, f'                ', value3)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({value1} {op1} {value2}) {op2} {value3}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op2)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'                ', value1)
	prntval(f, f'                ', value2)
	writeln(f, f'            </node>')
	prntval(f, f'            ', value3)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_10x_file(filename, op1, op2):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		print_10x(f, "0",  1, op1,  2, op2,  3)
		print_10x(f, "1",  1, op1,  2, op2, -3)
		print_10x(f, "2",  1, op1, -2, op2,  3)
		print_10x(f, "3",  1, op1, -2, op2, -3)
		print_10x(f, "4", -1, op1,  2, op2,  3)
		print_10x(f, "5", -1, op1,  2, op2, -3)
		print_10x(f, "6", -1, op1, -2, op2,  3)
		print_10x(f, "7", -1, op1, -2, op2, -3)
		

# ----------------------------------------------------------------------

# 10x
arithmetic_operators = ['+', '-', '*', '/', '^', '%']
for i in range(0, len(arithmetic_operators)):
	op1 = arithmetic_operators[i]
	
	for j in range(i + 1, len(arithmetic_operators)):
		op2 = arithmetic_operators[j]
		
		write_10x_file(f"test_1{i}{j}.xml", op1, op2)
