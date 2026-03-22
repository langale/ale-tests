/*********************************************************************
 *
 * Tests for the ALE language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#include <tests/parser/009/utils.hpp>

#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} + ... + d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Addition, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} - ... - d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} * ... * d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} / ... / d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} ^ ... ^ d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} + ... + b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Addition, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} - ... - b_{2} >= c_{3} - ... - d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Subtraction, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} - ... - b_{2} >= c_{3} * ... * d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} - ... - b_{2} >= c_{3} / ... / d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} - ... - b_{2} >= c_{3} ^ ... ^ d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} - ... - b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Subtraction, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} * ... * b_{2} >= c_{3} * ... * d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Multiplication, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} * ... * b_{2} >= c_{3} / ... / d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} * ... * b_{2} >= c_{3} ^ ... ^ d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} * ... * b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Multiplication, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} / ... / b_{2} >= c_{3} / ... / d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Division, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} / ... / b_{2} >= c_{3} ^ ... ^ d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} / ... / b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Division, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} ^ ... ^ b_{2} >= c_{3} ^ ... ^ d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Exponentiation, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} ^ ... ^ b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Exponentiation, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	const ValVec vals{77ull, varseq_ab, varseq_cd, 88ull};
	const StringVec types{uint_type, varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} % ... % b_{2} >= c_{3} % ... % d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Arithmetic_Modulus, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Arithmetic_Modulus, false
	);

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{77ull, varseq_ab};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{varseq_ab, varseq_cd};
		const StringVec types{varseq_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(1);
		const ValVec vals{varseq_cd, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------
MAIN_TESTS
