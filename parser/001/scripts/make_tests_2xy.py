import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test_logical(f, idstr, op1, op2):
	
	if op2 == "not":
		writeln(f, f'<test')
		writeln(f, f'    id="{idstr}.0"')
		writeln(f, f'    rule="parse_boolean_expression"')
		writeln(f, f'    input="true {op1} {op2} true"')
		writeln(f, f'    result="MatchedRule"')
		writeln(f, f'>')
		writeln(f, f'    <tree>')
		writeln(f, f'        <node type="{logical_node_type(op1)}">')
		writeln(f, f'            <node type="Literal_True"></node>')
		writeln(f, f'            <node type="{logical_node_type(op2)}">')
		writeln(f, f'                <node type="Literal_True"></node>')
		writeln(f, f'            </node>')
		writeln(f, f'        </node>')
		writeln(f, f'    </tree>')
		writeln(f, f'</test>')
		writeln(f, f'')
		writeln(f, f'<test')
		writeln(f, f'    id="{idstr}.1"')
		writeln(f, f'    rule="parse_boolean_expression"')
		writeln(f, f'    input="{op2} true {op1} false"')
		writeln(f, f'    result="MatchedRule"')
		writeln(f, f'>')
		writeln(f, f'    <tree>')
		writeln(f, f'        <node type="{logical_node_type(op1)}">')
		writeln(f, f'            <node type="{logical_node_type(op2)}">')
		writeln(f, f'                <node type="Literal_True"></node>')
		writeln(f, f'            </node>')
		writeln(f, f'            <node type="Literal_False"></node>')
		writeln(f, f'        </node>')
		writeln(f, f'    </tree>')
		writeln(f, f'</test>')
		writeln(f, f'')
		
	else:
		writeln(f, f'<test')
		writeln(f, f'    id="{idstr}.0"')
		writeln(f, f'    rule="parse_boolean_expression"')
		writeln(f, f'    input="true {op1} false {op2} true"')
		writeln(f, f'    result="MatchedRule"')
		writeln(f, f'>')
		writeln(f, f'    <tree>')
		writeln(f, f'        <node type="Logical_Or">')
		if op1 == "or":
			writeln(f, f'            <node type="Literal_True"></node>')
			writeln(f, f'            <node type="Logical_And">')
			writeln(f, f'                <node type="Literal_False"></node>')
			writeln(f, f'                <node type="Literal_True"></node>')
			writeln(f, f'            </node>')
		elif op1 == "and":
			writeln(f, f'            <node type="Logical_And">')
			writeln(f, f'                <node type="Literal_True"></node>')
			writeln(f, f'                <node type="Literal_False"></node>')
			writeln(f, f'            </node>')
			writeln(f, f'            <node type="Literal_True"></node>')
		writeln(f, f'        </node>')
		writeln(f, f'    </tree>')
		writeln(f, f'</test>')
		writeln(f, f'')

def print_test_comparison(f, idstr, log, comp, value1, value2):
	input_str = f""
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="parse_boolean_expression"')
	writeln(f, f'    input="9 {comp} {value1} {log} {value2} {comp} 7"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{logical_node_type(log)}">')
	writeln(f, f'            <node type="{comparison_node_type(comp)}">')
	prntval(f, f'                ', 9)
	prntval(f, f'                ', value1)
	writeln(f, f'            </node>')
	writeln(f, f'            <node type="{comparison_node_type(comp)}">')
	prntval(f, f'                ', value2)
	prntval(f, f'                ', 7)
	writeln(f, f'            </node>')
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def write_test_file(filename, op1, op2, op2_type):
	
	with open(filename, 'w') as f:
		
		print_header(f)
		
		if op2_type == LOGICAL():
			print_test_logical(f, "0", op1, op2)
		
		elif op2_type == COMPARISON():
			print_test_comparison(f, "1", op1, op2, True, True)
			print_test_comparison(f, "2", op1, op2, True, False)
			print_test_comparison(f, "3", op1, op2, False, True)
			print_test_comparison(f, "4", op1, op2, False, False)
			
			print_test_comparison(f, "5", op1, op2, 1, 100)
			print_test_comparison(f, "6", op1, op2, -5, 100)
			print_test_comparison(f, "7", op1, op2, 100, -50)
			print_test_comparison(f, "8", op1, op2, -100, -50)

# ----------------------------------------------------------------------

comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for log1 in logical_ops:
	
	j = 0
	
	if log1 == "and":
		write_test_file(f"test_2{i}{j}.xml", log1, "or", LOGICAL())
		j += 1
		write_test_file(f"test_2{i}{j}.xml", log1, "not", LOGICAL())
		j += 1
	
	if log1 == "or":
		j += 1
		write_test_file(f"test_2{i}{j}.xml", log1, "not", LOGICAL())
		j += 1
	
	for comp in comparison_ops:
		write_test_file(f"test_2{i}{j}.xml", log1, comp, COMPARISON())
		j += 1
	
	i += 1
