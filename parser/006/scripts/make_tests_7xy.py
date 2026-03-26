import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_sequences(f, idstr, seq1, op, seq2):
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{seq1} {op} {seq2}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'            ', seq1)
	prntval(f, f'            ', seq2)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def print_sequences_paren(f, idstr, seq1, op, seq2):
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({seq1}) {op} {seq2}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'            ', seq1)
	prntval(f, f'            ', seq2)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="{seq1} {op} ({seq2})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'            ', seq1)
	prntval(f, f'            ', seq2)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.3"')
	writeln(f, f'    rule="parse_arithmetic_expression"')
	writeln(f, f'    input="({seq1}) {op} ({seq2})"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{arithmetic_node_type(op)}">')
	prntval(f, f'            ', seq1)
	prntval(f, f'            ', seq2)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_70x_file(filename, func, op):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for op1 in arithmetic_ops:
			a_50 = variable("a", [50])
			b_51 = variable("b", [51])
			seqA = sequence(a_50, op1, b_51)
			
			for op2 in arithmetic_ops:
				
				c_52 = variable("c", [52])
				d_53 = variable("d", [53])
				seqB = sequence(c_52, op2, d_53)
				
				func(f, f"{i}", seqA, op, seqB)
				
				i += 1

def write_71x_file(filename, func, op):
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for opA_1 in arithmetic_ops:
			a_50 = variable("a", [50])
			b_51 = variable("b", [51])
			seqA_1 = sequence(a_50, opA_1, b_51)
			c_52 = variable("c", [52])
			d_53 = variable("d", [53])
			seqA_2 = sequence(c_52, opA_1, d_53)
			
			for opA_2 in arithmetic_ops:
				seqA = sequence(seqA_1, opA_2, seqA_2)
				
				for opB_1 in arithmetic_ops:
					e_50 = variable("a", [50])
					f_51 = variable("b", [51])
					seqB_1 = sequence(e_50, opB_1, f_51)
					g_52 = variable("c", [52])
					h_53 = variable("d", [53])
					seqB_2 = sequence(g_52, opB_1, h_53)
					
					for opB_2 in arithmetic_ops:
						seqB = sequence(seqB_1, opB_2, seqB_2)
						
						func(f, f"{i}", seqA, op, seqB)
						
						i += 1

# ----------------------------------------------------------------------

arithmetic_ops = ['+', '-', '*', '/', '^', '%']

# 70x
i = 0
for op in arithmetic_ops:
	filename = f"test_70{i}.xml"
	write_70x_file(filename, print_sequences, op)
	
	filename = f"test_71{i}.xml"
	write_70x_file(filename, print_sequences_paren, op)
	
	i += 1

# 72x
i = 0
for op in arithmetic_ops:
	filename = f"test_72{i}.xml"
	write_71x_file(filename, print_sequences, op)
	
	filename = f"test_73{i}.xml"
	write_71x_file(filename, print_sequences_paren, op)
	
	i += 1
