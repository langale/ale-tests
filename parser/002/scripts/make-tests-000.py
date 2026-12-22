import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_for_rule(f, idstr, simplevar, var):
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="Parse_Variable_Literal"')
	writeln(f, f'    input="{var}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'    exceptions="short_input"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', simplevar)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="{var}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', var)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.2"')
	writeln(f, f'    rule="Parse_Variable_Literal_Types"')
	writeln(f, f'    input="{var}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', var)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def print_test(f):
	a = variable("a", [])
	a_1 = variable("a", [1])
	a_1_2 = variable("a", [1, 2])
	a_1_2_3 = variable("a", [1, 2, 3])
	
	writeln(f, f'<test')
	writeln(f, f'    id="0"')
	writeln(f, f'    rule="Parse_Variable_Literal"')
	writeln(f, f'    input="{a}"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	prntval(f, f'        ', a)
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	print_for_rule(f, "1", a, a_1)
	print_for_rule(f, "2", a, a_1_2)
	print_for_rule(f, "3", a, a_1_2_3)

with open("test-000.xml", 'w') as f:
	print_header(f)
	print_test(f)
