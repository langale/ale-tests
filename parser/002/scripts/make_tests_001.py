import numpy as np
import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def expr_func(k, op):
	return f"{{ {2*k + 1} {op} {2*k + 2} }}"

def print_test(f, idstr, exprs_):
	
	n_perms = 10
	if len(exprs_) == 1:
		n_perms = 1
	elif len(exprs_) == 2:
		n_perms = 2
	
	for i in range(0, n_perms):
		
		exprs = np.random.permutation(exprs_)
		
		expr_str = "a"
		for k_str, op in exprs:
			k = int(k_str)
			expr_str += "_" + expr_func(k, op)
		
		N = len(exprs)
		idxs_order = list(range(N - 1, -1, -1))
		idxs_str = idxs_order_list_to_string(idxs_order)
		
		writeln(f, f'<test')
		writeln(f, f'    id="{idstr}.{i}"')
		writeln(f, f'    rule="parse_variable_literal_subscripted"')
		writeln(f, f'    input="{expr_str}"')
		writeln(f, f'    result="MatchedRule"')
		writeln(f, f'>')
		writeln(f, f'    <tree>')
		writeln(f, f'        <node type="Subscripted_Variable" m_name="a" m_indices_order="{idxs_str}">')
		for k_str, op in exprs:
			k = int(k_str)
			writeln(f, f'            <node type="{node_type(op)}">')
			prntval(f, f'                ', 2*k + 1)
			prntval(f, f'                ', 2*k + 2)
			writeln(f, f'            </node>')
		writeln(f, f'        </node>')
		writeln(f, f'    </tree>')
		writeln(f, f'</test>')
		writeln(f, f'')
		
		i += 1

def print_test_full(f):
	arithmetic_operators = ['+', '-', '*', '/', '^', '%']
	
	for i in range(0, len(arithmetic_operators)):
		
		exprs = []
		for j in range(0, i + 1):
			exprs.append( (j, arithmetic_operators[j]) )
		
		print_test(f, f"{i}", exprs)


np.random.seed(42)

with open("test_001.xml", 'w') as f:
	print_header(f)
	print_test_full(f)
