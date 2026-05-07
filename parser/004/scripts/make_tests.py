import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_let_const(f, idstr, decl, t, variables, values):
	assert decl == "let" or decl == "const"
	
	var_list = str(variables[0])
	for var in variables[1:]:
		var_list += ", " + str(var)
	
	values_str = str(values)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="Parse_Declaration"')
	writeln(f, f'    input="{decl} {var_list}: {t} = {values_str};"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="{declaration_node_type(decl)}" variable_type="{t}">')
	if len(variables) > 1:
		writeln(f, f'            <node type="Comma_Separated_Group">')
		for var in variables:
			prntval(f, f'                ', var)
		writeln(f, f'            </node>')
	else:
		prntval(f, f'            ', variables[0])
	prntval(f, f'            ', values)
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

def print_declare(f, idstr, t, variables):
	
	var_list = str(variables[0])
	for var in variables[1:]:
		var_list += ", " + str(var)
	
	writeln(f, f'<test')
	writeln(f, f'    id="{idstr}"')
	writeln(f, f'    rule="Parse_Declaration"')
	writeln(f, f'    input="declare {var_list}: {t};"')
	writeln(f, f'    result="MatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <tree>')
	writeln(f, f'        <node type="Declaration_Declare" variable_type="{t}">')
	if len(variables) > 1:
		writeln(f, f'            <node type="Comma_Separated_Group">')
		for var in variables:
			prntval(f, f'                ', var)
		writeln(f, f'            </node>')
	else:
		prntval(f, f'            ', variables[0])
	writeln(f, f'        </node>')
	writeln(f, f'    </tree>')
	writeln(f, f'</test>')
	writeln(f, f'')

# ----------------------------------------------------------------------

def write_00x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			value = 1
			if t[0] == "i":
				value = -1
			
			if decl == CONST() or decl == LET():
				print_let_const(f, f"{i}.0", decl, t, [a], value)
				print_let_const(f, f"{i}.1", decl, t, [a_50], value)
				print_let_const(f, f"{i}.2", decl, t, [a_50_51], value)
				print_let_const(f, f"{i}.3", decl, t, [a_50_51_52], value)
				
			else:
				print_declare(f, f"{i}.0", t, [a])
				print_declare(f, f"{i}.1", t, [a_50])
				print_declare(f, f"{i}.2", t, [a_50_51])
				print_declare(f, f"{i}.3", t, [a_50_51_52])
			
			i += 1

def write_10x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			value = 1
			if t[0] == "i":
				value = -1
			
			if decl == CONST() or decl == LET():
				print_let_const(f, f"{i}.0", decl, t, [a, b], value)
				print_let_const(f, f"{i}.1", decl, t, [a, b, c], value)
				print_let_const(f, f"{i}.2", decl, t, [a, b, c, d], value)
				
				print_let_const(f, f"{i}.3", decl, t, [a_50, b_51], value)
				print_let_const(f, f"{i}.4", decl, t, [a_50, b_51, c_52], value)
				print_let_const(f, f"{i}.5", decl, t, [a_50, b_51, c_52, d_53], value)
				
				print_let_const(f, f"{i}.6", decl, t, [a_50_51, b_52_53], value)
				print_let_const(f, f"{i}.7", decl, t, [a_50_51, b_52_53, c_54_55], value)
				print_let_const(f, f"{i}.8", decl, t, [a_50_51, b_52_53, c_54_55, d_56_57], value)
				
				print_let_const(f, f"{i}.9", decl, t, [a_50_51_52, b_53_54_55], value)
				print_let_const(f, f"{i}.10", decl, t, [a_50_51_52, b_53_54_55, c_56_57_58], value)
				print_let_const(f, f"{i}.11", decl, t, [a_50_51_52, b_53_54_55, c_56_57_58, d_59_60_61], value)
				
			else:
				print_declare(f, f"{i}.0", t, [a, b])
				print_declare(f, f"{i}.1", t, [a, b, c])
				print_declare(f, f"{i}.2", t, [a, b, c, d])
				
				print_declare(f, f"{i}.3", t, [a_50, b_51])
				print_declare(f, f"{i}.4", t, [a_50, b_51, c_52])
				print_declare(f, f"{i}.5", t, [a_50, b_51, c_52, d_53])
			
				print_declare(f, f"{i}.6", t, [a_50_51, b_52_53])
				print_declare(f, f"{i}.7", t, [a_50_51, b_52_53, c_54_55])
				print_declare(f, f"{i}.8", t, [a_50_51, b_52_53, c_54_55, d_56_57])
				
				print_declare(f, f"{i}.9", t, [a_50_51_52, b_53_54_55])
				print_declare(f, f"{i}.10", t, [a_50_51_52, b_53_54_55, c_56_57_58])
				print_declare(f, f"{i}.11", t, [a_50_51_52, b_53_54_55, c_56_57_58, d_59_60_61])
			
			i += 1

def write_20x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			value = 1
			if t[0] == "i":
				value = -1
			
			if decl == CONST() or decl == LET():
				print_let_const(f, f"{i}.0", decl, t, [seqA], value)
				print_let_const(f, f"{i}.1", decl, t, [seqA, seqB], value)
				
			else:
				print_declare(f, f"{i}.0", t, [seqA])
				print_declare(f, f"{i}.1", t, [seqA, seqB])
			
			i += 1

def write_30x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			value = 1
			if t[0] == "i":
				value = -1
			
			if decl == CONST() or decl == LET():
				print_let_const(f, f"{i}.0", decl, t, [c, seqA], value)
				print_let_const(f, f"{i}.1", decl, t, [seqA, c], value)
				
				print_let_const(f, f"{i}.2", decl, t, [d, c, seqA], value)
				print_let_const(f, f"{i}.3", decl, t, [c, d, seqA], value)
				print_let_const(f, f"{i}.4", decl, t, [d, seqA, c], value)
				print_let_const(f, f"{i}.5", decl, t, [c, seqA, d], value)
				print_let_const(f, f"{i}.6", decl, t, [seqA, d, c], value)
				print_let_const(f, f"{i}.7", decl, t, [seqA, c, d], value)
				
				print_let_const(f, f"{i}.8", decl, t, [d_53, c_52, seqA], value)
				print_let_const(f, f"{i}.9", decl, t, [c_52, d_53, seqA], value)
				print_let_const(f, f"{i}.10", decl, t, [d_53, seqA, c_52], value)
				print_let_const(f, f"{i}.11", decl, t, [c_52, seqA, d_53], value)
				print_let_const(f, f"{i}.12", decl, t, [seqA, d_53, c_52], value)
				print_let_const(f, f"{i}.13", decl, t, [seqA, c_52, d_53], value)
				
				print_let_const(f, f"{i}.14", decl, t, [d, c, seqAA], value)
				print_let_const(f, f"{i}.15", decl, t, [c, d, seqAA], value)
				print_let_const(f, f"{i}.16", decl, t, [d, seqAA, c], value)
				print_let_const(f, f"{i}.17", decl, t, [c, seqAA, d], value)
				print_let_const(f, f"{i}.18", decl, t, [seqAA, d, c], value)
				print_let_const(f, f"{i}.19", decl, t, [seqAA, c, d], value)
				
				print_let_const(f, f"{i}.20", decl, t, [d_53, c_52, seqAA], value)
				print_let_const(f, f"{i}.21", decl, t, [c_52, d_53, seqAA], value)
				print_let_const(f, f"{i}.22", decl, t, [d_53, seqAA, c_52], value)
				print_let_const(f, f"{i}.23", decl, t, [c_52, seqAA, d_53], value)
				print_let_const(f, f"{i}.24", decl, t, [seqAA, d_53, c_52], value)
				print_let_const(f, f"{i}.25", decl, t, [seqAA, c_52, d_53], value)
				
				print_let_const(f, f"{i}.26", decl, t, [d_56_57, c_54_55, seqAA], value)
				print_let_const(f, f"{i}.27", decl, t, [c_54_55, d_56_57, seqAA], value)
				print_let_const(f, f"{i}.28", decl, t, [d_56_57, seqAA, c_54_55], value)
				print_let_const(f, f"{i}.29", decl, t, [c_54_55, seqAA, d_56_57], value)
				print_let_const(f, f"{i}.30", decl, t, [seqAA, d_56_57, c_54_55], value)
				print_let_const(f, f"{i}.31", decl, t, [seqAA, c_54_55, d_56_57], value)
				
				print_let_const(f, f"{i}.32", decl, t, [d_59_60_61, c_56_57_58, seqAA], value)
				print_let_const(f, f"{i}.33", decl, t, [c_56_57_58, d_59_60_61, seqAA], value)
				print_let_const(f, f"{i}.34", decl, t, [d_59_60_61, seqAA, c_56_57_58], value)
				print_let_const(f, f"{i}.35", decl, t, [c_56_57_58, seqAA, d_59_60_61], value)
				print_let_const(f, f"{i}.36", decl, t, [seqAA, d_59_60_61, c_56_57_58], value)
				print_let_const(f, f"{i}.37", decl, t, [seqAA, c_56_57_58, d_59_60_61], value)
				
			else:
				print_declare(f, f"{i}.0", t, [c, seqA])
				print_declare(f, f"{i}.1", t, [seqA, c])
				
				print_declare(f, f"{i}.2", t, [d, c, seqA])
				print_declare(f, f"{i}.3", t, [c, d, seqA])
				print_declare(f, f"{i}.4", t, [d, seqA, c])
				print_declare(f, f"{i}.5", t, [c, seqA, d])
				print_declare(f, f"{i}.6", t, [seqA, d, c])
				print_declare(f, f"{i}.7", t, [seqA, c, d])
				
				print_declare(f, f"{i}.8", t, [d_53, c_52, seqA])
				print_declare(f, f"{i}.9", t, [c_52, d_53, seqA])
				print_declare(f, f"{i}.10", t, [d_53, seqA, c_52])
				print_declare(f, f"{i}.11", t, [c_52, seqA, d_53])
				print_declare(f, f"{i}.12", t, [seqA, d_53, c_52])
				print_declare(f, f"{i}.13", t, [seqA, c_52, d_53])
				
				print_declare(f, f"{i}.14", t, [d, c, seqAA])
				print_declare(f, f"{i}.15", t, [c, d, seqAA])
				print_declare(f, f"{i}.16", t, [d, seqAA, c])
				print_declare(f, f"{i}.17", t, [c, seqAA, d])
				print_declare(f, f"{i}.18", t, [seqAA, d, c])
				print_declare(f, f"{i}.19", t, [seqAA, c, d])
				
				print_declare(f, f"{i}.20", t, [d_53, c_52, seqAA])
				print_declare(f, f"{i}.21", t, [c_52, d_53, seqAA])
				print_declare(f, f"{i}.22", t, [d_53, seqAA, c_52])
				print_declare(f, f"{i}.23", t, [c_52, seqAA, d_53])
				print_declare(f, f"{i}.24", t, [seqAA, d_53, c_52])
				print_declare(f, f"{i}.25", t, [seqAA, c_52, d_53])
				
				print_declare(f, f"{i}.26", t, [d_56_57, c_54_55, seqAA])
				print_declare(f, f"{i}.27", t, [c_54_55, d_56_57, seqAA])
				print_declare(f, f"{i}.28", t, [d_56_57, seqAA, c_54_55])
				print_declare(f, f"{i}.29", t, [c_54_55, seqAA, d_56_57])
				print_declare(f, f"{i}.30", t, [seqAA, d_56_57, c_54_55])
				print_declare(f, f"{i}.31", t, [seqAA, c_54_55, d_56_57])
				
				print_declare(f, f"{i}.32", t, [d_59_60_61, c_56_57_58, seqAA])
				print_declare(f, f"{i}.33", t, [c_56_57_58, d_59_60_61, seqAA])
				print_declare(f, f"{i}.34", t, [d_59_60_61, seqAA, c_56_57_58])
				print_declare(f, f"{i}.35", t, [c_56_57_58, seqAA, d_59_60_61])
				print_declare(f, f"{i}.36", t, [seqAA, d_59_60_61, c_56_57_58])
				print_declare(f, f"{i}.37", t, [seqAA, c_56_57_58, d_59_60_61])
				
			
			i += 1

# ----------------------------------------------------------------------

def write_40x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			values2 = commaseparatedgroup([1, 2])
			values3 = commaseparatedgroup([1, 2, 3])
			values4 = commaseparatedgroup([1, 2, 3, 4])
			values5 = commaseparatedgroup([1, 2, 3, 4, 5])
			if t[0] == "i":
				values2 = commaseparatedgroup([-1, -2])
				values3 = commaseparatedgroup([-1, -2, -3])
				values4 = commaseparatedgroup([-1, -2, -3, -4])
				values5 = commaseparatedgroup([-1, -2, -3, -4, -5])
			
			print_let_const(f, f"{i}.0", decl, t, [a, b], values2)
			print_let_const(f, f"{i}.1", decl, t, [a, b], values3)
			print_let_const(f, f"{i}.2", decl, t, [a, b], values4)
			print_let_const(f, f"{i}.3", decl, t, [a, b], seq1to5)
			
			print_let_const(f, f"{i}.4", decl, t, [a_50, b_51], values2)
			print_let_const(f, f"{i}.5", decl, t, [a_50, b_51], values3)
			print_let_const(f, f"{i}.6", decl, t, [a_50, b_51], values4)
			print_let_const(f, f"{i}.7", decl, t, [a_50, b_51], seq1to5)
			
			print_let_const(f, f"{i}.8", decl, t, [a_50_51, b_52_53], values2)
			print_let_const(f, f"{i}.9", decl, t, [a_50_51, b_52_53], values3)
			print_let_const(f, f"{i}.10", decl, t, [a_50_51, b_52_53], values4)
			print_let_const(f, f"{i}.11", decl, t, [a_50_51, b_52_53], seq1to5)
			
			print_let_const(f, f"{i}.12", decl, t, [a_50_51_52, b_53_54_55], values2)
			print_let_const(f, f"{i}.13", decl, t, [a_50_51_52, b_53_54_55], values3)
			print_let_const(f, f"{i}.14", decl, t, [a_50_51_52, b_53_54_55], values4)
			print_let_const(f, f"{i}.15", decl, t, [a_50_51_52, b_53_54_55], seq1to5)
			
			i += 1

def write_50x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			values2 = commaseparatedgroup([1, 2])
			values3 = commaseparatedgroup([1, 2, 3])
			values4 = commaseparatedgroup([1, 2, 3, 4])
			values5 = commaseparatedgroup([1, 2, 3, 4, 5])
			if t[0] == "i":
				values2 = commaseparatedgroup([-1, -2])
				values3 = commaseparatedgroup([-1, -2, -3])
				values4 = commaseparatedgroup([-1, -2, -3, -4])
				values5 = commaseparatedgroup([-1, -2, -3, -4, -5])
			
			print_let_const(f, f"{i}.0", decl, t, [seqA], values2)
			print_let_const(f, f"{i}.1", decl, t, [seqA], values3)
			print_let_const(f, f"{i}.2", decl, t, [seqA], seq1to5)
			
			i += 1

def write_60x_file(filename, decl):
	
	types = ["u" + str(i) for i in [8, 16, 32, 64]] + ["i" + str(i) for i in [8, 16, 32, 64]]
	
	with open(filename, 'w') as f:
		print_header(f)
		
		i = 0
		for t in types:
			
			values5 = commaseparatedgroup([1, 2, 3, 4, 5])
			values5seq = commaseparatedgroup([1, 2, seq1to5, 4, 5])
			if t[0] == "i":
				values5 = commaseparatedgroup([-1, -2, -3, -4, -5])
				values5seq = commaseparatedgroup([-1, -2, seqm5tom1, -4, -5])
			
			print_let_const(f, f"{i}.0", decl, t, [c, seqA], values5)
			print_let_const(f, f"{i}.1", decl, t, [seqA, c], values5seq)
			
			print_let_const(f, f"{i}.2", decl, t, [d, c, seqA], values5)
			print_let_const(f, f"{i}.3", decl, t, [c, d, seqA], values5)
			print_let_const(f, f"{i}.4", decl, t, [d, seqA, c], values5)
			print_let_const(f, f"{i}.5", decl, t, [c, seqA, d], values5seq)
			print_let_const(f, f"{i}.6", decl, t, [seqA, d, c], values5seq)
			print_let_const(f, f"{i}.7", decl, t, [seqA, c, d], values5seq)
			
			print_let_const(f, f"{i}.8", decl, t, [d_53, c_52, seqA], values5)
			print_let_const(f, f"{i}.9", decl, t, [c_52, d_53, seqA], values5)
			print_let_const(f, f"{i}.10", decl, t, [d_53, seqA, c_52], values5)
			print_let_const(f, f"{i}.11", decl, t, [c_52, seqA, d_53], values5seq)
			print_let_const(f, f"{i}.12", decl, t, [seqA, d_53, c_52], values5seq)
			print_let_const(f, f"{i}.13", decl, t, [seqA, c_52, d_53], values5seq)
			
			print_let_const(f, f"{i}.14", decl, t, [d, c, seqAA], values5)
			print_let_const(f, f"{i}.15", decl, t, [c, d, seqAA], values5)
			print_let_const(f, f"{i}.16", decl, t, [d, seqAA, c], values5)
			print_let_const(f, f"{i}.17", decl, t, [c, seqAA, d], values5seq)
			print_let_const(f, f"{i}.18", decl, t, [seqAA, d, c], values5seq)
			print_let_const(f, f"{i}.19", decl, t, [seqAA, c, d], values5seq)
			
			print_let_const(f, f"{i}.20", decl, t, [d_53, c_52, seqAA], values5)
			print_let_const(f, f"{i}.21", decl, t, [c_52, d_53, seqAA], values5)
			print_let_const(f, f"{i}.22", decl, t, [d_53, seqAA, c_52], values5)
			print_let_const(f, f"{i}.23", decl, t, [c_52, seqAA, d_53], values5seq)
			print_let_const(f, f"{i}.24", decl, t, [seqAA, d_53, c_52], values5seq)
			print_let_const(f, f"{i}.25", decl, t, [seqAA, c_52, d_53], values5seq)
			
			print_let_const(f, f"{i}.26", decl, t, [d_56_57, c_54_55, seqAA], values5)
			print_let_const(f, f"{i}.27", decl, t, [c_54_55, d_56_57, seqAA], values5)
			print_let_const(f, f"{i}.28", decl, t, [d_56_57, seqAA, c_54_55], values5)
			print_let_const(f, f"{i}.29", decl, t, [c_54_55, seqAA, d_56_57], values5seq)
			print_let_const(f, f"{i}.30", decl, t, [seqAA, d_56_57, c_54_55], values5seq)
			print_let_const(f, f"{i}.31", decl, t, [seqAA, c_54_55, d_56_57], values5seq)
			
			print_let_const(f, f"{i}.32", decl, t, [d_59_60_61, c_56_57_58, seqAA], values5)
			print_let_const(f, f"{i}.33", decl, t, [c_56_57_58, d_59_60_61, seqAA], values5)
			print_let_const(f, f"{i}.34", decl, t, [d_59_60_61, seqAA, c_56_57_58], values5)
			print_let_const(f, f"{i}.35", decl, t, [c_56_57_58, seqAA, d_59_60_61], values5seq)
			print_let_const(f, f"{i}.36", decl, t, [seqAA, d_59_60_61, c_56_57_58], values5seq)
			print_let_const(f, f"{i}.37", decl, t, [seqAA, c_56_57_58, d_59_60_61], values5seq)
			
			i += 1

# ----------------------------------------------------------------------

a = variable("a", [])
b = variable("b", [])
c = variable("c", [])
d = variable("d", [])

a_50 = variable("a", [50])
b_51 = variable("b", [51])
c_52 = variable("c", [52])
d_53 = variable("d", [53])

seqA = sequence(a_50, ",", b_51)
seqB = sequence(c_52, ",", d_53)
seq1to5 = sequence(1, ",", 5)
seqm5tom1 = sequence(-5, ",", -1)

a_50_51 = variable("a", [50, 51])
b_52_53 = variable("b", [52, 53])
c_54_55 = variable("c", [54, 55])
d_56_57 = variable("d", [56, 57])

seqAA = sequence(sequence(a_50_51, ",", b_52_53), ",", sequence(c_54_55, ",", d_56_57))

a_50_51_52 = variable("a", [50, 51, 52])
b_53_54_55 = variable("b", [53, 54, 55])
c_56_57_58 = variable("c", [56, 57, 58])
d_59_60_61 = variable("d", [59, 60, 61])

decl_types = [LET(), CONST(), DECLARE()]

i = 0
for decl in decl_types:
	write_00x_file(f"test_00{i}.xml", decl)
	write_10x_file(f"test_10{i}.xml", decl)
	write_20x_file(f"test_20{i}.xml", decl)
	write_30x_file(f"test_30{i}.xml", decl)
	i += 1

decl_types = [LET(), CONST()]

i = 0
for decl in decl_types:
	write_40x_file(f"test_40{i}.xml", decl)
	write_50x_file(f"test_50{i}.xml", decl)
	write_60x_file(f"test_60{i}.xml", decl)
	i += 1
