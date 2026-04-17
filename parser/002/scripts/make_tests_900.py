import sys
sys.path.append("../..")

from gen_utils.utils import *

# ----------------------------------------------------------------------

def print_test(f):
	writeln(f, f'<test')
	writeln(f, f'    id="0"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a"')
	writeln(f, f'    result="UnmatchedRule"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="1"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Unexpected_End_Of_Program" token_number="2"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	writeln(f, f'<test')
	writeln(f, f'    id="2"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Unexpected_End_Of_Program" token_number="3"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="3"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{1"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Unexpected_End_Of_Program" token_number="4"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="4"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{1)"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Expected_Curly_Bracket_Right" token_number="4"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="5"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{1}}_{{2)"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Expected_Curly_Bracket_Right" token_number="8"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="6"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{1_"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Expected_Curly_Bracket_Right" token_number="4"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	
	
	writeln(f, f'<test')
	writeln(f, f'    id="7"')
	writeln(f, f'    rule="Parse_Variable_Literal_Subscripted"')
	writeln(f, f'    input="a_{{1}}_"')
	writeln(f, f'    result="MatchError"')
	writeln(f, f'>')
	writeln(f, f'    <error_list>')
	writeln(f, f'        <value rule="Parse_Variable_Literal_Subscripted" type="Unexpected_End_Of_Program" token_number="6"></value>')
	writeln(f, f'    </error_list>')
	writeln(f, f'</test>')
	writeln(f, f'')
	

def write_test(filename):
	with open(filename, 'w') as f:
		print_header(f)
		print_test(f)

write_test("test_900.xml")
