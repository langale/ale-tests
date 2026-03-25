
def writeln(f, l): f.write(f'{l}\n')

def prntval(f, base_tab, value):
	if value < 0:
		writeln(f, f'{base_tab}<node type="Literal_Signed_Integer" m_value="{value}" m_bits="64"></node>')
	else:
		writeln(f, f'{base_tab}<node type="Literal_Unsigned_Integer" m_value="{value}" m_bits="64"></node>')

def subsvar(f, base_tab, var, idxs):
	writeln(f, f'{base_tab}<node type="Subscripted_Variable" m_name="{var}">')
	for idx in idxs:
		prntval(f, base_tab + '    ', idx)
	writeln(f, f'{base_tab}</node>')

def sequenc(f, base_tab, operator_type, var1, idxs1, var2, idxs2):
	writeln(f, f'{base_tab}<node type="Sequence" m_operator="{operator_type}">')
	subsvar(f, base_tab + "    ", var1, idxs1)
	subsvar(f, base_tab + "    ", var2, idxs2)
	writeln(f, f'{base_tab}</node>')

