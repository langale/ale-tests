import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, idstr, op1, op2, op3):
	
	a = variable("a", [1, 2])
	b = variable("b", [3, 4])
	c = variable("c", [5, 6])
	d = variable("d", [7, 8])
	
	seqA = sequence(a, op2, b)
	seqB = sequence(c, op3, d)
	seq = sequence(seqA, op1, seqB)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	if is_arithmetic(op):
		writeln(f, f'    rule="Parse_Expression_Arithmetic"')
	elif is_logical(op) or is_comparison(op):
		writeln(f, f'    rule="Parse_Expression_Boolean"')
	else:
		writeln(f, f'    rule="Parse_Sequence"')
	writeln(f, f'    input="{seq}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', seq)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_test(f, op1):
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for op2 in all_ops:
			j = 0
			for op3 in all_ops:
				
				print_test(f, f"{i}.{j}", op1, op2, op3)
				j += 1
			
			i += 1

arithmetic_operators = ['+', '-', '*', '/', '^', '%']
comparison_operators = ['<', '<=', '>', '>=', '==', '!=']
logical_operators = ['and', 'or']

all_ops = arithmetic_operators + comparison_operators + logical_operators

i = 1
for op in arithmetic_operators:
	filename = f"test_1{i:02}.xml"
	write_test(filename, op)
	i += 1

for op in logical_operators:
	filename = f"test_1{i:02}.xml"
	write_test(filename, op)
	i += 1

for op in comparison_operators:
	filename = f"test_1{i:02}.xml"
	write_test(filename, op)
	i += 1
