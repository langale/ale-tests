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
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} < ... < d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} <= ... <= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} > ... > d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} >= ... >= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} == ... == d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} < ... < b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} <= ... <= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} > ... > d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} >= ... >= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} == ... == d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} <= ... <= b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Less_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} > ... > d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} >= ... >= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} == ... == d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} > ... > b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Than, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} >= ... >= d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} == ... == d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} >= ... >= b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Greater_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} == ... == d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} == ... == b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("a_{1} != ... != b_{2} >= c_{3} != ... != d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto varseq = make_varseq(
			"a", {1}, "b", {2}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, "c"sv};
		const StringVec types{subvar_type, subvar_type};
		const IntVec num_children{1, 1};
		CHECK_COMPARISON_GE(second, types, vals, num_children);
	}
	{
		const auto varseq = make_varseq(
			"c", {3}, "d", {4}, node_type_e::Comparison_Not_Equal, false
		);
		const auto& third = children.at(2);
		CHECK_VARIABLE_SEQUENCE_NODE_1(third, varseq);
	}
	{
		const auto& fourth = children.at(3);
		const ValVec vals{"d"sv, 88ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(fourth, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------
MAIN_TESTS
