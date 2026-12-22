import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, op):
	
	a05 = variable("a", [5])
	a10 = variable("a", [10])
	b10 = variable("b", [10])
	
	seqA = sequence(a05, op, a10)
	seqB = sequence(a05, op, b10)
	
	writeln(f, f'<test')
	writeln(f, f'    id="0"')
	if is_arithmetic(op):
		writeln(f, f'    rule="Parse_Expression_Arithmetic"')
	elif is_logical(op) or is_comparison(op):
		writeln(f, f'    rule="Parse_Expression_Boolean"')
	else:
		writeln(f, f'    rule="Parse_Sequence"')
	writeln(f, f'    input="{seqA}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', seqA)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="1"')
	if is_arithmetic(op):
		writeln(f, f'    rule="Parse_Expression_Arithmetic"')
	elif is_logical(op) or is_comparison(op):
		writeln(f, f'    rule="Parse_Expression_Boolean"')
	else:
		writeln(f, f'    rule="Parse_Sequence"')
	writeln(f, f'    input="{seqB}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', seqB)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_test(f, op):
	with open(filename, 'w') as f:
		print_header(f)
		
		print_test(f, op)

arithmetic_operators = ['+', '-', '*', '/', '^', '%']
comparison_operators = ['<', '<=', '>', '>=', '==', '!=']
logical_operators = ['and', 'or']

i = 0
filename = f"test-0{i:02}.xml"
write_test(filename, ",")

i = 1
for op in arithmetic_operators:
	filename = f"test-0{i:02}.xml"
	write_test(filename, op)
	i += 1

for op in logical_operators:
	filename = f"test-0{i:02}.xml"
	write_test(filename, op)
	i += 1

for op in comparison_operators:
	filename = f"test-0{i:02}.xml"
	write_test(filename, op)
	i += 1
