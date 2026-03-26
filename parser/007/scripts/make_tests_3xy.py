import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, idstr, arithm1, var1, comp1, log, var2, comp2, arithm2):
	input_str = f"1 {arithm1} {var1} {comp1} 100 {log} {var2} {comp2} 5 {arithm2} 6"
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="{input_str}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{logical_node_type(log)}">')
	writeln(f, f'            <node type="{comparison_node_type(comp1)}">')
	writeln(f, f'                <node type="{arithmetic_node_type(arithm1)}">')
	prntval(f, f'                    ', 1)
	prntval(f, f'                    ', var1)
	writeln(f, f'                </node>')
	prntval(f, f'                ', 100)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(comp2)}">')
	prntval(f, f'                ', var2)
	writeln(f, f'                <node type="{arithmetic_node_type(arithm2)}">')
	prntval(f, f'                    ', 5)
	prntval(f, f'                    ', 6)
	writeln(f, f'                </node>')
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_test_file(filename, log, comp1):
	
	arithmetic_ops = ['+', '-', '*', '/', '^', '%']
	comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
	
	with open(filename, 'w') as f:
		
		print_header(f)
		
		i = 0
		for arithm1 in arithmetic_ops:
			j = 0
			for arithm2 in arithmetic_ops:
				k = 0
				for comp2 in comparison_ops:
					
					idstr = f"{i}.{j}.{k}"
					
					print_test(f, idstr, arithm1, variable("a", []      ), comp1, log, variable("b", []      ), comp2, arithm2)
					# ~ print_test(f, idstr, arithm1, variable("a", [50]    ), comp1, log, variable("b", [51]    ), comp2, arithm2)
					print_test(f, idstr, arithm1, variable("a", [50, 51]), comp1, log, variable("b", [51, 52]), comp2, arithm2)
					
					k += 1
				
				j += 1
			
			i += 1

# ----------------------------------------------------------------------

comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for log in logical_ops:
	
	j = 0
	for comp in comparison_ops:
		
		write_test_file(f"test_3{i}{j}.xml", log, comp)
		
		j += 1
	
	i += 1
