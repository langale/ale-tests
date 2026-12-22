import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f, idstr, variables, values):
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="Parse_Assignation"')
	writeln(f, f'    input="{variables} = {values};"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Assignation">')
	prntval(f, f'            ', variables)
	prntval(f, f'            ', values)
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

values5 = commaseparatedgroup([1, 2, 3, 4, 5])
valuesm5 = commaseparatedgroup([-5, -4, -3, -2, -1])

seqA = sequence(a_50, ",", b_51)
seqB = sequence(c_52, ",", d_53)
seqAA = sequence(sequence(a_50_51, ",", b_52_53), ",", sequence(c_54_55, ",", d_56_57))

seq1to5 = sequence(1, ",", 5)
valuesseq = commaseparatedgroup([1, 2, seq1to5, 4, 5])
valuesmseq = commaseparatedgroup([-5, -4, seq1to5, -2, -1])


with open("test-000.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([a]), 1)
	print_test(f, "0.1", commaseparatedgroup([a]), -1)
	print_test(f, "1.0", commaseparatedgroup([a_50]), 1)
	print_test(f, "1.1", commaseparatedgroup([a_50]), -1)
	print_test(f, "2.0", commaseparatedgroup([a_50_51]), 1)
	print_test(f, "2.1", commaseparatedgroup([a_50_51]), -1)
	print_test(f, "3.0", commaseparatedgroup([a_50_51_52]), 1)
	print_test(f, "3.1", commaseparatedgroup([a_50_51_52]), -1)

with open("test-100.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([a, b]), 1)
	print_test(f, "0.1", commaseparatedgroup([a, b]), -1)
	print_test(f, "1.0", commaseparatedgroup([a, b, c]), 1)
	print_test(f, "1.1", commaseparatedgroup([a, b, c]), -1)
	print_test(f, "2.0", commaseparatedgroup([a_50, b_51]), 1)
	print_test(f, "2.1", commaseparatedgroup([a_50, b_51]), -1)
	print_test(f, "3.0", commaseparatedgroup([a_50, b_51, c_52]), 1)
	print_test(f, "3.1", commaseparatedgroup([a_50, b_51, c_52]), -1)
	print_test(f, "4.0", commaseparatedgroup([a_50_51, b_52_53]), 1)
	print_test(f, "4.1", commaseparatedgroup([a_50_51, b_52_53]), -1)
	print_test(f, "5.0", commaseparatedgroup([a_50_51_52, b_53_54_55, c_56_57_58]), 1)
	print_test(f, "5.1", commaseparatedgroup([a_50_51_52, b_53_54_55, c_56_57_58]), -1)

with open("test-200.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([seqA]), 1)
	print_test(f, "0.1", commaseparatedgroup([seqA]), -1)
	print_test(f, "1.0", commaseparatedgroup([seqA, seqB]), 1)
	print_test(f, "1.1", commaseparatedgroup([seqA, seqB]), -1)

with open("test-201.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([seqAA]), 1)
	print_test(f, "0.1", commaseparatedgroup([seqAA]), -1)
	print_test(f, "1.0", commaseparatedgroup([seqAA, seqB]), 1)
	print_test(f, "1.1", commaseparatedgroup([seqAA, seqB]), -1)
	print_test(f, "1.2", commaseparatedgroup([seqB, seqAA]), 1)
	print_test(f, "1.3", commaseparatedgroup([seqB, seqAA]), -1)

with open("test-300.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([c, seqA]), 1)
	print_test(f, "0.1", commaseparatedgroup([c, seqA]), -1)
	print_test(f, "1.0", commaseparatedgroup([b, seqA]), 1)
	print_test(f, "1.1", commaseparatedgroup([b, seqA]), -1)
	print_test(f, "2.0", commaseparatedgroup([seqA, c]), 1)
	print_test(f, "2.1", commaseparatedgroup([seqA, c]), -1)
	print_test(f, "3.0", commaseparatedgroup([seqA, b]), 1)
	print_test(f, "3.1", commaseparatedgroup([seqA, b]), -1)
	print_test(f, "4.0", commaseparatedgroup([b, seqA, c]), 1)
	print_test(f, "4.1", commaseparatedgroup([b, seqA, c]), -1)
	print_test(f, "5.0", commaseparatedgroup([c, seqA, b]), 1)
	print_test(f, "5.1", commaseparatedgroup([c, seqA, b]), -1)
	
	print_test(f, "6.0", commaseparatedgroup([c, seqA, seqB]), 1)
	print_test(f, "6.1", commaseparatedgroup([c, seqA, seqB]), -1)
	print_test(f, "7.0", commaseparatedgroup([seqA, seqB, d]), 1)
	print_test(f, "7.1", commaseparatedgroup([seqA, seqB, d]), -1)
	print_test(f, "8.0", commaseparatedgroup([c, seqA, seqB, d]), 1)
	print_test(f, "8.1", commaseparatedgroup([c, seqA, seqB, d]), -1)
	
	print_test(f, "9.0", commaseparatedgroup([seqA, c, seqB]), 1)
	print_test(f, "9.1", commaseparatedgroup([seqA, c, seqB]), -1)
	print_test(f, "10.0", commaseparatedgroup([seqA, d, seqB]), 1)
	print_test(f, "10.1", commaseparatedgroup([seqA, d, seqB]), -1)
	
	print_test(f, "11.0", commaseparatedgroup([seqA, d_53, seqB]), 1)
	print_test(f, "11.1", commaseparatedgroup([seqA, d_53, seqB]), -1)
	print_test(f, "12.0", commaseparatedgroup([seqA, d_56_57, seqB]), 1)
	print_test(f, "12.1", commaseparatedgroup([seqA, d_56_57, seqB]), -1)
	print_test(f, "13.0", commaseparatedgroup([seqA, d_59_60_61, seqB]), 1)
	print_test(f, "13.1", commaseparatedgroup([seqA, d_59_60_61, seqB]), -1)

with open("test-301.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([c, seqAA]), 1)
	print_test(f, "0.1", commaseparatedgroup([c, seqAA]), -1)
	print_test(f, "1.0", commaseparatedgroup([b, seqAA]), 1)
	print_test(f, "1.1", commaseparatedgroup([b, seqAA]), -1)
	print_test(f, "2.0", commaseparatedgroup([seqAA, c]), 1)
	print_test(f, "2.1", commaseparatedgroup([seqAA, c]), -1)
	print_test(f, "3.0", commaseparatedgroup([seqAA, b]), 1)
	print_test(f, "3.1", commaseparatedgroup([seqAA, b]), -1)
	print_test(f, "4.0", commaseparatedgroup([b, seqAA, c]), 1)
	print_test(f, "4.1", commaseparatedgroup([b, seqAA, c]), -1)
	print_test(f, "5.0", commaseparatedgroup([c, seqAA, b]), 1)
	print_test(f, "5.1", commaseparatedgroup([c, seqAA, b]), -1)
	

with open("test-400.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([a, b]), values5)
	print_test(f, "0.1", commaseparatedgroup([a, b]), valuesm5)
	print_test(f, "1.0", commaseparatedgroup([a, b, c]), values5)
	print_test(f, "1.1", commaseparatedgroup([a, b, c]), valuesm5)
	print_test(f, "2.0", commaseparatedgroup([a_50, b_51]), values5)
	print_test(f, "2.1", commaseparatedgroup([a_50, b_51]), valuesm5)
	print_test(f, "3.0", commaseparatedgroup([a_50, b_51, c_52]), values5)
	print_test(f, "3.1", commaseparatedgroup([a_50, b_51, c_52]), valuesm5)
	print_test(f, "4.0", commaseparatedgroup([a_50_51, b_52_53]), values5)
	print_test(f, "4.1", commaseparatedgroup([a_50_51, b_52_53]), valuesm5)
	print_test(f, "5.0", commaseparatedgroup([a_50_51_52, b_53_54_55, c_56_57_58]), values5)
	print_test(f, "5.1", commaseparatedgroup([a_50_51_52, b_53_54_55, c_56_57_58]), valuesm5)

with open("test-500.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([seqA]), values5)
	print_test(f, "0.1", commaseparatedgroup([seqA]), valuesm5)
	print_test(f, "1.0", commaseparatedgroup([seqA, seqB]), values5)
	print_test(f, "1.1", commaseparatedgroup([seqA, seqB]), valuesm5)

with open("test-501.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([seqAA, seqB]), values5)
	print_test(f, "0.1", commaseparatedgroup([seqAA, seqB]), valuesm5)
	print_test(f, "1.0", commaseparatedgroup([seqB, seqAA]), values5)
	print_test(f, "1.1", commaseparatedgroup([seqB, seqAA]), valuesm5)

with open("test-600.xml", 'w') as f:
	print_header(f)
	
	print_test(f, "0.0", commaseparatedgroup([c, seqA]), values5)
	print_test(f, "0.1", commaseparatedgroup([c, seqA]), valuesm5)
	print_test(f, "0.2", commaseparatedgroup([c, seqA]), seq1to5)
	print_test(f, "0.3", commaseparatedgroup([c, seqA]), valuesseq)
	print_test(f, "0.4", commaseparatedgroup([c, seqA]), valuesmseq)
	
	print_test(f, "1.0", commaseparatedgroup([b, seqA]), values5)
	print_test(f, "1.1", commaseparatedgroup([b, seqA]), valuesm5)
	print_test(f, "1.2", commaseparatedgroup([b, seqA]), seq1to5)
	print_test(f, "1.3", commaseparatedgroup([b, seqA]), valuesseq)
	print_test(f, "1.4", commaseparatedgroup([b, seqA]), valuesmseq)
	
	print_test(f, "2.0", commaseparatedgroup([seqA, c]), values5)
	print_test(f, "2.1", commaseparatedgroup([seqA, c]), valuesm5)
	print_test(f, "2.2", commaseparatedgroup([seqA, c]), seq1to5)
	print_test(f, "2.3", commaseparatedgroup([seqA, c]), valuesseq)
	print_test(f, "2.4", commaseparatedgroup([seqA, c]), valuesmseq)
	
	print_test(f, "3.0", commaseparatedgroup([seqA, b]), values5)
	print_test(f, "3.1", commaseparatedgroup([seqA, b]), valuesm5)
	print_test(f, "3.2", commaseparatedgroup([seqA, b]), seq1to5)
	print_test(f, "3.3", commaseparatedgroup([seqA, b]), valuesseq)
	print_test(f, "3.4", commaseparatedgroup([seqA, b]), valuesmseq)
	
	print_test(f, "4.0", commaseparatedgroup([b, seqA, c]), values5)
	print_test(f, "4.1", commaseparatedgroup([b, seqA, c]), valuesm5)
	print_test(f, "4.2", commaseparatedgroup([b, seqA, c]), seq1to5)
	print_test(f, "4.3", commaseparatedgroup([b, seqA, c]), valuesseq)
	print_test(f, "4.4", commaseparatedgroup([b, seqA, c]), valuesmseq)
	
	print_test(f, "5.0", commaseparatedgroup([c, seqA, b]), values5)
	print_test(f, "5.1", commaseparatedgroup([c, seqA, b]), valuesm5)
	print_test(f, "5.2", commaseparatedgroup([c, seqA, b]), seq1to5)
	print_test(f, "5.3", commaseparatedgroup([c, seqA, b]), valuesseq)
	print_test(f, "5.4", commaseparatedgroup([c, seqA, b]), valuesmseq)
	
	print_test(f, "6.0", commaseparatedgroup([c, seqA, seqB]), values5)
	print_test(f, "6.1", commaseparatedgroup([c, seqA, seqB]), valuesm5)
	print_test(f, "6.2", commaseparatedgroup([c, seqA, seqB]), seq1to5)
	print_test(f, "6.3", commaseparatedgroup([c, seqA, seqB]), valuesseq)
	print_test(f, "6.4", commaseparatedgroup([c, seqA, seqB]), valuesmseq)
	
	print_test(f, "7.0", commaseparatedgroup([seqA, seqB, d]), values5)
	print_test(f, "7.1", commaseparatedgroup([seqA, seqB, d]), valuesm5)
	print_test(f, "7.2", commaseparatedgroup([seqA, seqB, d]), seq1to5)
	print_test(f, "7.3", commaseparatedgroup([seqA, seqB, d]), valuesseq)
	print_test(f, "7.4", commaseparatedgroup([seqA, seqB, d]), valuesmseq)
	
	print_test(f, "8.0", commaseparatedgroup([c, seqA, seqB, d]), values5)
	print_test(f, "8.1", commaseparatedgroup([c, seqA, seqB, d]), valuesm5)
	print_test(f, "8.2", commaseparatedgroup([c, seqA, seqB, d]), seq1to5)
	print_test(f, "8.3", commaseparatedgroup([c, seqA, seqB, d]), valuesseq)
	print_test(f, "8.4", commaseparatedgroup([c, seqA, seqB, d]), valuesmseq)
	
	print_test(f, "9.0", commaseparatedgroup([seqA, c, seqB]), values5)
	print_test(f, "9.1", commaseparatedgroup([seqA, c, seqB]), valuesm5)
	print_test(f, "9.2", commaseparatedgroup([seqA, c, seqB]), seq1to5)
	print_test(f, "9.3", commaseparatedgroup([seqA, c, seqB]), valuesseq)
	print_test(f, "9.4", commaseparatedgroup([seqA, c, seqB]), valuesmseq)
	
	print_test(f, "10.0", commaseparatedgroup([seqA, d, seqB]), values5)
	print_test(f, "10.1", commaseparatedgroup([seqA, d, seqB]), valuesm5)
	print_test(f, "10.2", commaseparatedgroup([seqA, d, seqB]), seq1to5)
	print_test(f, "10.3", commaseparatedgroup([seqA, d, seqB]), valuesseq)
	print_test(f, "10.4", commaseparatedgroup([seqA, d, seqB]), valuesmseq)
	
	print_test(f, "11.0", commaseparatedgroup([seqA, d_53, seqB]), values5)
	print_test(f, "11.1", commaseparatedgroup([seqA, d_53, seqB]), valuesm5)
	print_test(f, "11.2", commaseparatedgroup([seqA, d_53, seqB]), seq1to5)
	print_test(f, "11.3", commaseparatedgroup([seqA, d_53, seqB]), valuesseq)
	print_test(f, "11.4", commaseparatedgroup([seqA, d_53, seqB]), valuesmseq)
	
	print_test(f, "12.0", commaseparatedgroup([seqA, d_56_57, seqB]), values5)
	print_test(f, "12.1", commaseparatedgroup([seqA, d_56_57, seqB]), valuesm5)
	print_test(f, "12.2", commaseparatedgroup([seqA, d_56_57, seqB]), seq1to5)
	print_test(f, "12.3", commaseparatedgroup([seqA, d_56_57, seqB]), valuesseq)
	print_test(f, "12.4", commaseparatedgroup([seqA, d_56_57, seqB]), valuesmseq)
	
	print_test(f, "13.0", commaseparatedgroup([seqA, d_59_60_61, seqB]), values5)
	print_test(f, "13.1", commaseparatedgroup([seqA, d_59_60_61, seqB]), valuesm5)
	print_test(f, "13.2", commaseparatedgroup([seqA, d_59_60_61, seqB]), seq1to5)
	print_test(f, "13.3", commaseparatedgroup([seqA, d_59_60_61, seqB]), valuesseq)
	print_test(f, "13.4", commaseparatedgroup([seqA, d_59_60_61, seqB]), valuesmseq)

with open("test-601.xml", 'w') as f:
	print_header(f)

	print_test(f, "0.0", commaseparatedgroup([c, seqAA]), values5)
	print_test(f, "0.1", commaseparatedgroup([c, seqAA]), valuesm5)
	print_test(f, "0.2", commaseparatedgroup([c, seqAA]), seq1to5)
	print_test(f, "0.3", commaseparatedgroup([c, seqAA]), valuesseq)
	print_test(f, "0.4", commaseparatedgroup([c, seqAA]), valuesmseq)
	
	print_test(f, "1.0", commaseparatedgroup([b, seqAA]), values5)
	print_test(f, "1.1", commaseparatedgroup([b, seqAA]), valuesm5)
	print_test(f, "1.2", commaseparatedgroup([b, seqAA]), seq1to5)
	print_test(f, "1.3", commaseparatedgroup([b, seqAA]), valuesseq)
	print_test(f, "1.4", commaseparatedgroup([b, seqAA]), valuesmseq)
	
	print_test(f, "2.0", commaseparatedgroup([seqAA, c]), values5)
	print_test(f, "2.1", commaseparatedgroup([seqAA, c]), valuesm5)
	print_test(f, "2.2", commaseparatedgroup([seqAA, c]), seq1to5)
	print_test(f, "2.3", commaseparatedgroup([seqAA, c]), valuesseq)
	print_test(f, "2.4", commaseparatedgroup([seqAA, c]), valuesmseq)
	
	print_test(f, "3.0", commaseparatedgroup([seqAA, b]), values5)
	print_test(f, "3.1", commaseparatedgroup([seqAA, b]), valuesm5)
	print_test(f, "3.2", commaseparatedgroup([seqAA, b]), seq1to5)
	print_test(f, "3.3", commaseparatedgroup([seqAA, b]), valuesseq)
	print_test(f, "3.4", commaseparatedgroup([seqAA, b]), valuesmseq)
	
	print_test(f, "4.0", commaseparatedgroup([b, seqAA, c]), values5)
	print_test(f, "4.1", commaseparatedgroup([b, seqAA, c]), valuesm5)
	print_test(f, "4.2", commaseparatedgroup([b, seqAA, c]), seq1to5)
	print_test(f, "4.3", commaseparatedgroup([b, seqAA, c]), valuesseq)
	print_test(f, "4.4", commaseparatedgroup([b, seqAA, c]), valuesmseq)
	
	print_test(f, "5.0", commaseparatedgroup([c, seqAA, b]), values5)
	print_test(f, "5.1", commaseparatedgroup([c, seqAA, b]), valuesm5)
	print_test(f, "5.2", commaseparatedgroup([c, seqAA, b]), seq1to5)
	print_test(f, "5.3", commaseparatedgroup([c, seqAA, b]), valuesseq)
	print_test(f, "5.4", commaseparatedgroup([c, seqAA, b]), valuesmseq)
	
	print_test(f, "6.0", commaseparatedgroup([c, seqAA, seqB]), values5)
	print_test(f, "6.1", commaseparatedgroup([c, seqAA, seqB]), valuesm5)
	print_test(f, "6.2", commaseparatedgroup([c, seqAA, seqB]), seq1to5)
	print_test(f, "6.3", commaseparatedgroup([c, seqAA, seqB]), valuesseq)
	print_test(f, "6.4", commaseparatedgroup([c, seqAA, seqB]), valuesmseq)
	
	print_test(f, "7.0", commaseparatedgroup([seqAA, seqB, d]), values5)
	print_test(f, "7.1", commaseparatedgroup([seqAA, seqB, d]), valuesm5)
	print_test(f, "7.2", commaseparatedgroup([seqAA, seqB, d]), seq1to5)
	print_test(f, "7.3", commaseparatedgroup([seqAA, seqB, d]), valuesseq)
	print_test(f, "7.4", commaseparatedgroup([seqAA, seqB, d]), valuesmseq)
	
	print_test(f, "8.0", commaseparatedgroup([c, seqAA, seqB, d]), values5)
	print_test(f, "8.1", commaseparatedgroup([c, seqAA, seqB, d]), valuesm5)
	print_test(f, "8.2", commaseparatedgroup([c, seqAA, seqB, d]), seq1to5)
	print_test(f, "8.3", commaseparatedgroup([c, seqAA, seqB, d]), valuesseq)
	print_test(f, "8.4", commaseparatedgroup([c, seqAA, seqB, d]), valuesmseq)
	
	print_test(f, "9.0", commaseparatedgroup([seqAA, c, seqB]), values5)
	print_test(f, "9.1", commaseparatedgroup([seqAA, c, seqB]), valuesm5)
	print_test(f, "9.2", commaseparatedgroup([seqAA, c, seqB]), seq1to5)
	print_test(f, "9.3", commaseparatedgroup([seqAA, c, seqB]), valuesseq)
	print_test(f, "9.4", commaseparatedgroup([seqAA, c, seqB]), valuesmseq)
	
	print_test(f, "10.0", commaseparatedgroup([seqAA, d, seqB]), values5)
	print_test(f, "10.1", commaseparatedgroup([seqAA, d, seqB]), valuesm5)
	print_test(f, "10.2", commaseparatedgroup([seqAA, d, seqB]), seq1to5)
	print_test(f, "10.3", commaseparatedgroup([seqAA, d, seqB]), valuesseq)
	print_test(f, "10.4", commaseparatedgroup([seqAA, d, seqB]), valuesmseq)
	
	print_test(f, "11.0", commaseparatedgroup([seqAA, d_53, seqB]), values5)
	print_test(f, "11.1", commaseparatedgroup([seqAA, d_53, seqB]), valuesm5)
	print_test(f, "11.2", commaseparatedgroup([seqAA, d_53, seqB]), seq1to5)
	print_test(f, "11.3", commaseparatedgroup([seqAA, d_53, seqB]), valuesseq)
	print_test(f, "11.4", commaseparatedgroup([seqAA, d_53, seqB]), valuesmseq)
	
	print_test(f, "12.0", commaseparatedgroup([seqAA, d_56_57, seqB]), values5)
	print_test(f, "12.1", commaseparatedgroup([seqAA, d_56_57, seqB]), valuesm5)
	print_test(f, "12.2", commaseparatedgroup([seqAA, d_56_57, seqB]), seq1to5)
	print_test(f, "12.3", commaseparatedgroup([seqAA, d_56_57, seqB]), valuesseq)
	print_test(f, "12.4", commaseparatedgroup([seqAA, d_56_57, seqB]), valuesmseq)
	
	print_test(f, "13.0", commaseparatedgroup([seqAA, d_59_60_61, seqB]), values5)
	print_test(f, "13.1", commaseparatedgroup([seqAA, d_59_60_61, seqB]), valuesm5)
	print_test(f, "13.2", commaseparatedgroup([seqAA, d_59_60_61, seqB]), seq1to5)
	print_test(f, "13.3", commaseparatedgroup([seqAA, d_59_60_61, seqB]), valuesseq)
	print_test(f, "13.4", commaseparatedgroup([seqAA, d_59_60_61, seqB]), valuesmseq)
