
def print_header(f):
	f.write("/*********************************************************************\n")
	f.write(" *\n")
	f.write(" * Tests for the ALE language\n")
	f.write(" * Copyright (C) 2024 - 2026 Lluís Alemany Puig\n")
	f.write(" *\n")
	f.write(" * This file is part of the implementation of ALE. The full code is\n")
	f.write(" * available at:\n")
	f.write(" *\n")
	f.write(" *     https://github.com/langale/ale\n")
	f.write(" *\n")
	f.write(" * This program is free software: you can redistribute it and/or modify\n")
	f.write(" * it under the terms of the GNU Affero General Public License as published\n")
	f.write(" * by the Free Software Foundation, either version 3 of the License, or\n")
	f.write(" * (at your option) any later version.\n")
	f.write(" *\n")
	f.write(" * This program is distributed in the hope that it will be useful,\n")
	f.write(" * but WITHOUT ANY WARRANTY; without even the implied warranty of\n")
	f.write(" * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n")
	f.write(" * GNU Affero General Public License for more details.\n")
	f.write(" *\n")
	f.write(" * You should have received a copy of the GNU Affero General Public License\n")
	f.write(" * along with this program.  If not, see <https://www.gnu.org/licenses/>.\n")
	f.write(" *\n")
	f.write(" * Contact:\n")
	f.write(" *\n")
	f.write(" *     Lluís Alemany Puig\n")
	f.write(" *     lluis.alemany.puig@gmail.com\n")
	f.write(" *     https://github.com/lluisalemanypuig\n")
	f.write(" *\n")
	f.write(" ********************************************************************/\n")
	f.write('\n')

# ----------------------------------------------------------------------

def arithmetic_node_type(op):
	if op == '+': return "Arithmetic_Addition"
	if op == '-': return "Arithmetic_Subtraction"
	if op == '*': return "Arithmetic_Multiplication"
	if op == '/': return "Arithmetic_Division"
	if op == '^': return "Arithmetic_Exponentiation"
	if op == '%': return "Arithmetic_Modulus"
	return "??"

def arithmetic_macro_name(op):
	if op == '+': return "ADDITION"
	if op == '-': return "SUBTRACTION"
	if op == '*': return "MULTIPLICATION"
	if op == '/': return "DIVISION"
	if op == '^': return "EXPONENTIATION"
	if op == '%': return "MODULUS"
	return "??"

def include_arithmetic_name(op):
	if op == '+': return "arithmetic/ArithmeticAdditionNode"
	if op == '-': return "arithmetic/ArithmeticSubtractionNode"
	if op == '*': return "arithmetic/ArithmeticMultiplicationNode"
	if op == '/': return "arithmetic/ArithmeticDivisionNode"
	if op == '^': return "arithmetic/ArithmeticExponentiationNode"
	if op == '%': return "arithmetic/ArithmeticModulusNode"
	return "??"

# ----------------------------------------------------------------------

def comparison_node_type(op):
	if op == '<': return "Comparison_Less_Than"
	if op == '<=': return "Comparison_Less_Equal"
	if op == '>': return "Comparison_Greater_Than"
	if op == '>=': return "Comparison_Greater_Equal"
	if op == '==': return "Comparison_Equal"
	if op == '!=': return "Comparison_Not_Equal"
	return "??"

def comparison_macro_name(op):
	if op == '<': return "LT"
	if op == '<=': return "LE"
	if op == '>': return "GT"
	if op == '>=': return "GE"
	if op == '==': return "EQ"
	if op == '!=': return "NE"
	return "??"

def include_comparison_name(op):
	if op == '<': return "comparison/ComparisonLessThanNode"
	if op == '<=': return "comparison/ComparisonLessEqualNode"
	if op == '>': return "comparison/ComparisonGreaterThanNode"
	if op == '>=': return "comparison/ComparisonGreaterEqualNode"
	if op == '==': return "comparison/ComparisonEqualNode"
	if op == '!=': return "comparison/ComparisonNotEqualNode"
	return "??"

# ----------------------------------------------------------------------

def logical_node_type(op):
	if op == 'and': return "Logical_And"
	if op == 'or': return "Logical_Or"
	return "??"

def logical_macro_name(op):
	if op == 'and': return "AND"
	if op == 'or': return "OR"
	return "??"

def include_logical_name(op):
	if op == 'and': return "logical/LogicalAndNode"
	if op == 'or': return "logical/LogicalOrNode"
	return "??"

# ----------------------------------------------------------------------

# 00x
def print_comparison_test(f, C, D, E):
	f.write(f'TEST_CASE("a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);\n')
	f.write(f'	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = logical->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		const ValVec vals{{"b"sv, "c"sv}};\n')
	f.write(f'		const StringVec types{{subvar_type, subvar_type}};\n')
	f.write(f'		const IntVec num_children{{1, 1}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(second, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"c", {{3}}, "d", {{4}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')
	f.write(f'\n')
	f.write(f'TEST_CASE("a_{{1}} {C} ... {C} b_{{2}} and c_{{3}} {D} d_{{4}} and e_{{5}} {E} ... {E} f_{{6}}")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);\n')
	f.write(f'	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = logical->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		const ValVec vals{{"c"sv, "d"sv}};\n')
	f.write(f'		const StringVec types{{subvar_type, subvar_type}};\n')
	f.write(f'		const IntVec num_children{{1, 1}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(second, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"e", {{5}}, "f", {{6}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')
	f.write(f'\n')
	f.write(f'TEST_CASE("(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_left = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_right = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'	const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'	const IntVec num_children{{0, 0}};\n')
	f.write(f'	CHECK_COMPARISON_{comparison_macro_name(D)}(m.node, types, vals, num_children);\n')
	f.write(f'}}\n')

# 01x
def print_arithmetic_test(f, C, D, E):
	f.write(f'TEST_CASE("a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_left = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{arithmetic_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_right = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{arithmetic_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'	const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'	const IntVec num_children{{0, 0}};\n')
	f.write(f'	CHECK_COMPARISON_{comparison_macro_name(D)}(m.node, types, vals, num_children);\n')
	f.write(f'}}\n')
	f.write(f'\n')
	f.write(f'TEST_CASE("(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_left = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{arithmetic_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_right = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{arithmetic_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'	const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'	const IntVec num_children{{0, 0}};\n')
	f.write(f'	CHECK_COMPARISON_{comparison_macro_name(D)}(m.node, types, vals, num_children);\n')
	f.write(f'}}\n')

# 02x
def print_logical_test(f, C, D, E):
	f.write(f'TEST_CASE("a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}}")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_left = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{logical_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_right = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{logical_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'	const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'	const IntVec num_children{{0, 0}};\n')
	f.write(f'	CHECK_COMPARISON_{comparison_macro_name(D)}(m.node, types, vals, num_children);\n')
	f.write(f'}}\n')
	f.write(f'\n')
	f.write(f'TEST_CASE("(a_{{1}} {C} ... {C} b_{{2}}) {D} (c_{{3}} {E} ... {E} d_{{4}})")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_left = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{logical_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_right = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{logical_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'	const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'	const IntVec num_children{{0, 0}};\n')
	f.write(f'	CHECK_COMPARISON_{comparison_macro_name(D)}(m.node, types, vals, num_children);\n')
	f.write(f'}}\n')

# ----------------------------------------------------------------------

def print_includes(f, D, test_type, ops):
	f.write('#include <tests/parser/008/utils.hpp>\n')
	f.write('\n')
	f.write(f'#include <ale/ast/n_ary_nodes/{include_comparison_name(D)}.hpp>\n')
	if test_type == "comparison":
		f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name("and")}.hpp>\n')
		for op in ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_comparison_name(op)}.hpp>\n')
	elif test_type == "arithmetic":
		for op in ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_arithmetic_name(op)}.hpp>\n')
	elif test_type == "logical":
		for op in ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name(op)}.hpp>\n')
	f.write(f'#include <ale/parser/boolean_expression.hpp>\n')

def print_test_file(filename, D, test_type, ops):
	
	with open(filename, 'w') as f:
		print_header(f)
		print_includes(f, D, test_type, ops)
		
		f.write('using namespace std::literals::string_view_literals;')
		
		for C in ops:
			for E in ops:
				
				f.write('\n')
				if test_type == "comparison":
					print_comparison_test(f, C, D, E)
				elif test_type == "arithmetic":
					print_arithmetic_test(f, C, D, E)
				elif test_type == "logical":
					print_logical_test(f, C, D, E)
				
				f.write('\n')
				f.write("// ---------------------------------------------------------------------\n")
		
		f.write('MAIN_TESTS\n')

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

i = 0
for D in comparison_ops:
	
	# comparison operations
	filename = f"test_09{i}.cpp"
	print_test_file(filename, D, "comparison", comparison_ops)
	
	# arithmetic operations
	filename = f"test_19{i}.cpp"
	print_test_file(filename, D, "arithmetic", arithmetic_ops)
	
	# logical operations
	filename = f"test_29{i}.cpp"
	print_test_file(filename, D, "logical", logical_ops)
	
	i += 1

