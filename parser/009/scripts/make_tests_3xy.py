from sys import argv

def COMPARISON(): return "comparison"
def ARITHMETIC(): return "arithmetic"
def LOGICAL(): return "logical"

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

def arithmetic_node_name(op):
	if op == '+': return "ArithmeticAdditionNode"
	if op == '-': return "ArithmeticSubtractionNode"
	if op == '*': return "ArithmeticMultiplicationNode"
	if op == '/': return "ArithmeticDivisionNode"
	if op == '^': return "ArithmeticExponentiationNode"
	if op == '%': return "ArithmeticModulusNode"
	return "??"

def include_arithmetic_name(op):
	return f"arithmetic/{arithmetic_node_name(op)}"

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

def comparison_node_name(op):
	if op == '<': return "ComparisonLessThanNode"
	if op == '<=': return "ComparisonLessEqualNode"
	if op == '>': return "ComparisonGreaterThanNode"
	if op == '>=': return "ComparisonGreaterEqualNode"
	if op == '==': return "ComparisonEqualNode"
	if op == '!=': return "ComparisonNotEqualNode"
	return "??"

def include_comparison_name(op):
	return f"comparison/{comparison_node_name(op)}"

# ----------------------------------------------------------------------

def logical_node_type(op):
	if op == 'and': return "Logical_And"
	if op == 'or': return "Logical_Or"
	return "??"

def logical_macro_name(op):
	if op == 'and': return "AND"
	if op == 'or': return "OR"
	return "??"

def logical_node_name(op):
	if op == 'and': return "LogicalAndNode"
	if op == 'or': return "LogicalOrNode"
	return "??"

def include_logical_name(op):
	return f"logical/{logical_node_name(op)}"

# ----------------------------------------------------------------------

# 30x
def print_comparison_comparison_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = logical->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		const ValVec vals{{77ull, "a"sv}};\n')
	f.write(f'		const StringVec types{{uint_type, subvar_type}};\n')
	f.write(f'		const IntVec num_children{{0, 1}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(first, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		const ValVec vals{{"b"sv, "c"sv}};\n')
	f.write(f'		const StringVec types{{subvar_type, subvar_type}};\n')
	f.write(f'		const IntVec num_children{{1, 1}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(third, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq = make_varseq(\n')
	f.write(f'			"c", {{3}}, "d", {{4}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto& fourth = children.at(2);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(fourth, varseq);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& fifth = children.at(3);\n')
	f.write(f'		const ValVec vals{{"d"sv, 88ull}};\n')
	f.write(f'		const StringVec types{{subvar_type, uint_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(fifth, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# 31x
def print_comparison_arithmetic_test(f, C, D, E, F):
	# a_{1} < ... < b_{2} < c_{3} < ... < d_{4} + 88
	# (a_{1} < ... < b_{2} < c_{3} < ... < d_{4}) + 88
	
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(arithmetic, ale::ast::{arithmetic_node_name(F)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = arithmetic->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		DYNAMIC_CAST(comp2, ale::ast::{comparison_node_name(D)}, first);\n')
	f.write(f'		const auto& children2 = comp2->get_children();\n')
	f.write(f'		{{\n')
	f.write(f'			const auto& first2 = children2.at(0);\n')
	f.write(f'			CHECK_VARIABLE_SEQUENCE_NODE_1(first2, varseq_ab);\n')
	f.write(f'		}}\n')
	f.write(f'		{{\n')
	f.write(f'			const auto& second2 = children2.at(1);\n')
	f.write(f'			const ValVec vals{{"b"sv, "c"sv}};\n')
	f.write(f'			const StringVec types{{subvar_type, subvar_type}};\n')
	f.write(f'			const IntVec num_children{{1, 1}};\n')
	f.write(f'			CHECK_COMPARISON_{comparison_macro_name(D)}(second2, types, vals, num_children);\n')
	f.write(f'		}}\n')
	f.write(f'		{{\n')
	f.write(f'			const auto& third2 = children2.at(2);\n')
	f.write(f'			CHECK_VARIABLE_SEQUENCE_NODE_1(third2, varseq_cd);\n')
	f.write(f'		}}\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(1);\n')
	f.write(f'		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# 32x
def print_comparison_logical_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(logical, ale::ast::{logical_node_name(F)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = logical->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 88ull);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto varseq_left = make_varseq(\n')
	f.write(f'			"a", {{1}}, "b", {{2}}, node_type_e::{comparison_node_type(C)}, false\n')
	f.write(f'		);\n')
	f.write(f'		const auto varseq_right = make_varseq(\n')
	f.write(f'			"c", {{3}}, "d", {{4}}, node_type_e::{comparison_node_type(E)}, false\n')
	f.write(f'		);\n')
	f.write(f'\n')
	f.write(f'		const auto& second = children.at(0);\n')
	f.write(f'		const ValVec vals{{varseq_left, varseq_right}};\n')
	f.write(f'		const StringVec types{{varseq_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(second, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(1);\n')
	f.write(f'		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 88ull);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# ----------------------------------------------------------------------

# 33x
def print_arithmetic_comparison_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{arithmetic_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{arithmetic_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	if F == D:
		f.write(f'	const ValVec vals{{77ull, varseq_ab, varseq_cd, 88ull}};\n')
		f.write(f'	const StringVec types{{uint_type, varseq_type, varseq_type, uint_type}};\n')
		f.write(f'	const IntVec num_children{{0, 0, 0, 0}};\n')
		f.write(f'	CHECK_COMPARISON_{comparison_macro_name(F)}(m.node, types, vals, num_children);\n')
	else:
		f.write(f'	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);\n')
		f.write(f'\n')
		f.write(f'	const auto& children = logical->get_children();\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& first = children.at(0);\n')
		f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
		f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(first, types, vals, num_children);\n')
		f.write(f'	}}\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& second = children.at(1);\n')
		f.write(f'		const ValVec vals{{varseq_ab, varseq_cd}};\n')
		f.write(f'		const StringVec types{{varseq_type, varseq_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(second, types, vals, num_children);\n')
		f.write(f'	}}\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& third = children.at(1);\n')
		f.write(f'		const ValVec vals{{varseq_cd, 88ull}};\n')
		f.write(f'		const StringVec types{{varseq_type, uint_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(third, types, vals, num_children);\n')
		f.write(f'	}}\n')
	f.write(f'}}\n')

# 34x
def print_arithmetic_arithmetic_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{arithmetic_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{arithmetic_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(comp, ale::ast::{comparison_node_name(D)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = comp->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
	f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{arithmetic_macro_name(F)}(first, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq_cd);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(1);\n')
	f.write(f'		const ValVec vals{{varseq_cd, 88ull}};\n')
	f.write(f'		const StringVec types{{varseq_type, uint_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{arithmetic_macro_name(F)}(third, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# 35x
def print_arithmetic_logical_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{arithmetic_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{arithmetic_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(comp, ale::ast::{comparison_node_name(D)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = comp->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
	f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{logical_macro_name(F)}(first, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq_cd);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		const ValVec vals{{varseq_cd, 88ull}};\n')
	f.write(f'		const StringVec types{{varseq_type, uint_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{logical_macro_name(F)}(third, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# ----------------------------------------------------------------------

# 36x
def print_logical_comparison_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{logical_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{logical_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	if F == D:
		f.write(f'	const ValVec vals{{varseq_ab, varseq_cd, 88ull}};\n')
		f.write(f'	const StringVec types{{varseq_type, varseq_type, uint_type}};\n')
		f.write(f'	const IntVec num_children{{0, 0, 0}};\n')
		f.write(f'	CHECK_COMPARISON_{comparison_macro_name(F)}(m.node, types, vals, num_children);\n')
	else:
		f.write(f'	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);\n')
		f.write(f'\n')
		f.write(f'	const auto& children = logical->get_children();\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& first = children.at(0);\n')
		f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
		f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(first, types, vals, num_children);\n')
		f.write(f'	}}\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& second = children.at(1);\n')
		f.write(f'		const ValVec vals{{varseq_ab, varseq_cd}};\n')
		f.write(f'		const StringVec types{{varseq_type, varseq_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(D)}(second, types, vals, num_children);\n')
		f.write(f'	}}\n')
		f.write(f'	{{\n')
		f.write(f'		const auto& third = children.at(2);\n')
		f.write(f'		const ValVec vals{{varseq_ab, 88ull}};\n')
		f.write(f'		const StringVec types{{varseq_type, uint_type}};\n')
		f.write(f'		const IntVec num_children{{0, 0}};\n')
		f.write(f'		CHECK_COMPARISON_{comparison_macro_name(F)}(third, types, vals, num_children);\n')
		f.write(f'	}}\n')
	f.write(f'}}\n')

# 37x
def print_logical_arithmetic_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{logical_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{logical_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(comp, ale::ast::{comparison_node_name(D)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = comp->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
	f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{arithmetic_macro_name(F)}(first, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq_cd);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		const ValVec vals{{varseq_ab, 88ull}};\n')
	f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{arithmetic_macro_name(F)}(third, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# 38x
def print_logical_logical_test(f, C, D, E, F):
	f.write(f'TEST_CASE("77 {F} a_{{1}} {C} ... {C} b_{{2}} {D} c_{{3}} {E} ... {E} d_{{4}} {F} 88")\n')
	f.write(f'{{\n')
	f.write(f'	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);\n')
	f.write(f'	REQUIRE(ale::parser::result_is_matched_rule(res));\n')
	f.write(f'\n')
	f.write(f'	auto m = std::move(std::get<MatchedRule>(res));\n')
	f.write(f'	REQUIRE_NE(m.node, nullptr);\n')
	f.write(f'	REQUIRE_EQ(m.next_token, v.size());\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_ab = make_varseq(\n')
	f.write(f'		"a", {{1}}, "b", {{2}}, node_type_e::{logical_node_type(C)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	const auto varseq_cd = make_varseq(\n')
	f.write(f'		"c", {{3}}, "d", {{4}}, node_type_e::{logical_node_type(E)}, false\n')
	f.write(f'	);\n')
	f.write(f'\n')
	f.write(f'	DYNAMIC_CAST(comp, ale::ast::{comparison_node_name(D)}, m.node);\n')
	f.write(f'\n')
	f.write(f'	const auto& children = comp->get_children();\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& first = children.at(0);\n')
	f.write(f'		const ValVec vals{{77ull, varseq_ab}};\n')
	f.write(f'		const StringVec types{{uint_type, varseq_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{logical_macro_name(F)}(first, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& second = children.at(1);\n')
	f.write(f'		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq_cd);\n')
	f.write(f'	}}\n')
	f.write(f'	{{\n')
	f.write(f'		const auto& third = children.at(2);\n')
	f.write(f'		const ValVec vals{{varseq_ab, 88ull}};\n')
	f.write(f'		const StringVec types{{varseq_type, uint_type}};\n')
	f.write(f'		const IntVec num_children{{0, 0}};\n')
	f.write(f'		CHECK_{logical_macro_name(F)}(third, types, vals, num_children);\n')
	f.write(f'	}}\n')
	f.write(f'}}\n')

# ----------------------------------------------------------------------

def print_includes(f, D, C_E_type, C_E_ops, F_type, F_ops):
	f.write('#include <tests/parser/009/utils.hpp>\n')
	f.write('\n')
	f.write(f'#include <ale/ast/n_ary_nodes/{include_comparison_name(D)}.hpp>\n')
	
	if C_E_type == COMPARISON():
		f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name("and")}.hpp>\n')
		for op in C_E_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_comparison_name(op)}.hpp>\n')
		
	elif C_E_type == ARITHMETIC():
		for op in C_E_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_arithmetic_name(op)}.hpp>\n')
		
	elif C_E_type == LOGICAL():
		for op in C_E_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name(op)}.hpp>\n')
	
	if F_type == COMPARISON():
		f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name("and")}.hpp>\n')
		for op in F_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_comparison_name(op)}.hpp>\n')
		
	elif F_type == ARITHMETIC():
		for op in F_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_arithmetic_name(op)}.hpp>\n')
		
	elif F_type == LOGICAL():
		for op in F_ops:
			f.write(f'#include <ale/ast/n_ary_nodes/{include_logical_name(op)}.hpp>\n')
	
	f.write(f'#include <ale/parser/boolean_expression.hpp>\n')

def print_test_file(filename, D, C_E_ops, C_E_type, F_ops, F_type,):
	
	with open(filename, 'w') as f:
		print_header(f)
		print_includes(f, D, C_E_type, C_E_ops, F_type, F_ops)
		
		f.write('\n')
		f.write('using namespace std::literals::string_view_literals;\n')
		
		for i in range(0, len(C_E_ops)):
			for j in range(i, len(C_E_ops)):
				
				C = C_E_ops[i]
				E = C_E_ops[j]
				
				for F in F_ops:
					
					f.write('\n')
					if C_E_type == COMPARISON():
						
						if F_type == COMPARISON():
							print_comparison_comparison_test(f, C, D, E, F)
						elif F_type == ARITHMETIC():
							print_comparison_arithmetic_test(f, C, D, E, F)
						elif F_type == LOGICAL():
							print_comparison_logical_test(f, C, D, E, F)
					
					elif C_E_type == ARITHMETIC():
						
						if F_type == COMPARISON():
							print_arithmetic_comparison_test(f, C, D, E, F)
						elif F_type == ARITHMETIC():
							print_arithmetic_arithmetic_test(f, C, D, E, F)
						elif F_type == LOGICAL():
							print_arithmetic_logical_test(f, C, D, E, F)
					
					elif C_E_type == LOGICAL():
						
						if F_type == COMPARISON():
							print_logical_comparison_test(f, C, D, E, F)
						elif F_type == ARITHMETIC():
							print_logical_arithmetic_test(f, C, D, E, F)
						elif F_type == LOGICAL():
							print_logical_logical_test(f, C, D, E, F)
					
					f.write('\n')
					f.write("// ---------------------------------------------------------------------\n")
		
		f.write('MAIN_TESTS\n')

arithmetic_ops = ['+', '-', '*', '/', '^', '%']
comparison_ops = ['<', '<=', '>', '>=', '==', '!=']
logical_ops = ['and', 'or']

which_tests = argv[1]
print(f"{which_tests=}")

i = 0
for D in comparison_ops:
	
	# ==============
	
	if which_tests == "all" or which_tests == "0x":
		filename = f"test_30{i}.cpp"
		print_test_file(filename, D, comparison_ops, COMPARISON(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "1x":
		filename = f"test_31{i}.cpp"
		print_test_file(filename, D, comparison_ops, COMPARISON(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "2x":
		filename = f"test_32{i}.cpp"
		print_test_file(filename, D, comparison_ops, COMPARISON(), logical_ops, LOGICAL())
	
	# ==============
	
	if which_tests == "all" or which_tests == "3x":
		filename = f"test_33{i}.cpp"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "4x":
		filename = f"test_34{i}.cpp"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "5x":
		filename = f"test_35{i}.cpp"
		print_test_file(filename, D, arithmetic_ops, ARITHMETIC(), logical_ops, LOGICAL())
	
	# ==============
	
	if which_tests == "all" or which_tests == "6x":
		filename = f"test_36{i}.cpp"
		print_test_file(filename, D, logical_ops, LOGICAL(), comparison_ops, COMPARISON())
	
	if which_tests == "all" or which_tests == "7x":
		filename = f"test_37{i}.cpp"
		print_test_file(filename, D, logical_ops, LOGICAL(), arithmetic_ops, ARITHMETIC())
	
	if which_tests == "all" or which_tests == "8x":
		filename = f"test_38{i}.cpp"
		print_test_file(filename, D, logical_ops, LOGICAL(), logical_ops, LOGICAL())
	
	# ==============
	
	i += 1

