import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

op_priorities = {'+': 0, '-': 0, '*': 1, '/': 1, '^': 2, '%': 2}

# 30x
def print_30x(f, idstr, value1, op1, value2, op2, value3, op3, value4):
	p1 = op_priorities[op1]
	p2 = op_priorities[op2]
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{value1} {op1} {value2} {op2} {value3} {op3} {value4}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'            ', value1)
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	prntval(f, f'                ', value2)
	writeln(f, f'                <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                    ', value3)
	prntval(f, f'                    ', value4)
	writeln(f, f'                </node>')
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{value1} {op1} {value2} {op2} ({value3} {op3} {value4})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'            ', value1)
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	prntval(f, f'                ', value2)
	writeln(f, f'                <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                    ', value3)
	prntval(f, f'                    ', value4)
	writeln(f, f'                </node>')
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{value1} {op1} ({value2} {op2} ({value3} {op3} {value4}))"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'            ', value1)
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	prntval(f, f'                ', value2)
	writeln(f, f'                <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                    ', value3)
	prntval(f, f'                    ', value4)
	writeln(f, f'                </node>')
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.3"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({value1} {op1} ({value2} {op2} ({value3} {op3} {value4})))"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'            ', value1)
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	prntval(f, f'                ', value2)
	writeln(f, f'                <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                    ', value3)
	prntval(f, f'                    ', value4)
	writeln(f, f'                </node>')
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.4"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({value1} {op1} {value2}) {op2} {value3} {op3} {value4}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op2)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'                ', value1)
	prntval(f, f'                ', value2)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                ', value3)
	prntval(f, f'                ', value4)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.5"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({value1} {op1} {value2}) {op2} ({value3} {op3} {value4})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op2)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'                ', value1)
	prntval(f, f'                ', value2)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{arithmetic_node_type(op3)}">')
	prntval(f, f'                ', value3)
	prntval(f, f'                ', value4)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.6"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="(({value1} {op1} {value2}) {op2} {value3}) {op3} {value4}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op3)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	writeln(f, f'                <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'                    ', value1)
	prntval(f, f'                    ', value2)
	writeln(f, f'                </node>')
	prntval(f, f'                ', value3)
	writeln(f, f'            </node>')
	prntval(f, f'            ', value4)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.7"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="((({value1} {op1} {value2}) {op2} {value3}) {op3} {value4})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op3)}">')
	writeln(f, f'            <node type="{arithmetic_node_type(op2)}">')
	writeln(f, f'                <node type="{arithmetic_node_type(op1)}">')
	prntval(f, f'                    ', value1)
	prntval(f, f'                    ', value2)
	writeln(f, f'                </node>')
	prntval(f, f'                ', value3)
	writeln(f, f'            </node>')
	prntval(f, f'            ', value4)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_30x_file(filename, op1, op2, op3):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		print_30x(f, "0",   1, op1,  2, op2,  3, op3,  4)
		print_30x(f, "1",   1, op1,  2, op2,  3, op3, -4)
		print_30x(f, "2",   1, op1,  2, op2, -3, op3,  4)
		print_30x(f, "3",   1, op1,  2, op2, -3, op3, -4)
		print_30x(f, "4",   1, op1, -2, op2,  3, op3,  4)
		print_30x(f, "5",   1, op1, -2, op2,  3, op3, -4)
		print_30x(f, "6",   1, op1, -2, op2, -3, op3,  4)
		print_30x(f, "7",   1, op1, -2, op2, -3, op3, -4)
		print_30x(f, "8",  -1, op1,  2, op2,  3, op3,  4)
		print_30x(f, "9",  -1, op1,  2, op2,  3, op3, -4)
		print_30x(f, "10", -1, op1,  2, op2, -3, op3,  4)
		print_30x(f, "11", -1, op1,  2, op2, -3, op3, -4)
		print_30x(f, "12", -1, op1, -2, op2,  3, op3,  4)
		print_30x(f, "13", -1, op1, -2, op2,  3, op3, -4)
		print_30x(f, "14", -1, op1, -2, op2, -3, op3,  4)
		print_30x(f, "15", -1, op1, -2, op2, -3, op3, -4)
		

# ----------------------------------------------------------------------

# 30x
ops1 = ['+', '-']
ops2 = ['*', '/']
ops3 = ['^', '%']

n = 0
for i in range(0, len(ops1)):
	op1 = ops1[i]
	
	for j in range(0, len(ops2)):
		op2 = ops2[j]
		
		for k in range(0, len(ops3)):
			op3 = ops3[j]
			
			write_30x_file(f"test_30{n}.xml", op1, op2, op3)
			
			n += 1
