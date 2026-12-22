import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, idstring, main_op, op):
	
	u1 = variable("u", [1])
	v1 = variable("v", [2])
	
	un = variable("w", ["n"])
	vn = variable("x", ["m"])
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstring}.0"')
	writeln(f, f'    rule="Parse_Expression_Boolean"')
	writeln(f, f'    input="({u1} {op} {v1}) {main_op} ... {main_op} ({un} {op} {vn})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Sequence" operator="{node_type(main_op)}" depth="0">')
	writeln(f, f'            <node type="{node_type(op)}">')
	prntval(f, f'                ', u1)
	prntval(f, f'                ', v1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{node_type(op)}">')
	prntval(f, f'                ', un)
	prntval(f, f'                ', vn)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstring}.1"')
	writeln(f, f'    rule="Parse_Expression_Boolean"')
	writeln(f, f'    input="{u1} {op} {v1} {main_op} ... {main_op} {un} {op} {vn}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Logical_And">')
	writeln(f, f'            <node type="{node_type(op)}">')
	prntval(f, f'                ', u1)
	prntval(f, f'                ', v1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="Sequence" operator="{node_type(main_op)}" depth="0">')
	prntval(f, f'                ', v1)
	prntval(f, f'                ', un)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{node_type(op)}">')
	prntval(f, f'                ', un)
	prntval(f, f'                ', vn)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstring}.2"')
	writeln(f, f'    rule="Parse_Expression_Boolean"')
	writeln(f, f'    input="{u1} {op} ({v1} {main_op} ... {main_op} {un}) {op} {vn}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{node_type(op)}">')
	prntval(f, f'            ', u1)
	writeln(f, f'            <node type="Sequence" operator="{node_type(main_op)}" depth="0">')
	prntval(f, f'                ', v1)
	prntval(f, f'                ', un)
	writeln(f, f'            </node>')
	prntval(f, f'            ', vn)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_test(filename, main_op):
	global arithmetic_operators
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for op in comparison_operators:
			print_test(f, f"{i}", main_op, op)
			i += 1


comparison_operators = ['<', '<=', '>', '>=', '==', '!=']
arithmetic_operators = ['+', '-', '*', '/', '^', '%']

i = 0
for main_op in comparison_operators:
	filename = f"test-03{i}.xml"
	write_test(filename, main_op)
	i += 1
