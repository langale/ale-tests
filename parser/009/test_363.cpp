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
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("77 < a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
	);

	const ValVec vals{varseq_ab, varseq_cd, 88ull};
	const StringVec types{varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} and ... and b_{2} >= c_{3} and ... and d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_And, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
	);

	const ValVec vals{varseq_ab, varseq_cd, 88ull};
	const StringVec types{varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} and ... and b_{2} >= c_{3} or ... or d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_And, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 < a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} < 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 <= a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} <= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 > a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} > 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GT(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 >= a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} >= 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
	);

	const ValVec vals{varseq_ab, varseq_cd, 88ull};
	const StringVec types{varseq_type, varseq_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_COMPARISON_GE(m.node, types, vals, num_children);
}

// ---------------------------------------------------------------------

TEST_CASE("77 == a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} == 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_EQ(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("77 != a_{1} or ... or b_{2} >= c_{3} or ... or d_{4} != 88")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq_ab = make_varseq(
		"a", {1}, "b", {2}, node_type_e::Logical_Or, false
	);

	const auto varseq_cd = make_varseq(
		"c", {3}, "d", {4}, node_type_e::Logical_Or, false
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
		const auto& third = children.at(2);
		const ValVec vals{varseq_ab, 88ull};
		const StringVec types{varseq_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------
MAIN_TESTS
