import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

# 20x
def print_20x(f, idstr, value1, op, value2):
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="+({value1} {op} {value2})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Positive">')
	writeln(f, f'            <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'                ', value1)
	prntval(f, f'                ', value2)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="-({value1} {op} {value2})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Negative">')
	writeln(f, f'            <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'                ', value1)
	prntval(f, f'                ', value2)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_20x_file(filename, op):
	
	with open(filename, 'w') as f:
		print_header(f)
		print_20x(f, "0", 1, op, 2)
		print_20x(f, "1", 1, op, -2)
		print_20x(f, "2", -1, op, 2)
		print_20x(f, "3", -1, op, -2)

# ----------------------------------------------------------------------

# 20x
i = 0
arithmetic_operators = ['+', '-', '*', '/', '^', '%']
for comp in arithmetic_operators:
	filename = f"test_20{i}.xml"
	write_20x_file(filename, comp)
	i += 1
