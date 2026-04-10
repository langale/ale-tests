import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def make_unexpected_error(op):
	return f"Unexpected_{arithmetic_plain_name(op)}"

def print_910(f, idstr, val1, op1, op2, val2):
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{val1} {op1} ( {op2} {val2} )"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Expression_Arithmetic_7" type="{make_unexpected_error(op2)}" token_number="3"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_910_file(filename):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		N = len(arithmetic_operators)
		
		k = 0
		for i in range(0, N):
			op1 = arithmetic_operators[i]
			
			for j in range(2, N):
				op2 = arithmetic_operators[j]
				
				print_910(f, f"{k}", 1, op1, op2, 2)
				
				k += 1
		

# ----------------------------------------------------------------------

arithmetic_operators = ['+', '-', '*', '/', '^', '%']

# 910
write_910_file("test_910.xml")
