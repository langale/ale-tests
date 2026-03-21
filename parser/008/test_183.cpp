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

#include <tests/parser/008/utils.hpp>

#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("W_{1} >= a_{2} + ... + b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} + ... + b_{3} and c_{4} + ... + d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Addition, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} - ... - b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Subtraction, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Subtraction, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} - ... - b_{3} and c_{4} - ... - d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Subtraction, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Subtraction, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} * ... * b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Multiplication, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Multiplication, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} * ... * b_{3} and c_{4} * ... * d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Multiplication, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Multiplication, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} / ... / b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Division, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Division, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} / ... / b_{3} and c_{4} / ... / d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Division, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Division, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} ^ ... ^ b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} ^ ... ^ b_{3} and c_{4} ^ ... ^ d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Exponentiation, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} % ... % b_{3} <= X_{4}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Modulus, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Modulus, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

TEST_CASE("W_{1} >= a_{2} % ... % b_{3} and c_{4} % ... % d_{5} <= X_{6}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Modulus, false
		);
		const ValVec vals{"W"sv, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"c", {4}, "d", {5}, node_type_e::Arithmetic_Modulus, false
		);
		const ValVec vals{varseq, "X"sv};
		const StringVec types{varseq_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
}

MAIN_TESTS
