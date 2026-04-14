import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, idstr, variables):
	
	var_list = str(variables[0])
	for var in variables[1:]:
		var_list += ", " + str(var)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.0"')
	writeln(f, f'    rule="Parse_Assignation"')
	writeln(f, f'    input="{var_list} = 1;"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Assignation">')
	if len(variables) > 1:
		writeln(f, f'            <node type="Comma_Separated_Group">')
		for var in variables:
			prntval(f, f'                ', var)
		writeln(f, f'            </node>')
	else:
		prntval(f, f'            ', variables[0])
	prntval(f, f'            ', 1)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}.1"')
	writeln(f, f'    rule="Parse_Assignation"')
	writeln(f, f'    input="{var_list} = -1;"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Assignation">')
	if len(variables) > 1:
		writeln(f, f'            <node type="Comma_Separated_Group">')
		for var in variables:
			prntval(f, f'                ', var)
		writeln(f, f'            </node>')
	else:
		prntval(f, f'            ', variables[0])
	prntval(f, f'            ', 1)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

# ----------------------------------------------------------------------

a = variable("a", [])
b = variable("b", [])
c = variable("c", [])
d = variable("d", [])

a_50 = variable("a", [50])
b_51 = variable("b", [51])
c_52 = variable("c", [52])
d_53 = variable("d", [53])

a_50_51 = variable("a", [50, 51])
b_52_53 = variable("b", [52, 53])
c_54_55 = variable("c", [54, 55])
d_56_57 = variable("d", [56, 57])

a_50_51_52 = variable("a", [50, 51, 52])
b_53_54_55 = variable("b", [53, 54, 55])
c_56_57_58 = variable("c", [56, 57, 58])
d_59_60_61 = variable("d", [59, 60, 61])

with open("test_000.xml", 'w') as f:
	print_header(f)
	print_test(f, "0", [a])
	print_test(f, "1", [a_50])
	print_test(f, "2", [a_50_51])
	print_test(f, "3", [a_50_51_52])

with open("test_100.xml", 'w') as f:
	print_header(f)
	print_test(f, "0", [a, b])
	print_test(f, "1", [a, b, c])
	print_test(f, "2", [a_50, b_51])
	print_test(f, "3", [a_50, b_51, c_52])
	print_test(f, "4", [a_50_51, b_52_53])
	print_test(f, "5", [a_50_51_52, b_53_54_55, c_56_57_58])

with open("test_200.xml", 'w') as f:
	seqA = sequence(a_50, ",", b_51)
	seqB = sequence(c_52, ",", d_53)
	print_header(f)
	print_test(f, "0", [seqA])
	print_test(f, "1", [seqA, seqB])

with open("test_300.xml", 'w') as f:
	seqA = sequence(a_50, ",", b_51)
	seqB = sequence(c_52, ",", d_53)
	print_header(f)
	print_test(f, "0", [c, seqA])
	print_test(f, "1", [b, seqA])
	print_test(f, "2", [seqA, c])
	print_test(f, "3", [seqA, b])
	print_test(f, "4", [b, seqA, c])
	print_test(f, "5", [c, seqA, b])
	
	print_test(f, "6",  [c, seqA, seqB])
	print_test(f, "7",  [seqA, seqB, d])
	print_test(f, "8",  [c, seqA, seqB, d])
	
	print_test(f, "9",  [seqA, c, seqB])
	print_test(f, "10", [seqA, d, seqB])
	
	print_test(f, "11", [seqA, d_53, seqB])
	print_test(f, "12", [seqA, d_56_57, seqB])
	print_test(f, "13", [seqA, d_59_60_61, seqB])
