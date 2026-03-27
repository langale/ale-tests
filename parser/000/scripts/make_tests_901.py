import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def make_unexpected_error(op):
	return f"Unexpected_{arithmetic_plain_name(op)}"

def print_901(f, idstr, val1, op, val2):
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{val1} {op} ) {val2}"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Expression_Arithmetic_4" type="Unexpected_Parenthesis_Right" token_number="2"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_901_file(filename):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		N = len(arithmetic_operators)
		
		k = 0
		for i in range(0, N):
			op = arithmetic_operators[i]
			
			print_901(f, f"{k}", 1, op, 2)
			
			k += 1
		

# ----------------------------------------------------------------------

arithmetic_operators = ['+', '-', '*', '/', '^', '%']

# 901
write_901_file("test_901.xml")
